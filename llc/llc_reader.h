#include "llc_string_compose.h"
#include "llc_slice.h"
#include "llc_array_ptr.h"
#include "llc_enum.h"


#ifndef LLC_READER_H_261125
#define LLC_READER_H_261125


#define llc_reader_info_printf(...) //  info_printf

nmsp llc
{
    enum READER_COMMAND : u0_t { READER_COMMAND_OPEN_PAIR, READER_COMMAND_OPEN_LIST, READER_COMMAND_OPEN_PAIR_LIST, READER_COMMAND_OPEN_TERM, READER_COMMAND_CLOSE_CURRENT };

#pragma pack(push, 1)
    tplt<tpnm TToken>
    stct SToken {
        s2_t	        ParentIndex ;   
        TToken	        Type        : 6;
        TToken		    Pair        : 1;
        TToken		    Container   : 1;
        sliceu2_t       Span        ;   

        inxp            SToken      () = default;
        inxp            SToken      (s2_t parentIndex, TToken tokenType, b8_t isList, sliceu2_t span)
            : ParentIndex(parentIndex), Type(tokenType), Pair((TToken)false), Container((TToken)isList), Span(span) {}

        inln    err_t   str         (asc_t & output) cnst {
            rtrn append_strings(output
                , "ParentIndex  :", ::llc::str      (ParentIndex  )
                , "Type         :", ::llc::str      ((s2_t)Type   )
                , "Pair/List    :", ::llc::b82st    (Pair), '/', ::llc::b82st(Container)
                , "Span         :", ::llc::str      (Span.Begin), ',', ::llc::str(Span.End)
                );
        }
    };

	tplTstin	err_t	tokenView	(vcst_c & sourceText, cnst SToken<T> & token, vcst_t & output) {
		rtrn sourceText.slice(output, token.Span.Begin, token.Span.End - token.Span.Begin);
	}

#ifdef LLC_ARDUINO
    tydf  s1_t tid_t;
#else
    tydf  s2_t tid_t;
#endif
    tplTstct SReaderNode {
        tydf SReaderNode<T>     TNode;
        cnst SToken<T>			* Token				= 0;
        TNode   				* Parent			= 0;
        apobj<TNode>	    	Children			= {};
        tid_t					ObjectIndex			= -1;
    };
    tplT    err_t			readerTreeRebuild		(view<cnst SToken<T>> in_object, apobj<SReaderNode<T>> & out_nodes);

    stct SReaderFlag {
        b8_t            Escaping            : 1;
        b8_t            InsideString        : 1;
        b8_t            ExpectingSeparator  : 1;
        b8_t            DoneReading         : 1;

        inln    err_t   str                 (asc_t & output) cnst {
            rtrn append_strings(output
                , "Escaping             :", Escaping           
                , "InsideString         :", InsideString       
                , "ExpectingSeparator   :", ExpectingSeparator 
                , "DoneReading          :", DoneReading        
                );
        }
    };
    tplt<tpnm TToken>
    stct SReaderState {
        u2_t			IndexCurrentChar	= 0;
        s2_t			IndexCurrentElement	= -1;
        SToken<TToken>	* CurrentElement	= 0;
        s2_t			NestLevel			= 0;
        sc_t			CharCurrent			= 0;
        SReaderFlag     Flags               = {};

        inln    err_t   str         (asc_t & output) cnst {
            if_fail_fe(append_strings(output
                , "IndexCurrentChar   :", IndexCurrentChar   
                , "IndexCurrentElement:", IndexCurrentElement
                , "* CurrentElement   :", ::llc::str(CurrentElement)
                , "NestLevel          :", NestLevel          
                , "CharCurrent        :", CharCurrent
                ));
            if_fail_fe(Flags.str(output));
            if(CurrentElement) { 
                if_fail_fe(CurrentElement->str(output));
            }
            rtrn 0;
        }                    
    };
#pragma pack(pop)

    tplt<tpnm TToken> stct SReaderRule { TToken State = {}; vcst_t Symbol = {}; READER_COMMAND Command = {}; TToken Type = {}; b8_t After = false; TToken Parent = {}; b8_t MatchParent = false; };
    tplt<tpnm TToken>
    sinx err_t      readerStateParseStep	    (SReaderState<TToken> & readerState, vcst_t documentCharacters)	{
        if_true_fef(readerState.IndexCurrentChar >= documentCharacters.size(), "state.IndexCurrentChar:%u text.size():%u.", readerState.IndexCurrentChar, documentCharacters.size());
        readerState.CharCurrent	= documentCharacters[readerState.IndexCurrentChar];
        rtrn 0;
    }
    tplTstct SReader {
        tydf SToken<T>          TToken;
        tydf SReaderNode<T>     TNode;
        tydf pobj<TNode>        PNode;

        SReaderState<T>         State;
        apod    <TToken>        Token;
        aobj    <vcst_t>        View;
        apobj   <TNode>	        Tree;
        apas2_t                 TreeMap;
        view<cnst SReaderRule<T>> Rule; T Root, Term;

        ndix    cnst TToken&    oper[]	(u2_t index)	cnst	{ rtrn Token[index]; }
        ndix    cnst TToken*    begin	()				csnx	{ rtrn Token.begin(); }
        ndix    cnst TToken*    end		()				csnx	{ rtrn Token.end(); }
        ndix    u2_t            size    ()              csnx    { rtrn Token.size(); }

        ndix    TToken&         oper[]	(u2_t index)            { rtrn Token[index]; }
        ndix    TToken*         begin	()              nxpt    { rtrn Token.begin(); }
        ndix    TToken*         end		()              nxpt    { rtrn Token.end(); }
        inln    err_t	        Reset	()						{
            State                   = {};
            rtrn clear(Token);
        }
    };

    tplt<tpnm TToken>
    stin err_t      readerParseStep		    (SReader<TToken> & reader, vcst_t documentCharacters, const FError<SReader<TToken>&, vcst_c&> & funcProcessCharacter)	{
        if_fail_fe(readerStateParseStep(reader.State, documentCharacters));
        if_true_block_log(error_printf
            , failed(funcProcessCharacter(reader, documentCharacters)
            ), {
                string              errorMessage;
                if_fail_fe(reader.State.str(errorMessage));
                error_printf("%.*s", LLC_VIEW_ARGS(errorMessage));
                rtrn -1;
            }
        );
        reader.State.CurrentElement = (u2_t)reader.State.IndexCurrentElement < reader.Token.size() ? &reader.Token[reader.State.IndexCurrentElement] : nullptr;
        rtrn 0;
    }

    tplt<tpnm TToken>
    sttc err_t readerDiscardLevel(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens) {
        if_null_fef(stateReader.CurrentElement, "%s", "No reader element is open.");
        if_true_fef(stateReader.IndexCurrentElement != (s2_t)tokens.size() - 1, "Reader element %i is not the last token %u.", stateReader.IndexCurrentElement, tokens.size() - 1);
        stateReader.IndexCurrentElement = stateReader.CurrentElement->ParentIndex;
        if_fail_fe(tokens.pop_back());
        stateReader.CurrentElement = (u2_t)stateReader.IndexCurrentElement < tokens.size() ? &tokens[stateReader.IndexCurrentElement] : nullptr;
        --stateReader.NestLevel;
        stateReader.Flags.DoneReading = 0 == stateReader.NestLevel;
        rtrn 0;
    }

    tplt<tpnm TToken>
    sttc	err_t	readerCloseType				(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens, TToken type, s2_t indexCurrentChar) {
        if_null_fef(stateReader.CurrentElement, "%s", "No reader element is open.");
        if_true_fef((u2_t)stateReader.IndexCurrentElement >= tokens.size(), "Invalid reader element index: %i. Token count: %u.", stateReader.IndexCurrentElement, tokens.size());
        if_true_fef(type != stateReader.CurrentElement->Type, "Invalid type to close: %s. Current type: %s.", get_value_label(type).begin(), get_value_label(stateReader.CurrentElement->Type).begin());
        if_true_fef(indexCurrentChar < (s2_t)stateReader.CurrentElement->Span.Begin, "Invalid reader span: %u..%i.", stateReader.CurrentElement->Span.Begin, indexCurrentChar);
        stateReader.CurrentElement->Span.End						= indexCurrentChar;
        stateReader.IndexCurrentElement								= stateReader.CurrentElement->ParentIndex;
        stateReader.CurrentElement									= (-1 != stateReader.IndexCurrentElement) ? &tokens[stateReader.IndexCurrentElement] : nullptr;
        llc_reader_info_printf("Closing reader type: %s. Parent type: %s. Nest level: %i.", get_value_label(type).begin(), stateReader.CurrentElement ? get_value_label(stateReader.CurrentElement->Type).begin() : "UNKNOWN", stateReader.NestLevel);
        --stateReader.NestLevel;
        stateReader.Flags.DoneReading = 0 == stateReader.NestLevel;
        if(stateReader.Flags.DoneReading)
            stateReader.CharCurrent = 0;
        return 0;
    }

    tplt<tpnm TToken>
    sttc	err_t	readerCloseIfType				(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens, TToken type)	{
        if_null_vif(0, stateReader.CurrentElement, "Cannot close %s. Nothing to close.", get_value_label(type).begin());
        if(type == stateReader.CurrentElement->Type) {
            if_fail_fef(readerCloseType(stateReader, tokens, type, stateReader.IndexCurrentChar), "Failed to close type: %s. Why would this happen?", get_value_label(type).begin());
            return 1;
        }
        return 0;
    }

    tplt<tpnm TToken>
    sttc	err_t	readerOpenLevel		(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens, b8_t isList, TToken type, u2_t iChar)	{
        cnst err_t indexToken = tokens.push_back({stateReader.IndexCurrentElement, type, isList, {iChar, iChar}});
        if_fail_fe(indexToken);
        stateReader.IndexCurrentElement = indexToken;
        stateReader.CurrentElement		        = &tokens[stateReader.IndexCurrentElement];
        ++stateReader.NestLevel;
        stateReader.Flags.DoneReading = false;
        llc_reader_info_printf("Entering reader type: %s. Parent type: %s. Nest level: %u.", get_value_label(stateReader.CurrentElement->Type).begin(), stateReader.CurrentElement ? get_value_label(stateReader.CurrentElement->Type).begin() : "UNKNOWN", stateReader.NestLevel);
        return 0;
    }

    tplt<tpnm TToken>
    stin err_t readerRuleFind(cnst SReader<TToken> & reader, vcst_t source) {
        cnst SToken<TToken> * current = reader.State.CurrentElement, * parent = current && (u2_t)current->ParentIndex < reader.Token.size() ? &reader.Token[current->ParentIndex] : 0;
        rtrn reader.Rule.find([&](cnst SReaderRule<TToken> & rule) { rtrn (rule.State == (TToken)-1 || (current && current->Type == rule.State)) && (false == rule.MatchParent || (parent && parent->Type == rule.Parent)) && (rule.Symbol.size() || reader.State.IndexCurrentChar == source.size()) && (err_t)reader.State.IndexCurrentChar == source.find(rule.Symbol, reader.State.IndexCurrentChar); });
    }

    tplt<tpnm TToken>
    stin err_t readerRuleExecute(SReader<TToken> & reader, cnst SReaderRule<TToken> & rule) {
        cnst u2_t index = reader.State.IndexCurrentChar, stop = index + rule.Symbol.size(), position = rule.After ? stop : index;
        switch(rule.Command) {
        case READER_COMMAND_OPEN_PAIR     : if_fail_fe(reader.Token.push_back({reader.State.IndexCurrentElement, rule.Type, false, {index, stop}})); reader.Token[reader.Token.size() - 1].Pair = (TToken)true; break;
        case READER_COMMAND_OPEN_LIST     : if_fail_fe(readerOpenLevel(reader.State, reader.Token, true , rule.Type, position)); break;
        case READER_COMMAND_OPEN_PAIR_LIST: if_fail_fe(readerOpenLevel(reader.State, reader.Token, true , rule.Type, position)); reader.State.CurrentElement->Pair = (TToken)true; break;
        case READER_COMMAND_OPEN_TERM     : if_fail_fe(readerOpenLevel(reader.State, reader.Token, false, rule.Type, position)); break;
        case READER_COMMAND_CLOSE_CURRENT : if_fail_fe(readerCloseType(reader.State, reader.Token, rule.Type, position)); break;
        default: rtrn -1;
        }
        rtrn 0;
    }

    tplt<tpnm TToken>
    stin err_t readerRulesExecute(SReader<TToken> & reader, vcst_t source) {
        cnst err_t iRule = readerRuleFind(reader, source);
        if_fail_fe(iRule);
        cnst SReaderRule<TToken> & first = reader.Rule[iRule]; view<cnst SReaderRule<TToken>> rules; if_fail_fe(reader.Rule.slice(rules, iRule));
        u2_t count = 0; b8_t active = true;
        if_fail_fe(rules.for_each([&](cnst SReaderRule<TToken> & rule) { if(false == active) rtrn 0; if(rule.State != first.State || rule.Symbol != first.Symbol || rule.Parent != first.Parent || rule.MatchParent != first.MatchParent) { active = false; rtrn 0; } if_fail_fe(readerRuleExecute(reader, rule)); ++count; rtrn 0; }));
        rtrn count;
    }

    tplt<tpnm TToken>
    stin err_t readerRuleParseStep(SReader<TToken> & reader, vcst_t source) {
        cnst u2_t index = reader.State.IndexCurrentChar;
        cnst err_t iRule = readerRuleFind(reader, source);
        if(0 > iRule) { ++reader.State.IndexCurrentChar; rtrn 0; }
        cnst SReaderRule<TToken> & rule = reader.Rule[iRule]; cnst u2_t stop = index + rule.Symbol.size(), begin = reader.State.CurrentElement->Span.End;
        if(begin <= index) { if_fail_fe(reader.Token.push_back({reader.State.IndexCurrentElement, reader.Term, false, {begin, index}})); reader.State.CurrentElement = &reader.Token[reader.State.IndexCurrentElement]; }
        if_fail_fe(readerRuleExecute(reader, rule));
        if(READER_COMMAND_CLOSE_CURRENT != rule.Command && READER_COMMAND_OPEN_PAIR != rule.Command && reader.State.CurrentElement) reader.State.CurrentElement->Span.End = stop;
        if(READER_COMMAND_OPEN_PAIR == rule.Command || READER_COMMAND_CLOSE_CURRENT == rule.Command) { reader.State.CurrentElement = (u2_t)reader.State.IndexCurrentElement < reader.Token.size() ? &reader.Token[reader.State.IndexCurrentElement] : nullptr; if(reader.State.CurrentElement) reader.State.CurrentElement->Span.End = stop; }
        reader.State.IndexCurrentChar = stop; rtrn 0;
    }

    tplt<tpnm TToken>
    stin err_t readerRuleParse(SReader<TToken> & reader, vcst_t source) {
        if_zero_fef(reader.Rule.size(), "%s", "No reader rules are installed."); if_fail_fe(reader.Reset()); if_fail_fe(readerOpenLevel(reader.State, reader.Token, true, reader.Root, 0));
        if_fail_fe(source.for_each([&](sc_c &) { rtrn reader.State.IndexCurrentChar < source.size() ? readerRuleParseStep(reader, source) : 0; }));
        if_fail_fe(readerRuleParseStep(reader, source)); if_true_fef(reader.State.NestLevel, "Unclosed reader levels: %i.", reader.State.NestLevel); rtrn reader.Token.size();
    }

    tplT    err_t	readerTreeRebuild		(view<cnst SToken<T>> in_object, apobj<SReaderNode<T>> & out_nodes)								{
        tydf SReaderNode<T> TNode;
        apobj<TNode>    & tree					= out_nodes;
        if_fail_fe(tree.resize(in_object.size()));
        for(u2_t iObject = 0; iObject < tree.size(); ++iObject) { // -- Build all nodes linearly, without assigning the children
            pobj<TNode>	& nodeCurrent		= tree[iObject];
            nodeCurrent->Token			= &in_object[iObject];
            nodeCurrent->Parent			= ((u2_t)nodeCurrent->Token->ParentIndex < tree.size()) ? (TNode*)tree[nodeCurrent->Token->ParentIndex] : nullptr;
            nodeCurrent->ObjectIndex	= iObject;
            nodeCurrent->Children.clear();
            if(nodeCurrent->Parent) {
                if_fail_fe(nodeCurrent->Parent->Children.push_back(nodeCurrent));
            }
        }
        for(u2_t iObject = 0, countNodes = tree.size(); iObject < countNodes; ++iObject) { // -- Remove the key/value wrappers from objects.
            pobj<TNode>				& nodeCurrent										= tree[iObject];
            if_null_fe(nodeCurrent);
            if(false == nodeCurrent->Token->Container)
                continue;
            apobj<TNode>	newChildren;
            if_fail_fe(newChildren.resize(nodeCurrent->Children.size()));
            for(u2_t iChild = 0, countChild = newChildren.size(); iChild < countChild; ++iChild)
                newChildren[iChild]						= nodeCurrent->Children[iChild]->Children[0];
            nodeCurrent->Children					= newChildren;
        }
        rtrn 0;
    }

    tpl(TokenType)
    stct STokenizerBase {
        tydf TokenType              TToken;
        tydf SReaderNode<TToken>    TNode;
        tydf pobj<TNode>            PNode;
        SReader<TToken>             Reader;

        ndix    cnst PNode&         oper[]  (u2_t index)    cnst    { rtrn Reader.Tree[index]; }
        ndix    cnst PNode*         begin   ()              csnx    { rtrn Reader.Tree.begin(); }
        ndix    cnst PNode*         end     ()              csnx    { rtrn Reader.Tree.end(); }
        ndix    u2_t                size    ()              csnx    { rtrn Reader.Tree.size(); }

        ndin    PNode&              oper[]  (u2_t index)            { rtrn Reader.Tree[index]; }
        ndin    PNode*              begin   ()              nxpt    { rtrn Reader.Tree.begin(); }
        ndin    PNode*              end     ()              nxpt    { rtrn Reader.Tree.end(); }

        inln    err_t               Reset   ()                      { rtrn Reader.Reset(); }
    };
} // nmsp

#endif // LLC_READER_H_261125

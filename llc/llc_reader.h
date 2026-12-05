#include "llc_string_compose.h"
#include "llc_slice.h"
#include "llc_array_ptr.h"
#include "llc_enum.h"


#ifndef LLC_READER_H_261125
#define LLC_READER_H_261125


#define llc_reader_info_printf(...) //  info_printf

nmsp llc
{
    GDEFINE_ENUM_TYPE (READER_COMMAND, u0_t);
    GDEFINE_ENUM_VALUE(READER_COMMAND, OPEN_LEVEL , 0);
    GDEFINE_ENUM_VALUE(READER_COMMAND, CLOSE_LEVEL, 1);
    GDEFINE_ENUM_VALUE(READER_COMMAND, OPEN_PAIR  , 2);
    GDEFINE_ENUM_VALUE(READER_COMMAND, CLOSE_PAIR , 3);
    GDEFINE_ENUM_VALUE(READER_COMMAND, OPEN_TERM  , 4);
    GDEFINE_ENUM_VALUE(READER_COMMAND, CLOSE_TERM , 5);

#pragma pack(push, 1)
    tplt<tpnm TToken>
    stct SToken {
        s2_t	        ParentIndex ;   
        TToken	        Type        : 7;
        TToken		    Container   : 1;
        sliceu2_t       Span        ;   

        inxp            SToken      () = default;
        inxp            SToken      (s2_t parentIndex, TToken tokenType, b8_t isContainer, sliceu2_t span)
            : ParentIndex(parentIndex), Type(tokenType), Container((TToken)isContainer), Span(span) {}

        inln    err_t   str         (asc_t & output) cnst {
            rtrn append_strings(output
                , "ParentIndex  :", ::llc::str      (ParentIndex  )
                , "Type         :", ::llc::str      ((s2_t)Type   )
                , "Container    :", ::llc::b82st    (Container)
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

    tplt<tpnm TToken>
    stct SReaderRuleCondition {
        TToken  Current     = {};
        TToken  Parent      = {};
        b8_t    MatchParent = false;
    };

    tplt<tpnm TToken>
    stct SReaderCommand {
        READER_COMMAND  Command     = {};
        TToken          Type        = {};
        b8_t            Container   = false;
    };

    tplt<tpnm TToken>
    stct SReaderRule {
        SReaderRuleCondition<TToken>        Condition   = {};
        vcst_t                              Symbol      = {};
        view<cnst SReaderCommand<TToken>>   Command     = {};
    };

    tplt<tpnm TToken>
    sinx err_t      readerStateParseStep	    (SReaderState<TToken> & readerState, vcst_t documentCharacters)	{
        if_true_fef(readerState.IndexCurrentChar >= documentCharacters.size(), "state.IndexCurrentChar:%u text.size():%u.", readerState.IndexCurrentChar, documentCharacters.size());
        readerState.CharCurrent	= documentCharacters[readerState.IndexCurrentChar];
        rtrn 0;
    }
    tplt<tpnm TToken, tpnm TOutput, tpnm TProcessCharacter>
    sinx err_t      readerStateParseStep	    (SReaderState<TToken> & readerState, TOutput & outputTokens, vcst_t documentCharacters, const TProcessCharacter & funcProcessCharacter)	{
        if_fail_fe(readerStateParseStep(readerState, documentCharacters));
        if_true_block_log(error_printf
            , failed(funcProcessCharacter(readerState, outputTokens, documentCharacters)
            ), {
                string              errorMessage;
                if_fail_fe(readerState.str(errorMessage));
                error_printf("%.*s", LLC_VIEW_ARGS(errorMessage));
                rtrn -1;
            }
        );
        return 0;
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
        view<cnst SReaderRule<T>> Rule;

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
	stin err_t		readerTokenPush			(SReader<TToken> & reader, s2_t parent, TToken type, b8_t container, sliceu2_t span, vcst_t viewText) {
		cnst err_t index = reader.Token.push_back({parent, type, container, span});
		if_fail_fe(index);
		if_fail_fe(reader.View.push_back(viewText));
		rtrn index;
	}

	tplt<tpnm TToken>
	stin err_t		readerTokenPush			(SReader<TToken> & reader, s2_t parent, TToken type, b8_t container, sliceu2_t span, vcst_t source, s2_t & output) {
		vcst_t viewText;
		if_fail_fe(source.slice(viewText, span));
		cnst err_t index = readerTokenPush(reader, parent, type, container, span, viewText);
		if_fail_fe(index);
		output = (s2_t)index;
		rtrn index;
	}

	tplt<tpnm TToken>
	stin err_t		readerLevelPush			(SReader<TToken> & reader, s2_t child, TToken levelType, sliceu2_t span, vcst_t source, s2_t & output) {
		if_true_fef((u2_t)child >= reader.Token.size(), "Invalid level child: %i. Token count: %u.", child, reader.Token.size());
		cnst s2_t parent = reader.Token[child].ParentIndex;
		if_fail_fe(readerTokenPush(reader, parent, levelType, true, span, source, output));
		reader.Token[child].ParentIndex = output;
		rtrn output;
	}

	tplt<tpnm TToken>
	stin err_t		readerPairPush			(SReader<TToken> & reader, s2_t left, s2_t right, TToken pairType, TToken leftType, TToken rightType, vcst_t symbol, vcst_t source, s2_t & output) {
		if_true_fef((u2_t)left >= reader.Token.size() || (u2_t)right >= reader.Token.size(), "Invalid pair children: %i, %i. Token count: %u.", left, right, reader.Token.size());
		cnst s2_t parent = reader.Token[left].ParentIndex;
		if_true_fef(parent != reader.Token[right].ParentIndex, "Pair children have different parents: %i, %i.", parent, reader.Token[right].ParentIndex);
		cnst sliceu2_t pairSpan = {reader.Token[left].Span.Begin, reader.Token[right].Span.End};
		cnst err_t pair = readerTokenPush(reader, parent, pairType, true, pairSpan, symbol);
		if_fail_fe(pair);
		s2_t leftSide;
		if_fail_fe(readerTokenPush(reader, (s2_t)pair, leftType, true, reader.Token[left].Span, source, leftSide));
		s2_t rightSide;
		if_fail_fe(readerTokenPush(reader, (s2_t)pair, rightType, true, reader.Token[right].Span, source, rightSide));
		reader.Token[left ].ParentIndex = leftSide;
		reader.Token[right].ParentIndex = rightSide;
		output = (s2_t)pair;
		rtrn pair;
	}

    tplt<tpnm TToken>
    stin err_t      readerRulesSet          (SReader<TToken> & reader, view<cnst SReaderRule<TToken>> rules) {
        reader.Rule = rules;
        rtrn rules.size();
    }

	tplt<tpnm TToken>
	sttc err_t		readerCloseType			(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens, TToken type, s2_t indexCurrentChar);
	tplt<tpnm TToken>
	sttc err_t		readerOpenLevel			(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens, b8_t isContainer, TToken type, u2_t iChar);

    tplt<tpnm TToken>
    stin err_t      readerRuleFind          (cnst SReader<TToken> & reader, vcst_t symbol) {
        cnst SToken<TToken> * current = reader.State.CurrentElement;
        if(0 == current)
            rtrn -1;
        cnst SToken<TToken> * parent = (u2_t)current->ParentIndex < reader.Token.size() ? &reader.Token[current->ParentIndex] : 0;
        rtrn reader.Rule.find([current, parent, symbol](cnst SReaderRule<TToken> & rule) {
            rtrn rule.Condition.Current == current->Type
                && (false == rule.Condition.MatchParent || (parent && rule.Condition.Parent == parent->Type))
                && rule.Symbol == symbol;
        });
    }

	tplt<tpnm TToken>
	stin err_t		readerCommandExecute		(SReader<TToken> & reader, cnst SReaderCommand<TToken> & command, u2_t indexOpen) {
		switch(command.Command) {
		case READER_COMMAND_OPEN_LEVEL :
		case READER_COMMAND_OPEN_PAIR  :
		case READER_COMMAND_OPEN_TERM  : rtrn readerOpenLevel(reader.State, reader.Token, command.Container, command.Type, indexOpen);
		case READER_COMMAND_CLOSE_LEVEL:
		case READER_COMMAND_CLOSE_PAIR :
		case READER_COMMAND_CLOSE_TERM : rtrn readerCloseType(reader.State, reader.Token, command.Type, reader.State.IndexCurrentChar);
		default: rtrn -1;
		}
	}

	tplt<tpnm TToken>
	stin err_t		readerRuleExecute		(SReader<TToken> & reader, u2_t indexRule) {
		if_true_fef(indexRule >= reader.Rule.size(), "Invalid reader rule index: %u. Rule count: %u.", indexRule, reader.Rule.size());
		cnst SReaderRule<TToken> & rule = reader.Rule[indexRule];
		cnst u2_t indexOpen = reader.State.IndexCurrentChar + rule.Symbol.size();
		rtrn rule.Command.for_each([&reader, indexOpen](cnst SReaderCommand<TToken> & command) { rtrn readerCommandExecute(reader, command, indexOpen); });
	}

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
    sttc	err_t	readerOpenLevel		(SReaderState<TToken> & stateReader, apod<SToken<TToken>> & tokens, b8_t isContainer, TToken type, u2_t iChar)	{
        cnst err_t indexToken = tokens.push_back({stateReader.IndexCurrentElement, type, isContainer, {iChar, iChar}});
        if_fail_fe(indexToken);
        stateReader.IndexCurrentElement = indexToken;
        stateReader.CurrentElement		        = &tokens[stateReader.IndexCurrentElement];
        ++stateReader.NestLevel;
        stateReader.Flags.DoneReading = false;
        llc_reader_info_printf("Entering reader type: %s. Parent type: %s. Nest level: %u.", get_value_label(stateReader.CurrentElement->Type).begin(), stateReader.CurrentElement ? get_value_label(stateReader.CurrentElement->Type).begin() : "UNKNOWN", stateReader.NestLevel);
        return 0;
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

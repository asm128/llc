#include "llc_expression.h"

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();
LLC_USING_ASTATIC();

#define llc_expression_info_printf(...) //info_printf

llc::err_t          llc::expressionStringFormat(vcst_t format, cnst FError<vcst_c &, vcst_t &> & resolve, asc_t & output) {
    apod<SStripLiteralType>	tokens;
    SStripLiteralReader reader;
    if_fail_fef(stripLiteralParse(reader, tokens, format), "%.*s", LLC_VIEW_ARGS(format));
    rtrn expressionStringFormat(format, tokens, resolve, output);
}


llc::err_t          llc::expressionStringFormat(vcst_t format, view<cnst SStripLiteralType> tokens, cnst FError<vcst_c &, vcst_t &> & resolve, asc_t & output) {
    asc_t					formatted;
    for(u2_t iType = 0; iType < tokens.size(); ++iType) {
        cnst SStripLiteralType	& type			= tokens[iType];
        cnst bool				isToken			= STRIP_LITERAL_TYPE_TOKEN == type.Type;
        if_true_fef(type.Span.Begin > type.Span.End || type.Span.End > format.size(), "Invalid format span: %u..%u, size:%u.", type.Span.Begin, type.Span.End, format.size());
        if_true_fef(isToken && type.Span.End - type.Span.Begin < 2, "Invalid token span: %u..%u.", type.Span.Begin, type.Span.End);
        u2_c					offsetView		= isToken ? type.Span.Begin + 1 : type.Span.Begin;
        u2_c					lengthView		= isToken ? type.Span.End - type.Span.Begin - 2 : type.Span.End - type.Span.Begin;
        if(0 == lengthView)
            continue;
        vcst_t					viewToAppend	= {&format[offsetView], lengthView};
        if(isToken) {
            vcst_t					resolved;
            if_fail_fef(resolve(viewToAppend, resolved), "Failed to resolve expression: %.*s.", LLC_VIEW_ARGS(viewToAppend));
            viewToAppend				= resolved;
        }
        if_fail_fef(formatted.append(viewToAppend), "iType: %u", iType);
    }
    if_fail_fe(output.append(formatted));
    rtrn 0;
}

nmsp llc
{
    tydf    SToken      <EXPRESSION_READER_TYPE> SExpressionToken;
    stxp    asttc<EXPRESSION_READER_TYPE, 3> VISIBLE_TOKEN_TYPES =
        { ::llc::EXPRESSION_READER_TYPE_TERM_INDEX    
        , ::llc::EXPRESSION_READER_TYPE_TERM_KEY      
        , ::llc::EXPRESSION_READER_TYPE_LITERAL       
        };
} // nmsp
sttc	llc::err_t	expressionReaderViews					(apod<::llc::SExpressionToken> & tokens, ::llc::aobj<::llc::vcst_t> & views, ::llc::vcst_t expressionText) {
    for(u2_t iTag = 0; iTag < tokens.size(); ++iTag) {
        cnst ::llc::SExpressionToken								& type									 = tokens[iTag];
        if( iTag // doesn't count for root expression
         && expressionText.size() >= (type.Span.End - type.Span.Begin) 
         &&  ::llc::is_any_of(type.Type, {::llc::VISIBLE_TOKEN_TYPES})) { 
            if_fail_fe(views.push_back({&expressionText[type.Span.Begin + 1], type.Span.End - type.Span.Begin - 2}));
        }
        else
            if_fail_fe(views.push_back({&expressionText[type.Span.Begin], type.Span.End - type.Span.Begin}));
    }
    return 0;
}

llc::err_t			llc::expressionReaderParse			(SExpressionReader & reader, cnst vcst_t & expressionText, cnst SExpressionParseOptions & options)	{
    SReaderState<EXPRESSION_READER_TYPE>	& stateReader	= reader.Reader.State;
    for(stateReader.IndexCurrentChar = 0; stateReader.IndexCurrentChar < expressionText.size(); ++stateReader.IndexCurrentChar) {
        if_fail_fe(expressionReaderParseStep(reader, expressionText, options));
        if(stateReader.IndexCurrentChar < expressionText.size() && expressionText[stateReader.IndexCurrentChar] == 0)
            break;
        if_fail_fef(stateReader.NestLevel, "Nest level cannot be negative. Current level: %i.", stateReader.NestLevel);
    }
    if_true_fef(stateReader.NestLevel, "Nest level: %" LLC_FMT_S2 " (Needs to be zero).", stateReader.NestLevel);
    if(false == options.All(EXPRESSION_PARSE_OPTION_BUILD_VIEWS)) {
        if_fail_fe(reader.Reader.View.resize(1));
        reader.Reader.View[0] = expressionText;
    }
    else {
        if_fail_fef(::expressionReaderViews(reader.Reader.Token, reader.Reader.View, expressionText), "%s", "Failed to build views. Corrupt info?");
    }	
    rtrn options.All(EXPRESSION_PARSE_OPTION_BUILD_TREE) ? readerTreeRebuild<EXPRESSION_READER_TYPE>(reader.Reader.Token, reader.Reader.Tree) : 0;
}

sttc	llc::err_t	expressionReaderCloseTerm							(::llc::SReaderState<::llc::EXPRESSION_READER_TYPE> & stateReader, apod<::llc::SExpressionToken> & tokens, bool closeBoolean = true)	{
    if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_KEY), "%s", "Failed to close type.");
    while(::llc::EXPRESSION_READER_TYPE_UNARY_NOT == stateReader.CurrentElement->Type)
        if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_UNARY_NOT    , stateReader.IndexCurrentChar), "%s", "Failed to close type.");
    while(::llc::EXPRESSION_READER_TYPE_TERM_AND == stateReader.CurrentElement->Type)
        if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_AND     , stateReader.IndexCurrentChar), "%s", "Failed to close type.");
    while(::llc::EXPRESSION_READER_TYPE_TERM_OR == stateReader.CurrentElement->Type)
        if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_OR      , stateReader.IndexCurrentChar), "%s", "Failed to close type.");
    while(::llc::EXPRESSION_READER_TYPE_TERM_EQUALS == stateReader.CurrentElement->Type)
        if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_EQUALS  , stateReader.IndexCurrentChar), "%s", "Failed to close type.");
    if(closeBoolean)
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL	), "Failed to open key at index %i", stateReader.IndexCurrentChar);
    return 0;
}

sttc llc::err_t expressionRulesSet(::llc::SExpressionReader & reader) {
    stxp ::llc::SReaderRule<::llc::EXPRESSION_READER_TYPE> rules[] =
        { {::llc::EXPRESSION_READER_TYPE_LITERAL, "\"", ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::EXPRESSION_READER_TYPE_LITERAL, true}
        , {::llc::EXPRESSION_READER_TYPE_LITERAL, "'" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::EXPRESSION_READER_TYPE_LITERAL, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "\"", ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_LITERAL}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "'" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_LITERAL}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "==", ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_EQUALS, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "&&", ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_AND, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "||", ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_OR, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "//", ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_UNKNOWN, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "." , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_KEY, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "?" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, ":" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "{" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_KEY}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "}" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::EXPRESSION_READER_TYPE_TERM_KEY}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "[" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_INDEX}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "]" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::EXPRESSION_READER_TYPE_TERM_INDEX, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "(" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_TERM_ANY}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, ")" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::EXPRESSION_READER_TYPE_TERM_ANY, true}
        , {::llc::EXPRESSION_READER_TYPE_UNKNOWN, "!" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::EXPRESSION_READER_TYPE_UNARY_NOT, true}
        };
    reader.Reader.Rule = rules; rtrn ::llc::size(rules);
}

sttc    llc::err_t      expressionReaderProcessStringCharacter  (::llc::SReader<::llc::EXPRESSION_READER_TYPE> & reader, ::llc::SExpressionReaderState & expressionReaderState, const ::llc::vcst_t & expression)	{
    ::llc::SReaderState<::llc::EXPRESSION_READER_TYPE> & stateReader = reader.State; apod<::llc::SExpressionToken> & tokens = reader.Token;
    if(stateReader.Flags.Escaping && 'u' == stateReader.CharCurrent) {
        stateReader.IndexCurrentChar								+= 1;	// skip the u to get the next 4 digits.
        if_true_fef(expression.size() - stateReader.IndexCurrentChar < 4, "End of stream during unicode code point parsing. JSON length: %u. Current index: %u.", expression.size(), stateReader.IndexCurrentChar);
        info_printf("Unicode code point found: %4.4s", &expression[stateReader.IndexCurrentChar]);
        if_fail_fe(tokens.push_back({stateReader.IndexCurrentElement, ::llc::EXPRESSION_READER_TYPE_CODEPOINT, false, {stateReader.IndexCurrentChar, stateReader.IndexCurrentChar + 4}}));
        stateReader.CurrentElement									= &tokens[stateReader.IndexCurrentElement];
        stateReader.IndexCurrentChar								+= 3;	// Parse unicode code point
    }
    else if(false == stateReader.Flags.Escaping && '\\' == stateReader.CharCurrent) {
        stateReader.Flags.Escaping = true;
        rtrn 0;
    }
    else if(false == stateReader.Flags.Escaping && expressionReaderState.ClosingQuotes == stateReader.CharCurrent) {
        if_fail_fef(::llc::readerRulesExecute(reader, expression), "Failed to close string elment. %s", "Unknown error.");
        if(expressionReaderState.ClosingCondition && stateReader.CurrentElement->Type == ::llc::EXPRESSION_READER_TYPE_TERM_BOOL)
            if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL, stateReader.IndexCurrentChar + 1), "%s", "Failed to close type.");
        stateReader.Flags.InsideString = false;
        if(stateReader.IndexCurrentChar >= expression.size() - 1) {
            if(stateReader.IndexCurrentChar == expression.size() - 1) ++stateReader.IndexCurrentChar;
            if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
            if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_KEY), "%s", "Failed to close type.");
            if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_ANY), "%s", "Failed to close type.");
        }
        stateReader.Flags.ExpectingSeparator = true;
    }
    else {
        cnst b8_t rawControl = 0 <= ::llc::vcst_t{"\b\f\n\r\t"}.find(stateReader.CharCurrent);
        if_true_fef((stateReader.CharCurrent < 0x20 && false == rawControl) || ((u0_t)stateReader.CharCurrent) > 0xFE, "Invalid character: %i (%u) '%c'.", stateReader.CharCurrent, (::llc::uc_t)stateReader.CharCurrent, stateReader.CharCurrent);
        if_true_fef(stateReader.Flags.Escaping && false == rawControl && 0 > ::llc::vcst_t{"\\\"'bfnrt"}.find(stateReader.CharCurrent), "Cannot escape character: %i (%u) '%c'.", stateReader.CharCurrent, (u0_t)stateReader.CharCurrent, stateReader.CharCurrent);
    }
    stateReader.Flags.Escaping = false;
    rtrn 0;
}

sttc	llc::err_t	expressionReaderProcessDocCharacter		(::llc::SReader<::llc::EXPRESSION_READER_TYPE> & reader, ::llc::SExpressionReaderState & stateDoc, cnst ::llc::vcst_t & expressionText)	{
    ::llc::SReaderState<::llc::EXPRESSION_READER_TYPE> & stateReader = reader.State; apod<::llc::SExpressionToken> & tokens = reader.Token;
    if(0 == tokens.size()) {
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_ANY, stateReader.IndexCurrentChar), "Failed to open expression at index %i", stateReader.IndexCurrentChar);
    }
#define test_first_position()	if_true_fef(0 == stateReader.CharCurrent, "Character found at invalid position. Index: %u. Character: %c.", stateReader.IndexCurrentChar, stateReader.CharCurrent);
#define skip_if_escaping()		if(true == stateReader.Flags.Escaping) break
    cnst ::llc::err_t iRule = ::llc::readerRuleFind(reader, expressionText);
    cnst ::llc::EXPRESSION_READER_TYPE ruleType = 0 <= iRule ? reader.Rule[iRule].Type : ::llc::EXPRESSION_READER_TYPE_UNKNOWN;
    switch(ruleType) {
    case ::llc::EXPRESSION_READER_TYPE_LITERAL:
        if_true_fef(stateReader.Flags.ExpectingSeparator, "Separator expected, found: %c (%i).", stateReader.CharCurrent, (int32_t)stateReader.CharCurrent);
        if_fail_fef(::llc::readerRulesExecute(reader, expressionText), "Failed to open string at index %i", stateReader.IndexCurrentChar);
        stateReader.Flags.InsideString				= true;
        stateDoc.ClosingQuotes						= stateReader.CharCurrent;
        break;
    case ::llc::EXPRESSION_READER_TYPE_UNKNOWN:
        if(::llc::is_space(stateReader.CharCurrent)) {
            if(stateReader.CurrentElement && ::llc::EXPRESSION_READER_TYPE_KEY == stateReader.CurrentElement->Type) {
                if_fail_fef(::llc::readerCloseType(stateReader, tokens, stateReader.CurrentElement->Type, stateReader.IndexCurrentChar), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin());
                stateReader.Flags.ExpectingSeparator = true;
            }
            ::llc::skipToNextCharacter(stateReader.IndexCurrentChar, expressionText);
            --stateReader.IndexCurrentChar;
        }
        else if(0 <= iRule) {
            if(::llc::EXPRESSION_READER_TYPE_KEY == stateReader.CurrentElement->Type) {
                if_fail_fef(::llc::readerCloseType(stateReader, tokens, stateReader.CurrentElement->Type, stateReader.IndexCurrentChar), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin());
                stateReader.Flags.ExpectingSeparator = true;
            }
            cnst ::llc::err_t iEnd = expressionText.find('\n', stateReader.IndexCurrentChar);
            stateReader.IndexCurrentChar = 0 <= iEnd ? (::llc::u2_t)iEnd : expressionText.size();
        }
        else {
            if_true_fef(stateReader.Flags.ExpectingSeparator, "Separator expected, found: %c (%i).", stateReader.CharCurrent, (int32_t)stateReader.CharCurrent);
            stxp ::llc::EXPRESSION_READER_TYPE keyParents[] = {::llc::EXPRESSION_READER_TYPE_TERM_KEY, ::llc::EXPRESSION_READER_TYPE_TERM_INDEX, ::llc::EXPRESSION_READER_TYPE_TERM_ANY, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL, ::llc::EXPRESSION_READER_TYPE_TERM_AND, ::llc::EXPRESSION_READER_TYPE_TERM_OR, ::llc::EXPRESSION_READER_TYPE_TERM_EQUALS, ::llc::EXPRESSION_READER_TYPE_UNARY_NOT};
            if(0 <= ::llc::view<cnst ::llc::EXPRESSION_READER_TYPE>{keyParents}.find(stateReader.CurrentElement->Type)) {
                if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_KEY, stateReader.IndexCurrentChar), "Failed to open key at index %i", stateReader.IndexCurrentChar);
            }
            else if(0x20 > stateReader.CharCurrent || 0x7F < stateReader.CharCurrent) {
                error_printf("Invalid character: %c. Only ascii printable characters are allowed in expressions.", stateReader.CharCurrent);
            }
        }
        break;
    case ::llc::EXPRESSION_READER_TYPE_TERM_EQUALS:
    case ::llc::EXPRESSION_READER_TYPE_TERM_AND:
    case ::llc::EXPRESSION_READER_TYPE_TERM_OR:
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fe(::llc::readerRulesExecute(reader, expressionText));
        stateReader.IndexCurrentChar += reader.Rule[iRule].Symbol.size() - 1;
        break;
    case ::llc::EXPRESSION_READER_TYPE_KEY:
        stateReader.Flags.ExpectingSeparator		= false;
        test_first_position();
        skip_if_escaping();
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_KEY			), "%s", "Failed to close type.");
        ++stateReader.IndexCurrentChar;
        ::llc::skipToNextCharacter(stateReader.IndexCurrentChar, expressionText);	// Skip blanks after this.
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_KEY			, stateReader.IndexCurrentChar), "Failed to open key at index %i", stateReader.IndexCurrentChar);
        --stateReader.IndexCurrentChar;
        break;
    case ::llc::EXPRESSION_READER_TYPE_TERM_BOOL:
        test_first_position();
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens, reader.Rule[iRule].Symbol != "?"), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fef(::llc::readerRulesExecute(reader, expressionText), "Failed to open evaluation at index %i", stateReader.IndexCurrentChar + 1);
        stateDoc.ClosingCondition = reader.Rule[iRule].Symbol == ":";
        break;
    case ::llc::EXPRESSION_READER_TYPE_TERM_KEY:
        if(::llc::READER_COMMAND_OPEN_TERM == reader.Rule[iRule].Command)
            if_true_fef(stateReader.Flags.ExpectingSeparator, "%s", "This character can only be used after the . separator, so this requirement should be canceled already.");
        if(::llc::READER_COMMAND_CLOSE_CURRENT == reader.Rule[iRule].Command) {
            stateReader.Flags.ExpectingSeparator = false;
            if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        }
        if_fail_fe(::llc::readerRulesExecute(reader, expressionText));
        break;
    case ::llc::EXPRESSION_READER_TYPE_TERM_INDEX:
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_KEY			), "%s", "Failed to close type.");
        if(::llc::READER_COMMAND_CLOSE_CURRENT == reader.Rule[iRule].Command) {
            while(::llc::EXPRESSION_READER_TYPE_UNARY_NOT == stateReader.CurrentElement->Type)
                if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_UNARY_NOT, stateReader.IndexCurrentChar), "%s", "Failed to close type.");
            if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL), "%s", "Failed to close type.");
        }
        if_fail_fe(::llc::readerRulesExecute(reader, expressionText));
        break;
    case ::llc::EXPRESSION_READER_TYPE_TERM_ANY:
        if(::llc::READER_COMMAND_OPEN_TERM == reader.Rule[iRule].Command)
            if_true_fef(stateReader.Flags.ExpectingSeparator, "%s", "This character can only be used after some separator, so this requirement should be canceled already.");
        if(::llc::READER_COMMAND_CLOSE_CURRENT == reader.Rule[iRule].Command) {
            stateReader.Flags.ExpectingSeparator = false;
            if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        }
        if_fail_fe(::llc::readerRulesExecute(reader, expressionText));
        break;
    case ::llc::EXPRESSION_READER_TYPE_UNARY_NOT:
        skip_if_escaping();
        if_fail_fef(::llc::readerRulesExecute(reader, expressionText), "Failed to open expression at index %i", stateReader.IndexCurrentChar);
        break;
    default: rtrn -1;
    }
    if(stateReader.IndexCurrentChar >= expressionText.size() - 1) { // if this is the last character, make sure to close open key and root expression
        if(stateReader.IndexCurrentChar == expressionText.size() - 1)
            ++stateReader.IndexCurrentChar;
        if_fail_fef(::expressionReaderCloseTerm	(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_ANY), "%s", "Failed to close type.");
    }
    stateReader.Flags.Escaping	= false;
    return 0;
}

llc::err_t			llc::expressionReaderParseStep			(SExpressionReader & reader, cnst vcst_t & expressionText, cnst SExpressionParseOptions & )	{
    if(0 == reader.Reader.Rule.size()) if_fail_fe(::expressionRulesSet(reader));
    rtrn readerParseStep<EXPRESSION_READER_TYPE>(reader.Reader, expressionText, [&reader](SReader<EXPRESSION_READER_TYPE> & tokenReader, vcst_t text) {
        if(tokenReader.State.Flags.InsideString) {
            if_fail_fef(::expressionReaderProcessStringCharacter(tokenReader, reader.State, text), "text:%.*s", LLC_VIEW_ARGS(text));
        }
        else {
            if_fail_fef(::expressionReaderProcessDocCharacter   (tokenReader, reader.State, text), "text:%.*s", LLC_VIEW_ARGS(text));
        }
        rtn0;
    });
}

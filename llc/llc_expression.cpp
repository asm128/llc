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

#define seterr_break_if(condition, format, ...)	\
    if(condition) {								\
        errVal					= -1;			\
        error_printf(format, __VA_ARGS__);		\
        break;									\
    }

#define seterr_if(condition, format, ...)	\
    if(condition) {							\
        errVal					= -1;		\
        error_printf(format, __VA_ARGS__);	\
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

sttc    llc::err_t      expressionReaderProcessStringCharacter  (::llc::SReaderState<::llc::EXPRESSION_READER_TYPE> & stateReader, ::llc::SExpressionReaderState & expressionReaderState, apod<::llc::SExpressionToken> & tokens, const ::llc::vcst_t & expression)	{
    ::llc::SToken<::llc::EXPRESSION_READER_TYPE>    currentElement      = {0, ::llc::EXPRESSION_READER_TYPE_UNKNOWN, false, {}};
    ::llc::err_t			                        errVal		        = 0;
    switch(stateReader.CharCurrent) {
    default:
        seterr_break_if(stateReader.CharCurrent < 0x20 || ((u0_t)stateReader.CharCurrent) > 0xFE, "Invalid character: %i (%u) '%c'.", stateReader.CharCurrent, (::llc::uc_t)stateReader.CharCurrent, stateReader.CharCurrent);
        seterr_break_if(stateReader.Flags.Escaping, "Cannot escape character: %i (%u) '%c'.", stateReader.CharCurrent, (u0_t)stateReader.CharCurrent, stateReader.CharCurrent);
        break;
    case 'b': case 'f': case 'n': case 'r': case 't':
        break;	// these characters are both valid as part of the string and as escapable characters.
    case '\b': case '\f': case '\n': case '\r': case '\t':
        break;	// these characters are both valid as part of the string and as escapable characters.
    case 'u':
        if(false == stateReader.Flags.Escaping)
            break;
        stateReader.IndexCurrentChar								+= 1;	// skip the u to get the next 4 digits.
        seterr_break_if(expression.size() - stateReader.IndexCurrentChar < 4, "End of stream during unicode code point parsing. JSON length: %u. Current index: %u.", expression.size(), stateReader.IndexCurrentChar);
        llc_expression_info_printf("Unicode code point found: %4.4s", &expression[stateReader.IndexCurrentChar]);
        currentElement										= {stateReader.IndexCurrentElement, ::llc::EXPRESSION_READER_TYPE_CODEPOINT, false, {stateReader.IndexCurrentChar, stateReader.IndexCurrentChar + 4}};
        seterr_if(llc::failed(tokens.push_back(currentElement)), "%s", "");
        stateReader.CurrentElement									= &tokens[stateReader.IndexCurrentElement];
        stateReader.IndexCurrentChar								+= 3;	// Parse unicode code point
        break;
    case '\\'	:
        if(false == stateReader.Flags.Escaping) {
            stateReader.Flags.Escaping										= true;
            return 0;
        }
        break;
    case '"'	:case '\''	:
        if(false == stateReader.Flags.Escaping && expressionReaderState.ClosingQuotes == stateReader.CharCurrent) {
            seterr_if(llc::failed(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_LITERAL, stateReader.IndexCurrentChar + 1)), "Failed to close string elment. %s", "Unknown error.");
            if(expressionReaderState.ClosingCondition && stateReader.CurrentElement->Type == ::llc::EXPRESSION_READER_TYPE_TERM_BOOL) {
                if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL, stateReader.IndexCurrentChar + 1), "%s", "Failed to close type.");
            }
            stateReader.Flags.InsideString									= false;
            if(stateReader.IndexCurrentChar >= expression.size() - 1) { // if this is the last character, make sure to close open key and root expression
                if(stateReader.IndexCurrentChar == expression.size() - 1)
                    ++stateReader.IndexCurrentChar;
                if_fail_fef(::expressionReaderCloseTerm	(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
                if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_KEY), "%s", "Failed to close type.");
                if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_ANY), "%s", "Failed to close type.");
            }
            stateReader.Flags.ExpectingSeparator							= true;	// actually we expect the separator AFTER calling jsonCloseElement(). However, such function doesn't care about this value, so we can simplify the code by reversing the operations.
        }
    }
    stateReader.Flags.Escaping										= false;
    return errVal;
}

sttc	llc::err_t	expressionReaderProcessDocCharacter		(::llc::SReaderState<::llc::EXPRESSION_READER_TYPE> & stateReader, ::llc::SExpressionReaderState & stateDoc, apod<::llc::SExpressionToken> & tokens, cnst ::llc::vcst_t & expressionText)	{
    if(0 == tokens.size()) {
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_ANY, stateReader.IndexCurrentChar), "Failed to open expression at index %i", stateReader.IndexCurrentChar);
    }
#define test_first_position()	if_true_fef(0 == stateReader.CharCurrent, "Character found at invalid position. Index: %u. Character: %c.", stateReader.IndexCurrentChar, stateReader.CharCurrent);
#define skip_if_escaping()		if(true == stateReader.Flags.Escaping) break
    switch(stateReader.CharCurrent) {
    case '"'	:case '\''	:
        if_true_fef(stateReader.Flags.ExpectingSeparator, "Separator expected, found: %c (%i).", stateReader.CharCurrent, (int32_t)stateReader.CharCurrent);
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_LITERAL, stateReader.IndexCurrentChar), "Failed to open string at index %i", stateReader.IndexCurrentChar);	// skip the " character in order to set the begin the string
        stateReader.Flags.InsideString				= true;
        stateDoc.ClosingQuotes						= stateReader.CharCurrent;
        break;
    default	:
        if_true_fef(stateReader.Flags.ExpectingSeparator, "Separator expected, found: %c (%i).", stateReader.CharCurrent, (int32_t)stateReader.CharCurrent);
        if( ::llc::EXPRESSION_READER_TYPE_TERM_KEY		== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_TERM_INDEX	== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_TERM_ANY		== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_TERM_BOOL		== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_TERM_AND		== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_TERM_OR		== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_TERM_EQUALS	== stateReader.CurrentElement->Type
         || ::llc::EXPRESSION_READER_TYPE_UNARY_NOT		== stateReader.CurrentElement->Type
         ) {
            if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_KEY, stateReader.IndexCurrentChar), "Failed to open key at index %i", stateReader.IndexCurrentChar);
        }
        else if(0x20 > stateReader.CharCurrent || 0x7F < stateReader.CharCurrent)
            error_printf("Invalid character: %c. Only ascii printable characters are allowed in expressions.", stateReader.CharCurrent);
        break;
    case '/': // Possible EOL trailig inline comment if followed by a second / slash, forming a // trailign inline comment 
        skip_if_escaping();
        if( ::llc::EXPRESSION_READER_TYPE_KEY	== stateReader.CurrentElement->Type ) {
            if_fail_fef(::llc::readerCloseType(stateReader, tokens, stateReader.CurrentElement->Type, stateReader.IndexCurrentChar), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin(), "%s", "Failed to close type.");
            stateReader.Flags.ExpectingSeparator		= true;
        }
        if(stateReader.IndexCurrentChar + 1 < expressionText.size() && '/' == expressionText[stateReader.IndexCurrentChar + 1]) {	// This is an end-of-line comment.
            while(stateReader.IndexCurrentChar < expressionText.size() &&  '\n' != expressionText[stateReader.IndexCurrentChar])
                ++stateReader.IndexCurrentChar;
        }
        break;
    case '=': // could be a comparison operator if followed by a second equal sign 
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_true_fef(stateReader.IndexCurrentChar >= expressionText.size() - 1 || '=' != expressionText[stateReader.IndexCurrentChar + 1], "%s", "Invalid syntax.");
        if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        ++stateReader.IndexCurrentChar;
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_EQUALS, stateReader.IndexCurrentChar + 1), "Failed to open key at index %i", stateReader.IndexCurrentChar);

        break;
    case ' ': case '\t': case '\r': case '\n'	: case '\f'	: case '\b'	:
        skip_if_escaping();
        if(stateReader.CurrentElement && ::llc::EXPRESSION_READER_TYPE_KEY	== stateReader.CurrentElement->Type) {
            if_fail_fef(::llc::readerCloseType(stateReader, tokens, stateReader.CurrentElement->Type, stateReader.IndexCurrentChar), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin(), "%s", "Failed to close type.");
            stateReader.Flags.ExpectingSeparator		= true;
        }
        ::llc::skipToNextCharacter(stateReader.IndexCurrentChar, expressionText);	// Skip blanks after this.
        --stateReader.IndexCurrentChar;
        break;
    case '&':
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_true_fef(stateReader.IndexCurrentChar >= expressionText.size() - 1 || '&' != expressionText[stateReader.IndexCurrentChar + 1], "%s", "Invalid syntax.");
        if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        ++stateReader.IndexCurrentChar;
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_AND	, stateReader.IndexCurrentChar + 1), "Failed to open key at index %i", stateReader.IndexCurrentChar);
        break;
    case '|':
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_true_fef(stateReader.IndexCurrentChar >= expressionText.size() - 2 || '|' != expressionText[stateReader.IndexCurrentChar + 1], "%s", "Invalid syntax.");
        if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        ++stateReader.IndexCurrentChar;
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_OR		, stateReader.IndexCurrentChar + 1), "Failed to open key at index %i", stateReader.IndexCurrentChar);
        break;
    case '.':
        stateReader.Flags.ExpectingSeparator		= false;
        test_first_position();
        skip_if_escaping();
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_KEY			), "%s", "Failed to close type.");
        ++stateReader.IndexCurrentChar;
        ::llc::skipToNextCharacter(stateReader.IndexCurrentChar, expressionText);	// Skip blanks after this.
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_KEY			, stateReader.IndexCurrentChar), "Failed to open key at index %i", stateReader.IndexCurrentChar);
        --stateReader.IndexCurrentChar;
        break;
    case '?':
        test_first_position();
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::expressionReaderCloseTerm(stateReader, tokens, false), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL	, stateReader.IndexCurrentChar + 1), "Failed to open evaluation at index %i", stateReader.IndexCurrentChar + 1);
        break;
    case ':':
        test_first_position();
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::expressionReaderCloseTerm	(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL	, stateReader.IndexCurrentChar + 1), "Failed to open evaluation at index %i", stateReader.IndexCurrentChar + 1);
        stateDoc.ClosingCondition		= true;
        break;
    case '{':
        skip_if_escaping();
        if_true_fef(stateReader.Flags.ExpectingSeparator, "%s", "This character can only be used after the . separator, so this requirement should be canceled already.");
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_KEY, stateReader.IndexCurrentChar), "Failed to open expression at index %i", stateReader.IndexCurrentChar);	// Enter sub-expression
        break;
    case '}':
        test_first_position();
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::expressionReaderCloseTerm	(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fef(::llc::readerCloseType	(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_KEY	, stateReader.IndexCurrentChar), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin());
        break;
    case '[':
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_KEY			), "%s", "Failed to close type.");
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_INDEX	, stateReader.IndexCurrentChar), "Failed to open expression at index %i", stateReader.IndexCurrentChar);	// Enter sub-expression
        break;
    case ']':
        test_first_position();
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_KEY			), "%s", "Failed to close type.");
        while(::llc::EXPRESSION_READER_TYPE_UNARY_NOT == stateReader.CurrentElement->Type)
            if_fail_fef(::llc::readerCloseType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_UNARY_NOT	, stateReader.IndexCurrentChar), "%s", "Failed to close type.");
        if_fail_fef(::llc::readerCloseIfType(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_BOOL	), "%s", "Failed to close type.");
        if_fail_fef(::llc::readerCloseType	(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_INDEX	, stateReader.IndexCurrentChar + 1), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin());
        break;
    case '(':
        skip_if_escaping();
        if_true_fef(stateReader.Flags.ExpectingSeparator, "%s", "This character can only be used after some separator, so this requirement should be canceled already.");
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_TERM_ANY	, stateReader.IndexCurrentChar), "Failed to open expression at index %i", stateReader.IndexCurrentChar);	// Enter sub-expression
        break;
    case ')':
        test_first_position();
        stateReader.Flags.ExpectingSeparator		= false;
        skip_if_escaping();
        if_fail_fef(::expressionReaderCloseTerm	(stateReader, tokens), "Failed to close term at index %i", stateReader.IndexCurrentChar);
        if_fail_fef(::llc::readerCloseType	(stateReader, tokens, ::llc::EXPRESSION_READER_TYPE_TERM_ANY	, stateReader.IndexCurrentChar + 1), "Failed to close type: %s.", ::llc::get_value_label(stateReader.CurrentElement->Type).begin());
        break;
    case '!':
        skip_if_escaping();
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, ::llc::EXPRESSION_READER_TYPE_UNARY_NOT	, stateReader.IndexCurrentChar + 1), "Failed to open expression at index %i", stateReader.IndexCurrentChar);	// Enter sub-expression
        break;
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
    rtrn readerParseStep<EXPRESSION_READER_TYPE>(reader.Reader, expressionText, [&reader](SReader<EXPRESSION_READER_TYPE> & tokenReader, vcst_t text) {
        if(tokenReader.State.Flags.InsideString) {
            if_fail_fef(::expressionReaderProcessStringCharacter(tokenReader.State, reader.State, tokenReader.Token, text), "text:%.*s", LLC_VIEW_ARGS(text));
        }
        else {
            if_fail_fef(::expressionReaderProcessDocCharacter   (tokenReader.State, reader.State, tokenReader.Token, text), "text:%.*s", LLC_VIEW_ARGS(text));
        }
        rtn0;
    });
}

#include "llc_parse.h"
#include "llc_array_pod.h"
#include "llc_safe.h"
#include "llc_math.h"
#include <ctype.h>

llc::err_t	llc::skipToNextCharacter		(u2_t & indexCurrentChar, vcst_c & expression)		{
	vcst_t			trimmed;
	if_fail_fe(expression.slice(trimmed, indexCurrentChar));
	err_t			count;
	if_fail_fe(count = ltrim(trimmed, trimmed, SPACE_CHARACTERS));
	indexCurrentChar += count;
	return 0;
}
llc::err_t			llc::parseArbitraryBaseInteger	(u2_t base, vcst_t symbolList, vcst_t sourceChars, u3_t * number_)	{
	u2_t					totalCharsProcessed							= 0;
	string					stringToParse								= {};
	for(u2_t iChar = 0; iChar < sourceChars.size() && 0 != sourceChars[iChar];) {
		const char				sourceChar									= (char)tolower(sourceChars[iChar]);
		bool					bSymbolProcessed							= false;
		for(u2_t iSymbol = 0; iSymbol < base; ++iSymbol) {
			if(symbolList[iSymbol] == sourceChar) {
				bSymbolProcessed							= true;
				if_fail_fe(stringToParse.push_back(sourceChar));
				++iChar;
				++totalCharsProcessed;
				break;
			}
		}

		if(!bSymbolProcessed)
			break;	// number ends with any character that is not a symbol
	}
	if_fail_fe(reverse(stringToParse));		// we assigned the digits backwards so we need to reverse the string.
	u3_t					number										= 0;
	totalCharsProcessed	= 0;
	for(u2_t iChar = 0; iChar < stringToParse.size() && 0 != stringToParse[iChar];) {
		bool											bSymbolProcessed							= false;
		for( u2_t iSymbol = 0; iSymbol < base; ++iSymbol )
			if(symbolList[iSymbol] == stringToParse[iChar]) {
				number										+= iSymbol * powui(base, totalCharsProcessed);
				bSymbolProcessed							= true;
				++iChar;
				++totalCharsProcessed;
				break;
			}

		if(!bSymbolProcessed)
			break;	// number ends with any character that is not a symbol
	}
	llc_safe_assign(number_, number);
	return totalCharsProcessed;
}
sttc llc::err_t stripLiteralRulesSet(::llc::SStripLiteralReader & reader) {
	stxp ::llc::SReaderRule<::llc::STRIP_LITERAL_TYPE> rules[] =
		{ {::llc::STRIP_LITERAL_TYPE_UNKNOWN, "\\\\", ::llc::READER_COMMAND_OPEN_PAIR, ::llc::STRIP_LITERAL_TYPE_LITERAL}
		, {::llc::STRIP_LITERAL_TYPE_COUNT  , "\\{" , ::llc::READER_COMMAND_OPEN_PAIR, ::llc::STRIP_LITERAL_TYPE_LITERAL}
		, {::llc::STRIP_LITERAL_TYPE_TOKEN  , "\\{" , ::llc::READER_COMMAND_OPEN_PAIR, ::llc::STRIP_LITERAL_TYPE_LITERAL}
		, {::llc::STRIP_LITERAL_TYPE_TOKEN  , "\\}" , ::llc::READER_COMMAND_OPEN_PAIR, ::llc::STRIP_LITERAL_TYPE_LITERAL}
		, {::llc::STRIP_LITERAL_TYPE_UNKNOWN, "{"   , ::llc::READER_COMMAND_OPEN_LIST, ::llc::STRIP_LITERAL_TYPE_TOKEN}
		, {::llc::STRIP_LITERAL_TYPE_TOKEN  , "}"   , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::STRIP_LITERAL_TYPE_TOKEN, true}
		, {::llc::STRIP_LITERAL_TYPE_COUNT  , {}    , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::STRIP_LITERAL_TYPE_COUNT}
		, {::llc::STRIP_LITERAL_TYPE_TOKEN  , {}    , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::STRIP_LITERAL_TYPE_TOKEN}
		};
	reader.Reader.Rule = rules; reader.Reader.Root = ::llc::STRIP_LITERAL_TYPE_COUNT; reader.Reader.Term = ::llc::STRIP_LITERAL_TYPE_LITERAL;
	rtrn ::llc::size(rules);
}
llc::err_t			llc::stripLiteralParseStep		(SStripLiteralReader & reader, apod<SStripLiteralType> &, vcst_t format)		{ if(0 == reader.Reader.Rule.size()) if_fail_fe(::stripLiteralRulesSet(reader)); rtrn readerRuleParseStep(reader.Reader, format); }
llc::err_t			llc::stripLiteralParse			(SStripLiteralReader & reader, apod<SStripLiteralType> & output, vcst_t format)		{
	if_fail_fe(::stripLiteralRulesSet(reader));
	if_fail_fe(readerRuleParse(reader.Reader, format));
	if_fail_fe(output.clear());
	if(0 == format.size()) rtrn 0;
	rtrn reader.Reader.Token.for_each([&output](cnst SStripLiteralType & token) { if(token.ParentIndex) rtrn 0; SStripLiteralType flat = token; flat.Pair = flat.Container = (STRIP_LITERAL_TYPE)false; if(output.size() && STRIP_LITERAL_TYPE_LITERAL == flat.Type && flat.Type == output[output.size() - 1].Type && flat.Span.Begin == output[output.size() - 1].Span.End) { output[output.size() - 1].Span.End = flat.Span.End; rtrn 0; } rtrn output.push_back(flat); });
}
llc::err_t			llc::stripLiteralGetViews		(aobj<vcst_t> & out_views, const view<const SStripLiteralType> & in_resultOfParser, vcst_t in_format)		{
	for(u2_t iType = 0; iType < in_resultOfParser.size(); ++iType) {
		const SStripLiteralType					& type						= in_resultOfParser[iType];
		vcst_t						view						= {};
		u2_t										offsetView					= 0;
		u2_t										lenView						= 0;
		if(type.Type == STRIP_LITERAL_TYPE_TOKEN) {
			offsetView									= min(in_format.size() - 1, type.Span.Begin + 1);
			lenView										= type.Span.End - type.Span.Begin - 2;
		}
		else if(type.Type == STRIP_LITERAL_TYPE_LITERAL) {
			offsetView									= min(in_format.size() - 1, type.Span.Begin);
			lenView										= min(in_format.size() - type.Span.Begin, type.Span.End - type.Span.Begin);
		}
		if(0 >= lenView)
			continue;
		view										= {&in_format[offsetView], lenView};
		if_fail_fe(out_views.push_back(view));
	}
	return 0;
}

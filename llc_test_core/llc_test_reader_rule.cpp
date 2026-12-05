#include "llc_reader.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(READER_RULE_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(READER_RULE_TEST_RESULT, BINARY_PARSE	, 0, "Reader rules rejected explicit-length binary input.");
GDEFINE_ENUM_VALUED(READER_RULE_TEST_RESULT, BINARY_TOKENS	, 1, "Reader rules produced the wrong binary token spans.");
GDEFINE_ENUM_VALUED(READER_RULE_TEST_RESULT, TEXT_PARSE		, 2, "Reader rules rejected nested text input.");
GDEFINE_ENUM_VALUED(READER_RULE_TEST_RESULT, TEXT_TOKENS	, 3, "Reader rules produced empty or incorrect text tokens.");
GDEFINE_ENUM_VALUED(READER_RULE_TEST_RESULT, UNCLOSED		, 4, "Reader rules accepted an unclosed list.");
GDEFINE_ENUM_VALUED(READER_RULE_TEST_RESULT, TOKEN_RANGE	, 5, "Reader rules narrowed the existing token type range.");

enum READER_RULE_TEST_TYPE : ::llc::u0_t { READER_RULE_TEST_TYPE_ROOT, READER_RULE_TEST_TYPE_TERM, READER_RULE_TEST_TYPE_MAGIC, READER_RULE_TEST_TYPE_LIST, READER_RULE_TEST_TYPE_LIMIT = 127, READER_RULE_TEST_TYPE_UNKNOWN = 255 };

::llc::err_t test_reader_rule(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	cnst ::llc::u0_t png[] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A}, mz[] = {'M', 'Z', 0}, binaryData[] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A, '{', 'M', 'Z', 0, '}'};
	cnst ::llc::vcst_t pngView = {(cnst ::llc::sc_t*)png, ::llc::size(png)}, mzView = {(cnst ::llc::sc_t*)mz, ::llc::size(mz)}, binary = {(cnst ::llc::sc_t*)binaryData, ::llc::size(binaryData)};
	cnst ::llc::SReaderRule<READER_RULE_TEST_TYPE> rules[] =
		{ {READER_RULE_TEST_TYPE_UNKNOWN, pngView, ::llc::READER_COMMAND_OPEN_TOKEN, READER_RULE_TEST_TYPE_MAGIC}
		, {READER_RULE_TEST_TYPE_UNKNOWN, mzView, ::llc::READER_COMMAND_OPEN_TOKEN, READER_RULE_TEST_TYPE_MAGIC}
		, {READER_RULE_TEST_TYPE_UNKNOWN, "{", ::llc::READER_COMMAND_OPEN_LIST, READER_RULE_TEST_TYPE_LIST}
		, {READER_RULE_TEST_TYPE_LIST, "}", ::llc::READER_COMMAND_CLOSE_CURRENT, READER_RULE_TEST_TYPE_ROOT}
		, {READER_RULE_TEST_TYPE_ROOT, {}, ::llc::READER_COMMAND_CLOSE_CURRENT, READER_RULE_TEST_TYPE_ROOT}
		};
	::llc::SReader<READER_RULE_TEST_TYPE> reader; reader.Rule = rules; reader.Root = READER_RULE_TEST_TYPE_ROOT; reader.Term = READER_RULE_TEST_TYPE_TERM;
	LLC_TEST_REQUIRE(errors, READER_RULE_TEST_RESULT_BINARY_PARSE, ::llc::failed(::llc::readerRuleParse(reader, binary)));
	LLC_TEST_CHECKF(errors, READER_RULE_TEST_RESULT_BINARY_TOKENS, 4 != reader.Token.size() || reader.State.NestLevel || reader.Token[0].Span.End != binary.size(), "tokens:%u nest:%i root end:%u source:%u.", reader.Token.size(), reader.State.NestLevel, reader.Token[0].Span.End, binary.size());
	LLC_TEST_CHECK(errors, READER_RULE_TEST_RESULT_BINARY_TOKENS, reader.Token[1].Type != READER_RULE_TEST_TYPE_MAGIC || reader.Token[1].Span.Begin || reader.Token[1].Span.End != pngView.size());
	LLC_TEST_CHECK(errors, READER_RULE_TEST_RESULT_BINARY_TOKENS, reader.Token[2].Type != READER_RULE_TEST_TYPE_LIST || !reader.Token[2].Container || reader.Token[2].Span.Begin != pngView.size() || reader.Token[2].Span.End != binary.size());
	LLC_TEST_CHECK(errors, READER_RULE_TEST_RESULT_BINARY_TOKENS, reader.Token[3].Type != READER_RULE_TEST_TYPE_MAGIC || reader.Token[3].Span.Begin != pngView.size() + 1 || reader.Token[3].Span.End != binary.size() - 1);

	cnst ::llc::vcst_t text = "alpha{beta}omega";
	LLC_TEST_REQUIRE(errors, READER_RULE_TEST_RESULT_TEXT_PARSE, ::llc::failed(::llc::readerRuleParse(reader, text)));
	LLC_TEST_CHECKF(errors, READER_RULE_TEST_RESULT_TEXT_TOKENS, 5 != reader.Token.size() || 0 <= reader.Token.find([](cnst ::llc::SToken<READER_RULE_TEST_TYPE> & token) { rtrn READER_RULE_TEST_TYPE_TERM == token.Type && token.Span.Begin == token.Span.End; }), "tokens:%u.", reader.Token.size());
	::llc::vcst_t alpha, beta, omega; if_fail_fe(::llc::tokenView(text, reader.Token[1], alpha)); if_fail_fe(::llc::tokenView(text, reader.Token[3], beta)); if_fail_fe(::llc::tokenView(text, reader.Token[4], omega));
	LLC_TEST_CHECKF(errors, READER_RULE_TEST_RESULT_TEXT_TOKENS, alpha != "alpha" || beta != "beta" || omega != "omega", "alpha:%.*s beta:%.*s omega:%.*s.", LLC_VIEW_ARGS(alpha), LLC_VIEW_ARGS(beta), LLC_VIEW_ARGS(omega));
	LLC_TEST_CHECK(errors, READER_RULE_TEST_RESULT_UNCLOSED, 0 <= ::llc::readerRuleParse(reader, "{x"));
	cnst ::llc::SToken<READER_RULE_TEST_TYPE> limit = {0, READER_RULE_TEST_TYPE_LIMIT, false, {}};
	LLC_TEST_CHECKF(errors, READER_RULE_TEST_RESULT_TOKEN_RANGE, limit.Type != READER_RULE_TEST_TYPE_LIMIT, "type:%i expected:%i.", limit.Type, READER_RULE_TEST_TYPE_LIMIT);
	rtrn 0;
}

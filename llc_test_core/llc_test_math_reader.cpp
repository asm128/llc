#include "llc_test_core.h"
#include "llc_math_reader.h"
#include "llc_parse.h"
#include "llc_expression.h"
#include "llc_json.h"
#include "llc_xml_reader.h"

::llc::err_t test_expression(::llc::ATestError & errors, ::llc::vcst_t outputFolder);
::llc::err_t test_json(::llc::ATestError & errors, ::llc::vcst_t outputFolder);
::llc::err_t test_xml(::llc::ATestError & errors, ::llc::vcst_t outputFolder);

GDEFINE_ENUM_TYPE(MATH_READER_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, RULES    , 0, "Math configuration did not install generic rules.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, TOKENS   , 1, "Generic reader produced invalid math tokens.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, CORPUS   , 2, "Generic reader did not tokenize 500 literal course expressions.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, FEATURES , 3, "Course corpus lacks required math notation.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, BINARY   , 4, "The same rules machinery did not match binary signatures.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, EXISTING , 5, "The migrated strip-literal reader changed behavior.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, JSON_RULES, 6, "The JSON reader rule migration changed behavior.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, XML_RULES , 7, "The XML reader rule migration changed behavior.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, EXPRESSION_RULES, 8, "The expression reader rule migration changed behavior.");

stct SMathReaderExercise { ::llc::vcst_t Source, Expression; };
stxp SMathReaderExercise mathReaderExercises[] = {
#include "llc_math_reader_openstax.inc"
};

GDEFINE_ENUM_TYPE (BINARY_READER_TYPE, ::llc::s0_t);
GDEFINE_ENUM_VALUE(BINARY_READER_TYPE, ROOT   ,  0);
GDEFINE_ENUM_VALUE(BINARY_READER_TYPE, TERM   ,  1);
GDEFINE_ENUM_VALUE(BINARY_READER_TYPE, MAGIC  ,  2);
GDEFINE_ENUM_VALUE(BINARY_READER_TYPE, UNKNOWN, -1);

sttc ::llc::err_t mathTokenCheck(cnst ::llc::SReader<::llc::MATH_READER_TYPE> & reader, ::llc::vcst_t source) {
	if_zero_fef(reader.Token.size(), "%s", "No tokens.");
	if_true_fef(reader.State.NestLevel || reader.Token[0].Span.Begin || reader.Token[0].Span.End != source.size(), "nest:%i root:%u..%u source:%u.", reader.State.NestLevel, reader.Token[0].Span.Begin, reader.Token[0].Span.End, source.size());
	rtrn reader.Token.for_each([source](cnst ::llc::SToken<::llc::MATH_READER_TYPE> & token) {
		if_true_fef(token.Span.Begin > token.Span.End || token.Span.End > source.size(), "span:%u..%u source:%u.", token.Span.Begin, token.Span.End, source.size());
		rtrn 0;
	});
}

sttc ::llc::err_t binaryRuleCheck(::llc::vcst_t source, ::llc::vcst_t magic) {
	::llc::SReaderRule<BINARY_READER_TYPE> rules[] =
		{ {BINARY_READER_TYPE_UNKNOWN, magic, ::llc::READER_COMMAND_OPEN_PAIR, BINARY_READER_TYPE_MAGIC}
		, {BINARY_READER_TYPE_ROOT, {}, ::llc::READER_COMMAND_CLOSE_CURRENT, BINARY_READER_TYPE_ROOT}
		};
	::llc::SReader<BINARY_READER_TYPE> reader;
	reader.Rule = rules; reader.Root = BINARY_READER_TYPE_ROOT; reader.Term = BINARY_READER_TYPE_TERM;
	if_fail_fe(::llc::readerRuleParse(reader, source));
	if_true_fef(0 > reader.Token.find([](cnst ::llc::SToken<BINARY_READER_TYPE> & token) { rtrn token.Pair && BINARY_READER_TYPE_MAGIC == token.Type; }), "%s", "Magic token not found.");
	rtrn 0;
}

::llc::err_t test_math_reader(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	::llc::SReader<::llc::MATH_READER_TYPE> reader;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_RULES, ::llc::failed(::llc::mathReaderRulesSet(reader)));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_RULES, szof(::llc::SToken<::llc::MATH_READER_TYPE>) != szof(::llc::s2_t) + szof(::llc::MATH_READER_TYPE) + szof(::llc::sliceu2_t));
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_TOKENS, ::llc::failed(::llc::readerRuleParse(reader, "log_2(8)=3")));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_TOKENS, ::llc::failed(mathTokenCheck(reader, "log_2(8)=3")));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_TOKENS, 0 > reader.Token.find([](cnst ::llc::SToken<::llc::MATH_READER_TYPE> & token) { rtrn token.Pair && token.Container; }));

	::llc::u2_t passed = 0;
	::llc::b8_t power = false, logarithm = false, root = false, base = false, constant = false, trigonometry = false;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_CORPUS, ::llc::failed(::llc::view<cnst SMathReaderExercise>{mathReaderExercises}.for_each([&](cnst SMathReaderExercise & exercise) {
		cnst ::llc::err_t status = ::llc::readerRuleParse(reader, exercise.Expression);
		cnst ::llc::err_t shape = ::llc::failed(status) ? -1 : mathTokenCheck(reader, exercise.Expression);
		LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_CORPUS, ::llc::failed(status) || ::llc::failed(shape), "source:%.*s expression:%.*s status:%i shape:%i.", LLC_VIEW_ARGS(exercise.Source), LLC_VIEW_ARGS(exercise.Expression), status, shape);
		if(0 <= status && 0 <= shape) ++passed;
		if(0 <= status) if_fail_fe(reader.Token.for_each([&](cnst ::llc::SToken<::llc::MATH_READER_TYPE> & token) { ::llc::vcst_t text; if_fail_fe(::llc::tokenView(exercise.Expression, token, text)); if(token.Pair && text == "^") power = true; if(token.Pair && text == "_") base = true; if(token.Type == ::llc::MATH_READER_TYPE_TERM) { if(0 <= text.find(::llc::vcst_t{"log"})) logarithm = true; if(0 <= text.find(::llc::vcst_t{"sqrt"}) || 0 <= text.find(::llc::vcst_t{"root"})) root = true; if(0 <= text.find(::llc::vcst_t{"pi"})) constant = true; if(0 <= text.find(::llc::vcst_t{"sin"}) || 0 <= text.find(::llc::vcst_t{"cos"}) || 0 <= text.find(::llc::vcst_t{"tan"})) trigonometry = true; } rtrn 0; }));
		rtrn 0;
	})));
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_CORPUS, 500 != ::llc::size(mathReaderExercises) || 500 != passed, "literal:%u passed:%u.", ::llc::size(mathReaderExercises), passed);
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_FEATURES, !(power && logarithm && root && base && constant && trigonometry), "power:%u log:%u root:%u base:%u constant:%u trig:%u.", power, logarithm, root, base, constant, trigonometry);

	cnst ::llc::u0_t dll[] = {'M', 'Z', 0, 0}, object[] = {0x7F, 'E', 'L', 'F'}, png[] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A}, fat[] = {0xEB, 0x3C, 0x90, 0};
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_BINARY, ::llc::failed(binaryRuleCheck({(cnst ::llc::sc_t*)dll, ::llc::size(dll)}, {(cnst ::llc::sc_t*)dll, 2})));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_BINARY, ::llc::failed(binaryRuleCheck({(cnst ::llc::sc_t*)object, ::llc::size(object)}, {(cnst ::llc::sc_t*)object, 4})));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_BINARY, ::llc::failed(binaryRuleCheck({(cnst ::llc::sc_t*)png, ::llc::size(png)}, {(cnst ::llc::sc_t*)png, 8})));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_BINARY, ::llc::failed(binaryRuleCheck({(cnst ::llc::sc_t*)fat, ::llc::size(fat)}, {(cnst ::llc::sc_t*)fat, 3})));

	::llc::SStripLiteralReader stripReader;
	::llc::apod<::llc::SStripLiteralType> stripTokens;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_EXISTING, ::llc::failed(::llc::stripLiteralParse(stripReader, stripTokens, "{hh}:{mm}")));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_EXISTING, 5 != stripTokens.size() || ::llc::STRIP_LITERAL_TYPE_LITERAL != stripTokens[0].Type || ::llc::STRIP_LITERAL_TYPE_TOKEN != stripTokens[1].Type || ::llc::STRIP_LITERAL_TYPE_LITERAL != stripTokens[2].Type || ::llc::STRIP_LITERAL_TYPE_TOKEN != stripTokens[3].Type || ::llc::STRIP_LITERAL_TYPE_LITERAL != stripTokens[4].Type || stripTokens[1].Container);
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_EXISTING, ::llc::failed(::llc::stripLiteralParse(stripReader, stripTokens, "\\{hh}:{mm}")));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_EXISTING, 3 != stripTokens.size() || ::llc::STRIP_LITERAL_TYPE_LITERAL != stripTokens[0].Type || ::llc::STRIP_LITERAL_TYPE_TOKEN != stripTokens[1].Type || ::llc::STRIP_LITERAL_TYPE_LITERAL != stripTokens[2].Type);
	::llc::asc_t formatted;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_EXISTING, ::llc::failed(::llc::expressionStringFormat("\\{hh}:{mm}", [](::llc::vcst_c & key, ::llc::vcst_t & value) { if(key != "mm") rtrn -1; value = "04"; rtrn 0; }, formatted)));
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_EXISTING, formatted != ::llc::vcst_t{"\\{hh}:04"}, "formatted:%.*s", LLC_VIEW_ARGS(formatted));
	cnst ::llc::vcst_t jsonText = "{\"name\":\"value\",\"array\":[1,true,null,{\"nested\":\"x\"}],\"escaped\":\"a\\u0041\"}";
	::llc::SJSONReader jsonReader; ::llc::asc_t jsonRoundTrip;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_JSON_RULES, ::llc::failed(::llc::jsonParse(jsonReader, jsonText, ::llc::JSON_PARSE_STRICT)));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_JSON_RULES, 0 == jsonReader.Reader.Rule.size() || jsonReader.Reader.Token.size() != jsonReader.Reader.View.size() || jsonReader.Reader.Token.size() != jsonReader.Reader.Tree.size());
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_JSON_RULES, ::llc::failed(::llc::jsonWrite(jsonReader[0], jsonReader.Reader.View, jsonRoundTrip)));
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_JSON_RULES, jsonRoundTrip != jsonText, "expected:%.*s actual:%.*s", LLC_VIEW_ARGS(jsonText), LLC_VIEW_ARGS(jsonRoundTrip));
	cnst ::llc::vcst_t xmlText = "<?xml version=\"1.0\"?><Root attribute=\"value\"><Child>text</Child><Child/></Root>";
	::llc::SXMLReader xmlReader; ::llc::vcst_t xmlValue;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_XML_RULES, ::llc::failed(::llc::xmlParse(xmlReader, xmlText)));
	cnst ::llc::err_t rootNode = ::llc::xmlNodeChild(xmlReader, xmlText, 0, "Root");
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_XML_RULES, ::llc::failed(rootNode));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_XML_RULES, 0 == xmlReader.Rule.size() || xmlReader.State.NestLevel || -1 != xmlReader.State.IndexCurrentElement || 0 != xmlReader.State.CurrentElement);
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_XML_RULES, ::llc::failed(::llc::xmlNodeAttribute(xmlReader, xmlText, rootNode, "attribute", xmlValue)));
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_XML_RULES, xmlValue != "value", "attribute:%.*s", LLC_VIEW_ARGS(xmlValue));
	cnst ::llc::err_t childNode = ::llc::xmlNodeChild(xmlReader, xmlText, rootNode, "Child");
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_XML_RULES, ::llc::failed(childNode));
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_XML_RULES, ::llc::failed(::llc::xmlNodeText(xmlReader, xmlText, childNode, xmlValue)));
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_XML_RULES, xmlValue != "text", "text:%.*s", LLC_VIEW_ARGS(xmlValue));
	cnst ::llc::vcst_t expressions[] =
		{ "application.test_udp"
		, "weight == bpm"
		, "children[('1')] == children['1']"
		, "!(alive) && (married || alive)"
		, "married && alive ? !alive : 'unknown'"
		, "parents['1'].property.(properties[!!!selection.active || married ? '1' : (selection.index)].name)"
		};
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_EXPRESSION_RULES, ::llc::failed(::llc::view<cnst ::llc::vcst_t>{expressions}.for_each([&](cnst ::llc::vcst_t & expression) {
		::llc::SExpressionReader expressionReader; cnst ::llc::err_t result = ::llc::expressionReaderParse(expressionReader, expression, ::llc::EXPRESSION_PARSE_LLC);
		LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_EXPRESSION_RULES, ::llc::failed(result) || 0 == expressionReader.Reader.Rule.size() || expressionReader.Reader.Token.size() != expressionReader.Reader.View.size() || expressionReader.Reader.Token.size() != expressionReader.Reader.Tree.size(), "expression:%.*s result:%i tokens:%u views:%u tree:%u", LLC_VIEW_ARGS(expression), result, expressionReader.Reader.Token.size(), expressionReader.Reader.View.size(), expressionReader.Reader.Tree.size());
		rtrn 0;
	})));
	always_printf("Generic rules tokenized %u/500 literal OpenStax exercises and four binary signatures.", passed);
	rtrn 0;
}

#ifdef LLC_MATH_READER_STANDALONE
int main() {
	::llc::ATestError errors;
	cnst ::llc::err_t statusMath = test_math_reader(errors, {});
	cnst ::llc::err_t statusExpression = test_expression(errors, ".\\x64.Debug");
	cnst ::llc::err_t statusJSON = test_json(errors, {});
	cnst ::llc::err_t statusXML = test_xml(errors, {});
	cnst ::llc::u2_t failures = ::llc::testErrorCount(errors);
	always_printf("Reader rules standalone: %u checks, %u failures, status:%i/%i/%i/%i.", ::llc::testCheckCount(errors), failures, statusMath, statusExpression, statusJSON, statusXML);
	rtrn (::llc::failed(statusMath) || ::llc::failed(statusExpression) || ::llc::failed(statusJSON) || ::llc::failed(statusXML) || failures) ? 1 : 0;
}
#endif

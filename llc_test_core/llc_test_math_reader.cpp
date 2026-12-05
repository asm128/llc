#include "llc_test_core.h"
#include "llc_math_reader.h"

GDEFINE_ENUM_TYPE(MATH_READER_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, SETUP          , 0, "Math rules were not installed on the generic reader.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, STATE_MATCH    , 1, "A math rule ignored the current reader state.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, COMMAND        , 2, "A math symbol selected or executed the wrong command sequence.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, TOKEN_SHAPE    , 3, "A math command selected the wrong token type, container bit, span, or parent.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, IMPLICIT_PAIR  , 4, "Closing a term inside a pair did not use the single implicit close-term command.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, RESET          , 5, "Reset discarded the generic reader rules.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, ORDER          , 6, "Order of operations, grouping, or unary signs evaluated incorrectly.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, POWER_ROOT     , 7, "Power or indexed-root evaluation was incorrect.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, LOGARITHM      , 8, "Common, natural, or arbitrary-base logarithm evaluation was incorrect.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, TRIG_CONSTANT  , 9, "Trigonometric evaluation, implicit multiplication, pi, or e was incorrect.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, MIXED_PAIR     , 10, "A mixed equality did not preserve or evaluate its LHR/RHR pair.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, INVALID        , 11, "An invalid expression or math-domain error was accepted.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, CORPUS_COUNT   , 12, "The course-style corpus did not execute exactly 500 calculations.");

sttc ::llc::b8_t mathReaderNear(::llc::f3_t expected, ::llc::f3_t actual) {
	cnst ::llc::f3_t scale = ::llc::max(1.0, ::llc::max(::fabs(expected), ::fabs(actual)));
	rtrn ::fabs(expected - actual) <= ::llc::math_epsilon * scale;
}

sttc ::llc::err_t mathReaderPairTreeCheck(cnst ::llc::SReader<::llc::MATH_READER_TYPE> & reader, ::llc::u2_t & pairCount) {
	cnst ::llc::view<cnst ::llc::SToken<::llc::MATH_READER_TYPE>> tokens = reader.Token;
	::llc::s2_t index = 0;
	pairCount = 0;
	rtrn tokens.for_each([&](cnst ::llc::SToken<::llc::MATH_READER_TYPE> & token) {
		if(::llc::MATH_READER_TYPE_PAIR == token.Type) {
			++pairCount;
			cnst ::llc::err_t left = tokens.find([index](cnst ::llc::SToken<::llc::MATH_READER_TYPE> & child) { rtrn child.ParentIndex == index && ::llc::MATH_READER_TYPE_LHR == child.Type; });
			cnst ::llc::err_t right = tokens.find([index](cnst ::llc::SToken<::llc::MATH_READER_TYPE> & child) { rtrn child.ParentIndex == index && ::llc::MATH_READER_TYPE_RHR == child.Type; });
			if_true_fef(::llc::failed(left) || ::llc::failed(right), "Pair %i has no LHR/RHR children.", index);
		}
		++index;
		rtrn 0;
	});
}

sttc ::llc::err_t mathReaderCorpusCase
	( ::llc::ATestError & errors
	, ::llc::SReader<::llc::MATH_READER_TYPE> & reader
	, MATH_READER_TEST_RESULT category
	, ::llc::vcst_t expression
	, ::llc::f3_t expectedLeft
	, ::llc::b8_t pair
	, ::llc::f3_t expectedRight
	, ::llc::u2_t & passed
	) {
	::llc::SMathReaderResult result;
	cnst ::llc::err_t status = ::llc::mathReaderEvaluate(reader, expression, result);
	cnst bool failed = ::llc::failed(status)
		|| false == mathReaderNear(expectedLeft, result.LHR)
		|| pair != result.Pair
		|| (pair && (false == mathReaderNear(expectedRight, result.RHR) || false == result.Equal))
		|| (0 <= status && (0 == reader.Token.size() || reader.Token.size() != reader.View.size() || ::llc::MATH_READER_TYPE_LEVEL != reader.Token[reader.Token.size() - 1].Type));
	LLC_TEST_CHECKF(errors, category, failed
		, "expression:'%.*s' status:%i expected:(%.17g, %.17g) actual:(%.17g, %.17g) pair:%u equal:%u"
		, LLC_VIEW_ARGS(expression), status, expectedLeft, expectedRight, result.LHR, result.RHR, result.Pair, result.Equal);
	if(false == failed)
		++passed;
	rtrn 0;
}

sttc ::llc::err_t mathReaderCorpus
	( ::llc::ATestError & errors
	, ::llc::SReader<::llc::MATH_READER_TYPE> & reader
	, ::llc::u2_t index
	, ::llc::u2_t & passed
	) {
	if(index >= 500)
		rtrn index;
	cnst ::llc::u2_t family = index / 100;
	cnst ::llc::u2_t exercise = index % 100;
	::llc::string expression;
	::llc::f3_t expectedLeft = {};
	::llc::f3_t expectedRight = {};
	::llc::b8_t pair = false;
	MATH_READER_TEST_RESULT category = MATH_READER_TEST_RESULT_ORDER;
	switch(family) {
	case 0: {
		cnst ::llc::u2_t a = 2 + exercise % 23;
		cnst ::llc::u2_t b = 1 + exercise % 17;
		cnst ::llc::u2_t c = 2 + exercise % 13;
		cnst ::llc::u2_t d = 1 + exercise % 7;
		if(exercise & 1) {
			if_fail_fe(::llc::append_strings(expression, "-(-(", a, "+", b, ")*", c, ")-", d));
			expectedLeft = (::llc::f3_t)(a + b) * c - d;
		}
		else {
			if_fail_fe(::llc::append_strings(expression, a, "+", b, "*", c, "-", d));
			expectedLeft = (::llc::f3_t)a + b * c - d;
		}
		category = MATH_READER_TEST_RESULT_ORDER;
		break;
	}
	case 1: {
		cnst ::llc::u2_t base = 2 + exercise % 5;
		cnst ::llc::u2_t exponent = 2 + (exercise / 5) % 4;
		cnst ::llc::u2_t rootIndex = 2 + exercise % 2;
		cnst ::llc::u2_t rootValue = 2 + exercise % 9;
		cnst ::llc::u3_t radicand = ::llc::powui(rootValue, rootIndex);
		if(exercise & 1) {
			if_fail_fe(::llc::append_strings(expression, "pow(", base, ",", exponent, ")+root_", rootIndex, "(", radicand, ")"));
		}
		else {
			if_fail_fe(::llc::append_strings(expression, base, "^", exponent, "+root(", rootIndex, ",", radicand, ")"));
		}
		expectedLeft = (::llc::f3_t)::llc::powui(base, exponent) + rootValue;
		category = MATH_READER_TEST_RESULT_POWER_ROOT;
		break;
	}
	case 2: {
		cnst ::llc::u2_t base = 2 + exercise % 8;
		cnst ::llc::u2_t exponent = 1 + (exercise / 8) % 4;
		cnst ::llc::u3_t argument = ::llc::powui(base, exponent);
		cnst ::llc::u2_t natural = 1 + exercise % 5;
		if(exercise & 1) {
			if_fail_fe(::llc::append_strings(expression, "log_", base, "(", argument, ")+ln(exp(", natural, "))+log(1000)+", exercise));
		}
		else {
			if_fail_fe(::llc::append_strings(expression, "log(", base, ",", argument, ")+ln(e^", natural, ")+log10(1000)+", exercise));
		}
		expectedLeft = (::llc::f3_t)(exponent + natural + 3 + exercise);
		category = MATH_READER_TEST_RESULT_LOGARITHM;
		break;
	}
	case 3:
		if_fail_fe(::llc::append_strings(expression, "sin(pi/2+2pi*", exercise, ")+cos(2*pi*", exercise, ")+tan(pi*", exercise, ")"));
		expectedLeft = 2;
		category = MATH_READER_TEST_RESULT_TRIG_CONSTANT;
		break;
	default: {
		cnst ::llc::u2_t a = 2 + exercise % 31;
		cnst ::llc::u2_t b = 1 + (exercise * 3) % 29;
		if_fail_fe(::llc::append_strings(expression, "sqrt(", a, "^2)+abs(-", b, ")+2(pi-pi)=", a, "+", b));
		expectedLeft = expectedRight = (::llc::f3_t)(a + b);
		pair = true;
		category = MATH_READER_TEST_RESULT_MIXED_PAIR;
		break;
	}}
	if_fail_fe(mathReaderCorpusCase(errors, reader, category, expression, expectedLeft, pair, expectedRight, passed));
	rtrn mathReaderCorpus(errors, reader, index + 1, passed);
}

::llc::err_t test_math_reader(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	::llc::SReader<::llc::MATH_READER_TYPE> reader;
	::llc::err_t countRules;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_SETUP, ::llc::failed(countRules = ::llc::mathReaderRulesSet(reader)));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_SETUP, 0 == countRules || (::llc::u2_t)countRules != reader.Rule.size());
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_STATE_MATCH, 0 <= ::llc::readerRuleFind(reader, "="));

	if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true, ::llc::MATH_READER_TYPE_LEVEL, 0));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_STATE_MATCH, 0 <= ::llc::readerRuleFind(reader, "="));
	if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, false, ::llc::MATH_READER_TYPE_TERM, 0));

	cnst ::llc::err_t iPairRule = ::llc::readerRuleFind(reader, "=");
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_STATE_MATCH, ::llc::failed(iPairRule));
	cnst ::llc::SReaderRule<::llc::MATH_READER_TYPE> & pairRule = reader.Rule[iPairRule];
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_COMMAND, 1 != pairRule.Command.size());
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_COMMAND, ::llc::READER_COMMAND_OPEN_PAIR != pairRule.Command[0].Command);
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_TOKEN_SHAPE, ::llc::MATH_READER_TYPE_PAIR != pairRule.Command[0].Type || false == pairRule.Command[0].Container);

	cnst ::llc::err_t iTermRule = ::llc::readerRuleFind(reader, "+");
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_STATE_MATCH, ::llc::failed(iTermRule));
	cnst ::llc::view<cnst ::llc::SReaderCommand<::llc::MATH_READER_TYPE>> termCommands = reader.Rule[iTermRule].Command;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_COMMAND, 2 != termCommands.size());
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_COMMAND, ::llc::READER_COMMAND_CLOSE_TERM != termCommands[0].Command || ::llc::READER_COMMAND_OPEN_TERM != termCommands[1].Command);
	reader.State.IndexCurrentChar = 1;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_COMMAND, ::llc::failed(::llc::readerRuleExecute(reader, iTermRule)));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_COMMAND, 3 != reader.Token.size() || ::llc::MATH_READER_TYPE_TERM != reader.State.CurrentElement->Type);

	if_fail_fe(reader.Reset());
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_RESET, (::llc::u2_t)countRules != reader.Rule.size());
	if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_LEVEL, 0));
	if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_PAIR , 0));
	if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_LHR  , 0));
	if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, false, ::llc::MATH_READER_TYPE_TERM , 0));
	cnst ::llc::err_t iLeftEnd = ::llc::readerRuleFind(reader, {});
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_IMPLICIT_PAIR, ::llc::failed(iLeftEnd));
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_IMPLICIT_PAIR, 1 != reader.Rule[iLeftEnd].Command.size() || ::llc::READER_COMMAND_CLOSE_TERM != reader.Rule[iLeftEnd].Command[0].Command);

	stxp ::llc::vcst_t smokeExpressions[] =
		{ "-2^2=-4"
		, "2^-3=0.125"
		, "2^3^2=512"
		, "3(4+5)=27"
		, "log_2(8)=3"
		, "root_3(27)=3"
		, "sin(pi/2)+cos(0)=2"
		, "ln(e)=1"
		};
	if_fail_fe(::llc::view<cnst ::llc::vcst_t>{smokeExpressions}.for_each([&](cnst ::llc::vcst_t & expression) {
		::llc::SMathReaderResult result;
		cnst ::llc::err_t status = ::llc::mathReaderEvaluate(reader, expression, result);
		LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_MIXED_PAIR, ::llc::failed(status) || false == result.Pair || false == result.Equal, "expression:'%.*s' status:%i", LLC_VIEW_ARGS(expression), status);
		rtrn 0;
	}));

	::llc::u2_t passed = 0;
	::llc::STimer timer;
	cnst ::llc::err_t executed = mathReaderCorpus(errors, reader, 0, passed);
	timer.Frame();
	LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_CORPUS_COUNT, 500 != executed || 500 != passed, "executed:%i passed:%u", executed, passed);
	always_printf("Math reader course-style corpus: %u/500 passed in %" LLC_FMT_U3 " us (%.3f us/calculation).", passed, timer.LastTimeMicroseconds, timer.LastTimeMicroseconds / 500.0);

	stxp ::llc::vcst_t invalidExpressions[] =
		{ "1/0", "sqrt(-1)", "log(1,10)", "ln(0)", "root(2,-4)", "root(0,5)", "2+", "(2+3", "unknown(1)", "2=3=4" };
	if_fail_fe(::llc::view<cnst ::llc::vcst_t>{invalidExpressions}.for_each([&](cnst ::llc::vcst_t & expression) {
		::llc::SMathReaderResult result;
		LLC_TEST_CHECKF(errors, MATH_READER_TEST_RESULT_INVALID, 0 <= ::llc::mathReaderEvaluate(reader, expression, result), "expression:'%.*s'", LLC_VIEW_ARGS(expression));
		rtrn 0;
	}));

	::llc::SMathReaderResult pairResult;
	LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_MIXED_PAIR, ::llc::failed(::llc::mathReaderEvaluate(reader, "sqrt(81)+log_3(27)=12", pairResult)));
	::llc::u2_t pairCount = 0;
	LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_TOKEN_SHAPE
		, ::llc::failed(mathReaderPairTreeCheck(reader, pairCount))
		|| 4 != pairCount
		|| reader.Token.size() != reader.View.size()
		|| ::llc::MATH_READER_TYPE_LEVEL != reader.Token[reader.Token.size() - 1].Type
		|| -1 != reader.Token[reader.Token.size() - 1].ParentIndex);
	rtrn 0;
}

#ifdef LLC_MATH_READER_STANDALONE
int main() {
	::llc::ATestError errors;
	cnst ::llc::err_t status = test_math_reader(errors, {});
	cnst ::llc::u2_t failures = ::llc::testErrorCount(errors);
	always_printf("Math reader standalone: %u checks, %u failures, status:%i.", ::llc::testCheckCount(errors), failures, status);
	rtrn (::llc::failed(status) || failures) ? 1 : 0;
}
#endif

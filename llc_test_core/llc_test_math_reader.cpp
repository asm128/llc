#include "llc_test_core.h"
#include "llc_math_reader.h"

GDEFINE_ENUM_TYPE(MATH_READER_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, SETUP          , 0, "Math rules were not installed on the generic reader.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, STATE_MATCH    , 1, "A math rule ignored the current reader state.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, COMMAND        , 2, "A math symbol selected the wrong command sequence.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, TOKEN_SHAPE    , 3, "A math command selected the wrong token type or container bit.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, IMPLICIT_PAIR  , 4, "Closing a term inside a pair did not use the single implicit close-term command.");
GDEFINE_ENUM_VALUED(MATH_READER_TEST_RESULT, RESET          , 5, "Reset discarded the generic reader rules.");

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
    LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_TOKEN_SHAPE, termCommands[0].Container || termCommands[1].Container || ::llc::MATH_READER_TYPE_TERM != termCommands[1].Type);

    cnst ::llc::err_t iLevelEnd = ::llc::readerRuleFind(reader, {});
    LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_STATE_MATCH, ::llc::failed(iLevelEnd));
    LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_COMMAND, 1 != reader.Rule[iLevelEnd].Command.size() || ::llc::READER_COMMAND_CLOSE_TERM != reader.Rule[iLevelEnd].Command[0].Command);
    LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_STATE_MATCH, 0 <= ::llc::readerRuleFind(reader, "?"));

    if_fail_fe(reader.Reset());
    LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_RESET, (::llc::u2_t)countRules != reader.Rule.size());
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_LEVEL, 0));
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_PAIR , 0));
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_LHR  , 0));
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, false, ::llc::MATH_READER_TYPE_TERM , 0));
    cnst ::llc::err_t iLeftEnd = ::llc::readerRuleFind(reader, {});
    LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_IMPLICIT_PAIR, ::llc::failed(iLeftEnd));
    LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_IMPLICIT_PAIR, 1 != reader.Rule[iLeftEnd].Command.size() || ::llc::READER_COMMAND_CLOSE_TERM != reader.Rule[iLeftEnd].Command[0].Command);

    if_fail_fe(reader.Reset());
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_LEVEL, 0));
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_PAIR , 0));
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, true , ::llc::MATH_READER_TYPE_RHR  , 0));
    if_fail_fe(::llc::readerOpenLevel(reader.State, reader.Token, false, ::llc::MATH_READER_TYPE_TERM , 0));
    cnst ::llc::err_t iRightEnd = ::llc::readerRuleFind(reader, {});
    LLC_TEST_REQUIRE(errors, MATH_READER_TEST_RESULT_IMPLICIT_PAIR, ::llc::failed(iRightEnd));
    LLC_TEST_CHECK(errors, MATH_READER_TEST_RESULT_IMPLICIT_PAIR, 1 != reader.Rule[iRightEnd].Command.size() || ::llc::READER_COMMAND_CLOSE_TERM != reader.Rule[iRightEnd].Command[0].Command);
    rtrn 0;
}

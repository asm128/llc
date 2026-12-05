#include "llc_weight.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(WEIGHT_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, ACCUMULATE_RESULT	, 0, "weightAccumulate() rejected valid probability mass.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, ACCUMULATE_VALUE	, 1, "weightAccumulate() produced the wrong probability mass.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, ACCUMULATE_INVALID	, 2, "weightAccumulate() accepted or applied invalid probability mass.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, TOTAL_RESULT		, 3, "weightTotal() rejected a valid distribution.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, TOTAL_VALUE		, 4, "weightTotal() produced the wrong probability mass.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, NORMALIZE_RESULT	, 5, "weightNormalize() rejected a valid distribution.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, NORMALIZE_VALUE	, 6, "weightNormalize() produced the wrong probabilities.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, NORMALIZE_INVALID	, 7, "weightNormalize() accepted or modified an invalid distribution.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, BEST_RESULT		, 8, "weightBest() rejected a populated distribution.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, BEST_VALUE		, 9, "weightBest() selected the wrong mode.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, BEST_TIE			, 10, "weightBest() did not preserve the first value on a tie.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, SELECT_RESULT		, 11, "weightSelect() rejected a valid probability sample.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, SELECT_VALUE		, 12, "weightSelect() selected the wrong probability interval.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, SELECT_INVALID	, 13, "weightSelect() accepted an invalid sample or distribution.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, SELECT_OUTPUT		, 14, "weightSelect() modified its output after failure.");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, RANDOM_RANGE		, 15, "weightSample() produced a value outside [0, 1).");
GDEFINE_ENUM_VALUED(WEIGHT_TEST_RESULT, RANDOM_REPEAT		, 16, "Seeded weighted selection was not deterministic.");

::llc::err_t test_weight(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	::llc::f3_t accumulated = 1;
	cnst ::llc::err_t accumulateResult = ::llc::weightAccumulate(accumulated, 2);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_ACCUMULATE_RESULT, ::llc::failed(accumulateResult), "Result:%i.", accumulateResult);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_ACCUMULATE_VALUE, accumulated != 3, "Mass:%g, expected:3.", accumulated);
	cnst ::llc::err_t invalidAccumulated = ::llc::weightAccumulate(accumulated, -1);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_ACCUMULATE_INVALID, 0 <= invalidAccumulated || accumulated != 3, "Result:%i. Mass:%g.", invalidAccumulated, accumulated);

	::llc::f3_t distribution[] = {1, 1, 2};
	::llc::f3_t total = 99;
	cnst ::llc::err_t totalResult = ::llc::weightTotal(distribution, total);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_TOTAL_RESULT, ::llc::failed(totalResult), "Result:%i.", totalResult);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_TOTAL_VALUE, total != 4, "Total:%g, expected:4.", total);
	cnst ::llc::err_t normalized = ::llc::weightNormalize(distribution);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_NORMALIZE_RESULT, ::llc::failed(normalized), "Result:%i.", normalized);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_NORMALIZE_VALUE, distribution[0] != .25 || distribution[1] != .25 || distribution[2] != .5, "Probabilities:%g, %g, %g.", distribution[0], distribution[1], distribution[2]);

	::llc::f3_t invalid[] = {1, -1};
	cnst ::llc::err_t invalidNormalized = ::llc::weightNormalize(invalid);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_NORMALIZE_INVALID, 0 <= invalidNormalized || invalid[0] != 1 || invalid[1] != -1, "Result:%i. Weights:%g, %g.", invalidNormalized, invalid[0], invalid[1]);
	::llc::f3_t zero[] = {0, 0};
	cnst ::llc::err_t zeroNormalized = ::llc::weightNormalize(zero);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_NORMALIZE_INVALID, 0 <= zeroNormalized || zero[0] || zero[1], "Result:%i. Weights:%g, %g.", zeroNormalized, zero[0], zero[1]);

	::llc::u2_t selected = 99;
	cnst ::llc::err_t bestResult = ::llc::weightBest(distribution, selected);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_BEST_RESULT, ::llc::failed(bestResult), "Result:%i.", bestResult);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_BEST_VALUE, selected != 2, "Index:%u, expected:2.", selected);
	cnst ::llc::f3_t tied[] = {2, 2};
	if_fail_fe(::llc::weightBest(tied, selected));
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_BEST_TIE, selected != 0, "Index:%u, expected:0.", selected);

	cnst ::llc::f3_t raw[] = {1, 1, 2};
	stxp ::llc::f3_t samples[] = {0, .249, .25, .499, .5, .999};
	stxp ::llc::u2_t expected[] = {0, 0, 1, 1, 2, 2};
	cnst ::llc::err_t selectedCount = ::llc::view<cnst ::llc::f3_t>{samples}.enumerate([&](::llc::u2_t iSample, cnst ::llc::f3_t & sample) -> ::llc::err_t {
		selected = 99;
		cnst ::llc::err_t result = ::llc::weightSelect(raw, sample, selected);
		LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_SELECT_RESULT, ::llc::failed(result), "Sample:%g. Result:%i.", sample, result);
		LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_SELECT_VALUE, selected != expected[iSample], "Sample:%g. Index:%u, expected:%u.", sample, selected, expected[iSample]);
		rtrn 0;
	});
	if_fail_fe(selectedCount);
	selected = 99;
	cnst ::llc::err_t invalidSample = ::llc::weightSelect(raw, 1, selected);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_SELECT_INVALID, 0 <= invalidSample, "Result:%i.", invalidSample);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_SELECT_OUTPUT, selected != 99, "Index:%u, expected:99.", selected);
	cnst ::llc::err_t invalidDistribution = ::llc::weightSelect(invalid, .5, selected);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_SELECT_INVALID, 0 <= invalidDistribution, "Result:%i.", invalidDistribution);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_SELECT_OUTPUT, selected != 99, "Index:%u, expected:99.", selected);

	::llc::SPRNG randomA = {0x5745494748545052ULL}, randomB = {0x5745494748545052ULL};
	cnst ::llc::f3_t sample = ::llc::weightSample(randomA);
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_RANDOM_RANGE, sample < 0 || sample >= 1, "Sample:%g.", sample);
	::llc::u2_t selectedA = 99, selectedB = 99;
	if_fail_fe(::llc::weightSelect(raw, randomA, selectedA));
	(void)::llc::weightSample(randomB);
	if_fail_fe(::llc::weightSelect(raw, randomB, selectedB));
	LLC_TEST_CHECKF(errors, WEIGHT_TEST_RESULT_RANDOM_REPEAT, selectedA != selectedB || randomA.Position != randomB.Position, "Selections:%u, %u. Positions:%llu, %llu.", selectedA, selectedB, randomA.Position, randomB.Position);
	rtrn 0;
}

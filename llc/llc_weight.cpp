#include "llc_weight.h"

bool llc::weightValid(f3_t weight) nxpt {
	rtrn 0 <= weight && isfinite(weight);
}

llc::err_t llc::weightAccumulate(f3_t & weight, f3_t probability) {
	if_zero_fef(weightValid(weight), "Invalid probability weight:%g.", weight);
	if_zero_fef(weightValid(probability), "Invalid probability mass:%g.", probability);
	cnst f3_t combined = weight + probability;
	if_zero_fef(weightValid(combined), "Invalid accumulated probability mass:%g.", combined);
	weight = combined;
	rtrn 0;
}

llc::err_t llc::weightTotal(view<cnst f3_t> weights, f3_t & total) {
	f3_t accumulated = {};
	cnst err_t count = weights.for_each([&accumulated](cnst f3_t & weight) -> err_t {
		if_zero_fef(weightValid(weight), "Invalid probability weight:%g.", weight);
		cnst f3_t combined = accumulated + weight;
		if_zero_fef(weightValid(combined), "Invalid accumulated probability mass:%g.", combined);
		accumulated = combined;
		rtrn 0;
	});
	if_fail_fe(count);
	if_true_fef(0 == accumulated, "%s", "Probability mass is zero.");
	total = accumulated;
	rtrn 0;
}

llc::err_t llc::weightNormalize(view<f3_t> weights) {
	f3_t total = {};
	if_fail_fe(weightTotal(weights, total));
	cnst err_t count = weights.for_each([total](f3_t & weight) -> err_t {
		weight /= total;
		rtrn 0;
	});
	if_fail_fe(count);
	rtrn 0;
}

llc::err_t llc::weightBest(view<cnst f3_t> weights, u2_t & bestIndex) {
	f3_t total = {};
	if_fail_fe(weightTotal(weights, total));
	(void)total;
	u2_t selected = 0;
	cnst err_t count = weights.enumerate([&weights, &selected](u2_t index, cnst f3_t & weight) -> err_t {
		if(weight > weights[selected])
			selected = index;
		rtrn 0;
	});
	if_fail_fe(count);
	bestIndex = selected;
	rtrn 0;
}

llc::err_t llc::weightSelect(view<cnst f3_t> weights, f3_t sample, u2_t & selectedIndex) {
	if_true_fef(sample != sample || sample < 0 || sample >= 1, "Probability sample:%g.", sample);
	f3_t total = {};
	if_fail_fe(weightTotal(weights, total));
	f3_t accumulated = {}, target = sample * total;
	err_t selected = weights.find([&accumulated, target](cnst f3_t & weight) {
		accumulated += weight;
		rtrn target < accumulated;
	});
	if(selected < 0) {
		cnst err_t count = weights.enumerate([&selected](u2_t index, cnst f3_t & weight) -> err_t {
			if(0 < weight)
				selected = index;
			rtrn 0;
		});
		if_fail_fe(count);
	}
	if_fail_fe(selected);
	selectedIndex = (u2_t)selected;
	rtrn 0;
}

llc::err_t llc::weightSelect(view<cnst f3_t> weights, SPRNG & random, u2_t & selectedIndex) {
	rtrn weightSelect(weights, weightSample(random), selectedIndex);
}

llc::f3_t llc::weightSample(SPRNG & random) nxpt {
	rtrn (random.Next() >> 11) * (1.0 / 9007199254740992.0);
}

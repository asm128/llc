#include "llc_noise.h"
#include "llc_view.h"

#ifndef LLC_WEIGHT_H_261205
#define LLC_WEIGHT_H_261205

nmsp llc
{
	bool	weightValid		(f3_t weight) nxpt;
	err_t	weightAccumulate	(f3_t & weight, f3_t probability);
	err_t	weightTotal		(view<cnst f3_t> weights, f3_t & total);
	err_t	weightNormalize		(view<f3_t> weights);
	err_t	weightBest			(view<cnst f3_t> weights, u2_t & bestIndex);
	err_t	weightSelect		(view<cnst f3_t> weights, f3_t sample, u2_t & selectedIndex);
	err_t	weightSelect		(view<cnst f3_t> weights, SPRNG & random, u2_t & selectedIndex);
	f3_t	weightSample		(SPRNG & random) nxpt;
}

#endif // LLC_WEIGHT_H_261205

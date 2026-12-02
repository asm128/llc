#include "llc_parse.h"

#ifndef LLC_STRING_TIME_H_2026
#define LLC_STRING_TIME_H_2026

nmsp llc
{
	// Local calendar bindings: yy, MM, dd, hh, mm, ss, ff (hundredths), all two digits.
	err_t	timeStringFormat	(vcst_t format, s3_t timeInMs, asc_t & output);
	err_t	timeStringFormat	(vcst_t format, view<cnst SStripLiteralToken> tokens, s3_t timeInMs, asc_t & output);
}


#endif // LLC_STRING_TIME_H_2026
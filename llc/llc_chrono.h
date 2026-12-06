#include "llc_typeint.h"
#include "llc_parse.h"
#include "llc_array_pod.h"

#ifndef LLC_CHRONO_H_23627
#define LLC_CHRONO_H_23627

namespace llc
{
	s3_t	timeCurrent		();
	s3_t	timeCurrentInMs	();
	s3_t	timeCurrentInUs	();

	// Local calendar bindings: yy, MM, dd, hh, mm, ss, ff (hundredths), all two digits.
	err_t					timeStringFormat	(vcst_t format, s3_t timeInMs, asc_t & output);
	err_t					timeStringFormat	(vcst_t format, view<cnst SStripLiteralType> tokens, s3_t timeInMs, asc_t & output);
#pragma pack(push, 1)

	stct STimestamps {	
		u3_t	Make			= 0;
		u3_t	Load			= 0;
		u3_t	Save			= 0;
		u3_t	Send			= 0;
		u3_t	Read			= 0;
		u3_t	Sort			= 0;
		u3_t	Wipe			= 0;
		u3_t	Quit			= 0;
	};
	stct SDaylight {	
		u3_t	TimeOffset		= {};
		u2_t	OffsetMinutes	= 90;
		f2_t	ExtraRatio		= .5;
	};
#pragma pack(pop)

} // namespace

#endif // LLC_CHRONO_H_23627

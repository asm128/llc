#include "llc_sun.h"
#include "llc_chrono.h"
#include <ctime>

double					llc::calcSunlightFactor(double daylightRatioExtra, ::llc::u2_t daylightOffsetMinutes)	{ 
	cnst double				sunAngleFactor			= ::llc::calcSunPosition().Dot(::llc::n3f2_t{0, 1}.RotateZ(::llc::SCALE_DAY_MINUTES_TO_RADIANS * daylightOffsetMinutes));
	return ::llc::clamped(sunAngleFactor + daylightRatioExtra, 0.0, 1.0);
}

::llc::n3f2_t			llc::calcSunPosition	()	{ 
	cnst time_t				now						= (time_t)::llc::timeCurrent();
	tm							ltm						= {};
	#if defined(LLC_WINDOWS)
	localtime_s(&ltm, &now);
#else
	localtime_r(&now, &ltm);
#endif

	cnst ::llc::u2_t				hourInSeconds			= ltm.tm_hour * 60 * 60;
	cnst ::llc::u2_t				minsInSeconds			= ltm.tm_min * 60;
	cnst ::llc::u2_t				daySeconds				= hourInSeconds + minsInSeconds + ltm.tm_sec;

	return ::llc::n3f2_t{0, -1}.RotateZ(::llc::SCALE_DAY_SECONDS_TO_RADIANS * daySeconds);
}

#include "llc_chrono.h"
#include "llc_expression.h"
#include <time.h>

#ifndef LLC_ATMEL
#	include <chrono>
#endif

//    auto t0 = std::chrono::high_resolution_clock::now();
//    auto nanosec = t0.time_since_epoch();
//
//    std::cout << nanosec.count() << " nanoseconds since epoch" "\n";
//    std::cout << nanosec.count()/(1000000000.0 *60.0 *60.0) << " hours since epoch" "\n";
namespace llc 
{
#ifdef LLC_ATMEL
	s3_t		timeCurrent		()	{ return time(0); }
	s3_t		timeCurrentInMs	()	{ return time(0) * 1000; }
	s3_t		timeCurrentInUs	()	{ return time(0) * 1000000; }
#else
	using ::std::chrono::time_point;
	using ::std::chrono::system_clock;
	using ::std::chrono::microseconds;
	using ::std::chrono::milliseconds;
	using ::std::chrono::duration_cast;

	s3_t		timeCurrent		()	{ time_point<system_clock> nowclock = system_clock::now(); return system_clock::to_time_t(nowclock); }
	s3_t		timeCurrentInUs	()	{ time_point<system_clock> nowclock = system_clock::now(); return duration_cast<microseconds>(nowclock.time_since_epoch()).count(); }
	s3_t		timeCurrentInMs	()	{ time_point<system_clock> nowclock = system_clock::now(); return duration_cast<milliseconds>(nowclock.time_since_epoch()).count(); }
#endif
} // namespace

llc::err_t llc::timeStringFormat(vcst_t format, s3_t timeInMs, asc_t & output) {
	apod<SStripLiteralType> tokens;
	SStripLiteralReader literalReader;
	if_fail_fe(stripLiteralParse(literalReader, tokens, format));
	rtrn timeStringFormat(format, tokens, timeInMs, output);
}

llc::err_t llc::timeStringFormat(vcst_t format, view<cnst SStripLiteralType> tokens, s3_t timeInMs, asc_t & output) {
	s3_t seconds = timeInMs / 1000, milliseconds = timeInMs % 1000;
	if(milliseconds < 0) { --seconds; milliseconds += 1000; }
	cnst ::time_t time = (::time_t)seconds;
	if_true_fef((s3_t)time != seconds, "Time is outside the platform range: %" LLC_FMT_S3 ".", seconds);
	::tm local = {};
#if defined(LLC_WINDOWS)
	if_true_fe(localtime_s(&local, &time));
#elif defined(LLC_ATMEL)
	cnst ::tm * converted = ::localtime(&time);
	if_null_fe(converted);
	local = *converted;
#else
	if_null_fe(::localtime_r(&time, &local));
#endif
	cnst u2_t values[] = {
		(u2_t)((local.tm_year + 1900) % 100), (u2_t)(local.tm_mon + 1), (u2_t)local.tm_mday,
		(u2_t)local.tm_hour, (u2_t)local.tm_min, (u2_t)local.tm_sec, (u2_t)(milliseconds / 10)
	};
	sc_t digits[7][2] = {};
	for(u2_t i = 0; i < size(values); ++i) {
		digits[i][0] = (sc_t)('0' + values[i] / 10);
		digits[i][1] = (sc_t)('0' + values[i] % 10);
	}
	cnst keyval<vcst_t> bindings[] = {
		{"yy", {digits[0], 2}}, {"MM", {digits[1], 2}}, {"dd", {digits[2], 2}}, {"hh", {digits[3], 2}},
		{"mm", {digits[4], 2}}, {"ss", {digits[5], 2}}, {"ff", {digits[6], 2}}
	};
	rtrn expressionStringFormat(format, tokens, [&](vcst_c & key, vcst_t & resolved) {
		rtrn find(key, view<cnst keyval<vcst_t>>{bindings}, resolved);
	}, output);
}

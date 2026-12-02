#include "llc_string_helper.h"

//llc::err_t 		llc::formatForSize				(::llc::vcst_t text, sc_t * output, u2_t maxlen, sc_c * pre, sc_c * post)	{
//	::llc::apod<sc_t>									format							= {};
//	format.resize((u2_t)(strlen(pre) + strlen(post) + text.size() + 32));
//	memset(format.begin(), 0, format.size());
//	snprintf(format.begin(), format.size(), "%s" "%%" ".%u" "s" "%s", pre, text.size(), post);
//	return snprintf(output, maxlen, format.begin(), text.begin());
//
//}
//
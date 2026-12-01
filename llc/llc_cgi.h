#include "llc_keyval.h"
#include "llc_array_obj.h"

#ifndef LLC_WEB_CGI
#define LLC_WEB_CGI

nmsp llc
{
	err_t				querystring_split			(vcst_t input_string, aobj<vcst_t> & output_views);
	err_t				writeCGIEnvironToFile		(view<cnst kv<vcst_t>> environViews);
} // nmsp

#endif // LLC_WEB_CGI

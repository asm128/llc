#include "llc_array_static.h"
#include "llc_string.h"

#ifndef LLC_STRING_COMPOSE
#define LLC_STRING_COMPOSE

nmsp llc
{
	stin		err_t	append_string			(asc_t & output, sc_c arg)					{ if_fail_fe(output.push_back(arg)); rtrn 1; }
	tplN2ustin	err_t	append_string			(asc_t & output, sc_c (&arg)[N])			{ rtrn output.append_string(arg); }
	stin		err_t	append_string			(asc_t & output, s1_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, s2_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, s3_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, u0_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, u1_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, u2_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, u3_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, f2_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, f3_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, b8_c arg)					{ rtrn output.append_string(str(arg)); }
	stin		err_t	append_string			(asc_t & output, vcst_t arg)				{ rtrn output.append(arg); }
	stin		err_t	append_string			(asc_t & output, cnst string & arg)			{ rtrn output.append(arg); }
	tplN2ustin	err_t	append_string			(asc_t & output, cnst sstring<N> & arg)		{ rtrn output.append_string(arg); }
	tplTstin	err_t	append_string			(asc_t & output, cnst view<cnst T> & arg)	{ rtrn output.append(vcst_t{arg}); }
	tpl_vtArgs	err_t	append_strings			(asc_t & output, _tArgs&&... args)			{ 
		err_t					err			= 0;
		s2_c					results[]	= {err = (failed(err) ? -1 : append_string(output, args))..., 0}; 
		rtrn failed(err) ? err : sum<s2_t>(results); 
	}
	tplT_vtArgs	err_t	append_strings_separated	(asc_t & output, T separator, _tArgs&&... args)	{
		err_t					err			= 0;
		u2_t					len			= 0;
		s2_c					results[]	= {len = err = ((0 == len) ? append_string(output, args) : failed(err) ? -1 : append_string(output, separator, args))..., 0}; 
		rtrn failed(err) ? err : sum<s2_t>(results); 
	}
	stin	err_t	appendNclosd			(asc_t & output, vcst_c & textToEnclose) 														{ rtrn append_strings(output, '{', textToEnclose,'}'); }
	stin	err_t	appendBraced			(asc_t & output, vcst_c & textToEnclose) 														{ rtrn append_strings(output, '[', textToEnclose,']'); }
	stin	err_t	appendQuoted			(asc_t & output, vcst_c & textToEnclose) 														{ rtrn append_strings(output, '"', textToEnclose,'"'); }
	stin	err_t	appendGtlted			(asc_t & output, vcst_c & textToEnclose) 														{ rtrn append_strings(output, '<', textToEnclose,'>'); }
	stin	err_t	appendNclosd			(asc_t & output, vcst_c & textToQuote, vcst_c & openChars, vcst_c & closeChars)					{ rtrn append_strings(output, openChars, textToQuote, closeChars); }
	stin	err_t	appendNclosd			(asc_t & output, vcst_c & textToQuote, char openChar, sc_c closeChar)							{ rtrn append_strings(output, openChar, textToQuote, closeChar); }
	stin	err_t	appendNclosd			(asc_t & output, vcst_c & textToQuote, char encloserChar)										{ rtrn append_strings(output, encloserChar, textToQuote, encloserChar); }
	stin	err_t	appendNclosd			(asc_t & output, vcst_c & textToQuote, char prefix, vcst_c & openChars, vcst_c & closeChars)		{ rtrn append_strings(output, prefix, openChars, textToQuote, closeChars); }
	stin	err_t	appendNclosdPrefixed	(asc_t & output, vcst_c & textToQuote, char prefix, sc_c encloser) 							{ rtrn append_strings(output, prefix, encloser, textToQuote, encloser); }
	stin	err_t	appendNclosdPrefixed	(asc_t & output, vcst_c & textToQuote, char prefix, sc_c openCh, sc_c closeCh) 				{ rtrn append_strings(output, prefix, openCh, textToQuote, closeCh); }
	stin	err_t	appendNclosdPrefixed	(asc_t & output, vcst_c & textToEnclose, b8_t prependSeparator = false, sc_t separator = ',')	{ rtrn prependSeparator ? appendNclosdPrefixed(output, textToEnclose, separator, '{', '}') : appendNclosd(output, textToEnclose); }
	stin	err_t	appendBracedPrefixed	(asc_t & output, vcst_c & textToEnclose, b8_t prependSeparator = false, sc_t separator = ',')	{ rtrn prependSeparator ? appendNclosdPrefixed(output, textToEnclose, separator, '[', ']') : appendBraced(output, textToEnclose); }
	stin	err_t	appendQuotedPrefixed	(asc_t & output, vcst_c & textToEnclose, b8_t prependSeparator = false, sc_t separator = ',')	{ rtrn prependSeparator ? appendNclosdPrefixed(output, textToEnclose, separator, '"')      : appendQuoted(output, textToEnclose); }
	stin	err_t	appendGtltedPrefixed	(asc_t & output, vcst_c & textToEnclose, b8_t prependSeparator = false, sc_t separator = ',')	{ rtrn prependSeparator ? appendNclosdPrefixed(output, textToEnclose, separator, '<', '>') : appendGtlted(output, textToEnclose); }

	tydf		function<err_t(asc_t&)>			FAppend;
} // nmsp

#endif // LLC_STRING_COMPOSE

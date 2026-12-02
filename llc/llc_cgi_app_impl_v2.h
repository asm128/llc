#include "llc_cgi_runtime.h"

#ifndef LLC_CGI_APP_IMPL_V2_H_23627
#define LLC_CGI_APP_IMPL_V2_H_23627

#ifdef LLC_WINDOWS
#	ifndef LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT
#		define LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT()	\
int WINAPI	WinMain									\
	(	_In_		HINSTANCE	hInstance			\
	,	_In_opt_	HINSTANCE	hPrevInstance		\
	,	_In_		LPSTR		lpCmdLine			\
	,	_In_		int			nShowCmd			\
	) {												\
	(void)hInstance, (void)hPrevInstance, (void)lpCmdLine, (void)nShowCmd;		\
	return ::llc::cgiMain(__argc, __argv, environ);	\
}
#	endif
#else
#	ifndef LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT
#		define LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT()
#	endif
#endif

#ifndef LLC_CGI_JSON_APP_IMPL
#	define LLC_CGI_JSON_APP_IMPL()							\
int			main	(int argc, sc_t** argv, sc_t**envv)	{	\
	return ::llc::cgiMain(argc, argv, envv);				\
}															\
LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT();
#endif

#endif // LLC_CGI_APP_IMPL_V2_H_23627

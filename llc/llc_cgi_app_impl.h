#include "llc_cgi_runtime.h"

#ifndef LLC_CGI_APP_IMPL_H_23627
#define LLC_CGI_APP_IMPL_H_23627

#ifdef LLC_WINDOWS
	#define LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT()				\
		int WINAPI			WinMain								\
			(	_In_			HINSTANCE	/*hInstance		*/	\
			,	_In_opt_		HINSTANCE	/*hPrevInstance	*/	\
			,	_In_			LPSTR		/*lpCmdLine		*/	\
			,	_In_			int			/*nShowCmd		*/	\
			) {												\
			return ::cgiMain(__argc, __argv, environ);		\
		}
#else
	#define LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT()
#endif

#define LLC_CGI_JSON_APP_IMPL()																\
	llc::err_t 		generate_output		(::llc::SCGIRuntimeValues & runtimeValues, ::llc::string & output);			\
	llc::err_t 		cgiMain				(int argc, sc_t** argv, sc_t**envv)		{	\
		::llc::SCGIRuntimeValues	runtimeValues;											\
		::llc::cgiRuntimeValuesLoad(runtimeValues, {(sc_c**)argv, (u2_t)argc});		\
		::llc::apod<sc_t>			output;													\
		if_fail_fe(::llc::append_strings(output, "Content-type: application/json\r\n"));				\
		::generate_output(runtimeValues, output);											\
		output.push_back('\0');																\
		fprintf(stdout, "%.*s", LLC_VIEW_ARGS(output));										\
		return 0;																			\
	}					\
	int						main				(int argc, sc_t** argv, sc_t**envv)		{ return ::cgiMain(argc, argv, envv); }	\
	LLC_CGI_CUSTOM_SYSTEM_ENTRY_POINT();

#endif // LLC_CGI_APP_IMPL_H_23627

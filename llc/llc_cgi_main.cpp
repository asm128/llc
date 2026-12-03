#include "llc_cgi_runtime.h"

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();
LLC_USING_ASTATIC();
LLC_USING_N2();

llc::err_t 		llc_cgi_generate_output					(::llc::SCGIRuntimeValues & runtimeValues, ::llc::string & output);
llc::err_t 		llc::cgiMain							(::llc::SRuntimeValues & runtimeValues)	{
		SCGIRuntimeValues		cgiRuntimeValues(runtimeValues);
		cgiRuntimeValuesLoad(cgiRuntimeValues);
		string					output;
		::llc_cgi_generate_output(cgiRuntimeValues, output);
		fprintf(stdout, "%.*s", LLC_VIEW_ARGS(output));
		return 0;
}

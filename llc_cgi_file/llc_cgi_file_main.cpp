#include "llc_cgi.h"
#include "llc_cgi_module.h"
#include "llc_string_helper.h"
#include "llc_json_expression.h"
#include "llc_parse.h"
#include "llc_file.h"
#include "llc_chrono.h"
#include "llc_string_compose.h"



#include "llc_socket_client.h"

sttc llc::err_t		cgiBootstrap	(cnst ::llc::SCGIRuntimeValues & runtimeValues, ::llc::string & output)										{
	{	// Prepare CGI environment and request content packet to save to disk.
		::llc::string filename;
		if_fail_fe(::llc::append_strings(filename, "la_betty_criminal_at_", ::llc::str(::llc::timeCurrent()), ".jpg"));
		if_fail_fe(::llc::fileFromMemory(filename, runtimeValues.Content.Body));
	}
	if_fail_fe(::llc::append_strings(output, "{\"code\":200, \"message\": \"OK\"}"));
	return 0;
}

sttc llc::err_t		cgiMain				(::llc::SRuntimeValues & runtimeValues)	{
	::llc::SCGIRuntimeValues	cgiRuntimeValues(runtimeValues);
	if_fail_fe(llc::cgiRuntimeValuesLoad(cgiRuntimeValues));
	::llc::string			html;
	if(::llc::failed(::cgiBootstrap(cgiRuntimeValues, html))) {
		printf("%s\r\n", "Content-Type: text/html"
			"\r\nCache-Control: no-store"
			"\r\n\r\n"
			"<html><head><title>Internal server error</title></head><body>Failed to process request.</body></html>"
			"\r\n"
			"\r\n"
		);
	}
	else {
		printf("%s\r\n", "Content-Type: application/json"
			"\r\nCache-Control: no-store"
			"\r\n\r\n"
		);
		html.push_back('\0');
		printf("%.*s", LLC_VIEW_ARGS(html));
#ifdef LLC_WINDOWS
		OutputDebugStringA(html.begin());
#endif
	}
	return 0;
}

LLC_OS_ENTRY_POINT(::cgiMain);
// https://articulo.mercadolibre.com.ar/MLA-800947708-lora-sx1276-esp32-bt-wifi-kit-desarrollo-con-display-arduino-_JM

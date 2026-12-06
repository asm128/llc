#include "blitter.h"

#include "llc_cgi_runtime.h"

LLC_USING_TYPEINT();
usns llc;

LLC_OS_ENTRY_POINT(cgiMain);

err_t			jsonFail						(string & output, vcst_t textToLog, vcst_t status)	{
	error_printf("%.*s", LLC_VIEW_ARGS(textToLog));
	output											= vcst_t{"Status: "};
	if_fail_fe(output.append(status)						);
	if_fail_fe(output.append("\r\nContent-Type: application/json\r\n\r\n"));
	if_fail_fe(output.append("{ \"status\":")		);
	if_fail_fe(output.append(status			)	);
	if_fail_fe(output.append(", \"description\" :\""));
	if_fail_fe(output.append(		textToLog		)	);
	if_fail_fe(output.append("\" }\r\n")				);
	return 0;
}

err_t			llc_cgi_generate_output			(SCGIRuntimeValues & runtimeValues, string & output)	{
	SHTTPAPIRequest								requestReceived					= {};
	bool												isCGIEnviron					= httpRequestInit(requestReceived, runtimeValues, true);
	aobj<kv<vcst_t>>			environViews;
	if_fail_fe(environViews.append(runtimeValues.RuntimeValues.EntryPointArgs.Environment));
	if (isCGIEnviron) {
		if_fail_fe(output.append("Content-type: application/json\r\n"));
		if_fail_fe(output.append("\r\n"));
	}

	vcst_c						configFileName					= "itwapi.json";
	::blt::SBlitter										app								= {};
	if_fail_fe(::blt::requestProcess(app.ExpressionReader, app.Query, requestReceived, app.ExpansionKeyStorage));
	if_fail_fef(::blt::loadConfig(app, "./blitter.json"), "%s",configFileName.begin());
	const s3_t										result							= ::blt::queryProcess(app.LoadCache, app.Databases, app.ExpressionReader, app.Query, app.Folder, output);
	if_true_fef(0 > result, "%s", "Failed to load blitter databases.");
	if(output.size()) {
		OutputDebugStringA(output.begin());
		OutputDebugStringA("\n");
	}
	return 0;
}

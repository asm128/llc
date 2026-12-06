#include "llc_base64.h"
#include "llc_file.h"
#include "llc_runtime.h"

sttc llc::err_t		b64Main		(::llc::SRuntimeValues & runtimeValues) {
	cnst ::llc::SCommandLineArgs	& args			= runtimeValues.EntryPointArgs;
	if_true_vef(-1, 1 > args.Positionals.size(), "Usage:"
		"\n- `%.*s -f -- <file to encode>  [<output filename>]` "
		"\n- `%.*s <text to encode> [<output filename>]`"
		, LLC_VIEW_ARGS(args.ProgramName)
		, LLC_VIEW_ARGS(args.ProgramName)
		);
	::llc::vcsc_t		source			= args.Positionals[0];
	::llc::vcst_t		filename;
	if(args.Positionals.size() < 2) {
		filename		= args.Positionals[1];
	}
	::llc::b8_c			fromFile		= 0 <= ::llc::argsOptionIndex(args, "f");
	::llc::b8_c			decode			= 0 <= ::llc::argsOptionIndex(args, "d");
	::llc::as0_t		bytes;
	if(fromFile) {
		if_fail_fe(::llc::fileToMemory(source, bytes));
		source		= bytes;
	}
	::llc::string		output			= {};
	if_fail_fef(::llc::base64(source, output, decode), "source=\"\"\"\n%.*s\n\"\"\" decode=%s.", LLC_VIEW_ARGS(source), (::llc::sc_c*)::llc::b82st(decode));
	if_fail_fe(::llc::log_print(output));
	//
	if(filename.size()) {
		if_fail_fe(::llc::fileFromMemory(filename, output));
	}
	return 0;
}

LLC_OS_ENTRY_POINT(::b64Main);

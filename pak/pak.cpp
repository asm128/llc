#include "llc_file_pack.h"
#include "llc_runtime.h"

sttc llc::err_t				pakMain			(::llc::SRuntimeValues & runtimeValues) {
	cnst ::llc::SCommandLineArgs	& args			= runtimeValues.EntryPointArgs;
	if_zero_vef(-1, args.Positionals.size(), "Usage:"
		"\n- `%.*s <input folder name> [output file name]`"
		"\n- `%.*s -u -- <input file name> [output folder name]`"
		, LLC_VIEW_ARGS(args.ProgramName)
		, LLC_VIEW_ARGS(args.ProgramName)
		);
	::llc::vcst_c					pathSource		= args.Positionals[0];
	::llc::vcst_c					pathTarget		= (args.Positionals.size() < 2) ? ::llc::vcst_t{} : args.Positionals[1];
	::llc::b8_c						unpak			= 0 <= ::llc::argsOptionIndex(args, "u");
	if(unpak) {
		if_fail_fe(::llc::unpak(pathSource, pathTarget));
	}
	else
		if_fail_fe(::llc::pak(pathSource, pathTarget));
	return 0;
}

LLC_OS_ENTRY_POINT(::pakMain);

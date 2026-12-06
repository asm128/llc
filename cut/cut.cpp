#include "llc_log.h"
#include "llc_file.h"
#include "llc_runtime.h"

using namespace llc;

sttc ::llc::err_t					cutMain						(::llc::SRuntimeValues & runtimeValues)	{
	cnst ::llc::SCommandLineArgs	& args							= runtimeValues.EntryPointArgs;
	if_true_vef(-1, 1 > args.Positionals.size(), "Usage:"
		"\n- `%.*s <file to split>`"
		"\n- `%.*s -j -- <file to join>`"
		, LLC_VIEW_ARGS(args.ProgramName)
		, LLC_VIEW_ARGS(args.ProgramName)
		);
	cnst ::llc::vcst_t				fileName							= args.Positionals[0];
	cnst ::llc::b8_c					join								= 0 <= ::llc::argsOptionIndex(args, "j");
	if(join) {
		llc::err_t							countJoined						;
		if_fail_fef(countJoined = ::llc::fileJoin(fileName), "Failed to join file. Disk full? File name: %.*s.", LLC_VIEW_ARGS(fileName));
		info_printf("%u parts joined.", countJoined);
	}
	else {
		::llc::u2_t						countParts						;
		if_fail_fef(countParts = ::llc::fileSplit(fileName, 10*1024*1024), "Failed to split file: %.*s.", LLC_VIEW_ARGS(fileName));
		info_printf("File split into %u parts.", countParts);
	}
	for(::llc::u2_t iArg = 1; iArg < args.Positionals.size(); ++iArg)
		info_printf("Unknown parameter: %.*s.", LLC_VIEW_ARGS(args.Positionals[iArg]));
	return 0;
}

LLC_OS_ENTRY_POINT(::cutMain);

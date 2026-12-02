#include "llc_cgi_module.h"
#include "llc_module.h"
#include "llc_string_compose.h"

#if defined(LLC_WINDOWS)
#	include <Windows.h>
#endif

llc::err_t		llc::loadCGIModule				(SCGIModule & loadedModule, vcst_t moduleName)				{
	string		moduleNameNullTerminated;
	if_fail_fe(append_strings(moduleNameNullTerminated, moduleName));
	if_null_fef(loadedModule.Handle = LLC_LOAD_MODULE(moduleNameNullTerminated.begin()), "Cannot load module: %.*s.", LLC_VIEW_ARGS(moduleNameNullTerminated));
	tydf	SCGIModule::TRegistry				TRegistry;
	cnst view<cnst STypeIdentifier>		funcnames			= TRegistry::get_types();
	cnst view<cnst DATA_TYPE>			members			= TRegistry::get_data_type_ids();
	for(u2_t iMember = 0, countMembers = members.size(); iMember < countMembers; ++iMember) {
		if(members[iMember] != DATA_TYPE_FUN)
			break;
		if_null_ef((&loadedModule.Handle)[iMember + 1], "Failed to load module function: %.*s.", LLC_VIEW_ARGS(funcnames[iMember].Name));
	}
	return 0;
}

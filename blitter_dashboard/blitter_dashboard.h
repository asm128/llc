#include "llc_framework.h"
#include "llc_dialog.h"
#include "llc_dialog_controls.h"
#include "llc_gui_inputbox.h"
#include "llc_gui_control_list.h"
#include "blitter.h"

#ifndef BLITTER_DASHBOARD_H_23627
#define BLITTER_DASHBOARD_H_23627

namespace blt
{
	LLC_USING_TYPEINT();

	enum DASHBOARD_COMMAND : s2_t {
		DASHBOARD_COMMAND_Load,
		DASHBOARD_COMMAND_Refresh,
		DASHBOARD_COMMAND_Flush,
		DASHBOARD_COMMAND_Exit,
		DASHBOARD_COMMAND_Count,
	};

	struct SBlitterDashboard {
		::llc::mutex					LockRender			= {};
		::llc::SFramework			Framework;
		::llc::pobj<::llc::rtbgra8d32>	Offscreen			= {};

		::llc::SDialog				DialogMain			= {};
		::llc::SInputBox			ConfigInput			= {};
		::llc::SControlList			Commands				= {};
		::llc::SControlList			DatabaseRows			= {};
		::llc::cid_t				IdTitle					= ::llc::CID_INVALID;
		::llc::cid_t				IdStatus				= ::llc::CID_INVALID;
		::llc::cid_t				Viewport				= ::llc::CID_INVALID;

		::llc::string				StatusText			= {};
		::llc::aobj<::llc::string>	DatabaseRowText		= {};
		::blt::SBlitter				Blitter				= {};

									SBlitterDashboard		(::llc::SRuntimeValues & runtimeValues) : Framework(runtimeValues) {}
	};
}

#endif // BLITTER_DASHBOARD_H_23627

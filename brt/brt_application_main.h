#include "llc_socket_server.h"

#include "llc_framework.h"
#include "llc_gui.h"
#include "llc_string.h"

#include <mutex>

#ifndef APPLICATION_H_2078934982734
#define APPLICATION_H_2078934982734

namespace brt // I'm gonna use a different namespace in order to test a few things about the macros.
{
	struct SProcessHandles {
#if defined(LLC_WINDOWS)
		HANDLE				ChildStd_IN_Read		= INVALID_HANDLE_VALUE;
		HANDLE				ChildStd_IN_Write		= INVALID_HANDLE_VALUE;
		HANDLE				ChildStd_OUT_Read		= INVALID_HANDLE_VALUE;
		HANDLE				ChildStd_OUT_Write		= INVALID_HANDLE_VALUE;
		HANDLE				ChildStd_ERR_Read		= INVALID_HANDLE_VALUE;
		HANDLE				ChildStd_ERR_Write		= INVALID_HANDLE_VALUE;
#elif defined(LLC_LINUX)
		int					ChildStd_IN_Read		= -1;
		int					ChildStd_IN_Write		= -1;
		int					ChildStd_OUT_Read		= -1;
		int					ChildStd_OUT_Write		= -1;
		int					ChildStd_ERR_Read		= -1;
		int					ChildStd_ERR_Write		= -1;
#endif
	};

	struct SProcess {
#if defined(LLC_WINDOWS)
		PROCESS_INFORMATION	ProcessInfo				= {};
		STARTUPINFOA		StartInfo				= {sizeof(STARTUPINFOA)};
#elif defined(LLC_LINUX)
		struct {
			::llc::s2_t		hProcess				= -1;
			::llc::s2_t		hThread				= -1;
		} ProcessInfo;
		struct {
			int					hStdError				= -1;
			int					hStdOutput				= -1;
			int					hStdInput				= -1;
			::llc::u2_t		dwFlags				= {};
		} StartInfo;
		::llc::u2_t			ExitCode				= {};
#endif
	};

	struct SApplication {
		::llc::SFramework				Framework;
		::llc::pobj<::llc::rtbgra8d32>	Offscreen							= {};
		::llc::SSocketServer				Server								= {};
		::llc::apobj<::llc::apobj<::llc::SMessage>>	ReceivedPerClient;
		::llc::apobj<::llc::apobj<::llc::au0_t>>			ClientResponses;
		::llc::aobj<::brt::SProcess>					ClientProcesses;
		::llc::aobj<::brt::SProcessHandles>				ClientIOHandles;

		::llc::vcst_t						ProcessFileName						= "";
		::llc::vcst_t						ProcessMockPath						= "";
		::llc::vcst_t						ProcessParams						= "";
#if defined(LLC_WINDOWS)
		SECURITY_ATTRIBUTES	DefaultSecurityForPipeHandles		= {sizeof(SECURITY_ATTRIBUTES)};
#endif

		::llc::string			szCmdlineApp						= "";
		::llc::string			szCmdlineFinal						= "";

		::llc::cid_t		IdExit								= -1;

		::llc::mutex		LockGUI;
		::llc::mutex		LockRender;

										SApplication		(::llc::SRuntimeValues& runtimeValues)	: Framework(runtimeValues)		{}
	};
} // namespace

#endif // APPLICATION_H_2078934982734

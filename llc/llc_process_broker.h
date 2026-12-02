#include "llc_aobj_pobj.h"
#include "llc_string.h"
#include "llc_sync.h"

#ifdef LLC_WINDOWS
#	include <Windows.h>
#endif

#ifndef LLC_PROCESS_BROKER_H_23627
#define LLC_PROCESS_BROKER_H_23627

namespace llc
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
			s2_t				hProcess				= -1;
			s2_t				hThread				= -1;
		} ProcessInfo;
		struct {
			int					hStdError				= -1;
			int					hStdOutput				= -1;
			int					hStdInput				= -1;
			u2_t				dwFlags				= {};
		} StartInfo;
		u2_t				ExitCode				= {};
#endif
	};

	struct SProcessBrokerState;
	struct SProcessBroker {
		string					CommandLine;
		string					CommandLineApp;
		pobj<SProcessBrokerState>	State;

								SProcessBroker		();
								~SProcessBroker		();
								SProcessBroker		(cnst SProcessBroker &) = delete;
		SProcessBroker &	oper=	(cnst SProcessBroker &) = delete;
	};

	err_t		processBrokerCreate		(SProcessBroker & broker, vcu0_t request, vcst_t commandLineApp, vcst_t commandLine);
	err_t		processBrokerRun		(SProcessBroker & broker, err_t handle);
	err_t		processBrokerRead		(cnst SProcessBroker & broker, err_t handle, vcu0_t & response, vcu0_t & errorOutput);
	err_t		processBrokerInfo		(cnst SProcessBroker & broker, err_t handle, u2_t & processId, u2_t & exitCode);
	err_t		processBrokerClose		(SProcessBroker & broker, err_t handle);
	err_t		initHandles			(SProcess & process, SProcessHandles & handles);
	err_t		createChildProcess		(SProcess & process, vu0_t environmentBlock, vcst_t appPath, vsc_t commandLine, b8_t debugMessageBox = false);
#if defined(LLC_WINDOWS)
	err_t		writeToPipe			(cnst SProcessHandles & handles, vcu0_t bytesToSend);
	err_t		readFromPipe			(cnst SProcess & process, cnst SProcessHandles & handles, au0_t & readBytes);
#elif defined(LLC_LINUX)
	err_t		writeToPipe			(SProcessHandles & handles, vcu0_t bytesToSend);
	err_t		readFromPipe			(SProcess & process, SProcessHandles & handles, au0_t & readBytes);
#endif
	err_t		closeProcessIO			(SProcess & process);
	err_t		closeProcess			(SProcess & process);
}

#endif // LLC_PROCESS_BROKER_H_23627

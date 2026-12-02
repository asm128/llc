#include "llc_process_broker.h"
#include "llc_string_compose.h"
#include "llc_test_core.h"
#ifdef LLC_LINUX
#	include <errno.h>
#	include <signal.h>
#	include <unistd.h>
#endif

GDEFINE_ENUM_TYPE(PROCESS_BROKER_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(PROCESS_BROKER_TEST_RESULT, EXECUTE			, 1, "SProcessBroker failed to execute the configured child.");
GDEFINE_ENUM_VALUED(PROCESS_BROKER_TEST_RESULT, COMPLETION		, 2, "SProcessBroker reported an invalid completion state.");
GDEFINE_ENUM_VALUED(PROCESS_BROKER_TEST_RESULT, STDOUT_BYTES		, 3, "SProcessBroker lost or changed standard output.");
GDEFINE_ENUM_VALUED(PROCESS_BROKER_TEST_RESULT, STDERR_BYTES		, 4, "SProcessBroker lost or changed standard error.");
GDEFINE_ENUM_VALUED(PROCESS_BROKER_TEST_RESULT, EMPTY_INPUT		, 5, "SProcessBroker mishandled a request without standard input.");
GDEFINE_ENUM_VALUED(PROCESS_BROKER_TEST_RESULT, REQUEST			, 6, "SProcessBroker accepted a request without an environment terminator.");

#ifdef LLC_WINDOWS
sttc DWORD WINAPI processBrokerChildTimeout(void * completed) {
	if(WAIT_OBJECT_0 != WaitForSingleObject((HANDLE)completed, 15000))
		ExitProcess(124);
	rtrn 0;
}

::llc::err_t testProcessEchoChild() {
	HANDLE completed = CreateEventA(0, TRUE, FALSE, 0);
	if_null_fe(completed);
	HANDLE watchdog = CreateThread(0, 0, ::processBrokerChildTimeout, completed, 0, 0);
	if(0 == watchdog) {
		CloseHandle(completed);
		rtrn -1;
	}
	::llc::err_t result;
	if_fail_e(result = []() -> ::llc::err_t {
		::llc::u0_t buffer[4096] = {};
		DWORD transferred = 0;
		for(::llc::u2_t i = 0; i < 16; ++i) {
			if(FALSE == WriteFile(GetStdHandle(STD_ERROR_HANDLE), buffer, sizeof(buffer), &transferred, 0) || transferred != sizeof(buffer))
				rtrn -1;
		}
		while(true) {
			if(FALSE == ReadFile(GetStdHandle(STD_INPUT_HANDLE), buffer, sizeof(buffer), &transferred, 0))
				rtrn ERROR_BROKEN_PIPE == GetLastError() ? 0 : -1;
			if(0 == transferred)
				rtrn 0;
			DWORD written = 0;
			if(FALSE == WriteFile(GetStdHandle(STD_OUTPUT_HANDLE), buffer, transferred, &written, 0) || written != transferred)
				rtrn -1;
		}
	}());
	cnst BOOL signaled = SetEvent(completed);
	cnst DWORD waited = WaitForSingleObject(watchdog, INFINITE);
	cnst BOOL closedThread = CloseHandle(watchdog);
	cnst BOOL closedEvent = CloseHandle(completed);
	rtrn signaled && WAIT_OBJECT_0 == waited && closedThread && closedEvent ? result : -1;
}
#elif defined(LLC_LINUX)
sttc ::llc::err_t processBrokerTestWrite(int descriptor, ::llc::vcu0_t bytes) {
	for(::llc::u2_t offset = 0; offset < bytes.size(); ) {
		cnst ssize_t written = write(descriptor, bytes.begin() + offset, bytes.size() - offset);
		if(0 > written && EINTR == errno)
			continue;
		if(0 >= written)
			rtrn -1;
		offset += (::llc::u2_t)written;
	}
	rtrn 0;
}

::llc::err_t testProcessMarkerChild() {
	stxp ::llc::sc_t marker[] = "llc process child";
	if_fail_fe(::processBrokerTestWrite(STDERR_FILENO, {(cnst ::llc::u0_t*)marker, sizeof(marker) - 1}));
	rtrn -1;
}

::llc::err_t testProcessEchoChild() {
	if(SIG_ERR == signal(SIGALRM, SIG_DFL))
		rtrn -1;
	alarm(15);
	::llc::u0_t buffer[4096] = {};
	for(::llc::u2_t i = 0; i < 16; ++i)
		if_fail_fe(::processBrokerTestWrite(STDERR_FILENO, {buffer, sizeof(buffer)}));
	for(;;) {
		cnst ssize_t count = read(STDIN_FILENO, buffer, sizeof(buffer));
		if(0 > count && EINTR == errno)
			continue;
		if(0 > count)
			rtrn -1;
		if(0 == count)
			break;
		if_fail_fe(::processBrokerTestWrite(STDOUT_FILENO, {buffer, (::llc::u2_t)count}));
	}
	alarm(0);
	rtrn 0;
}
#endif

::llc::err_t test_process_broker(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
#if defined(LLC_WINDOWS) || defined(LLC_LINUX)
	::llc::SProcessBroker broker;
	::llc::string commandLineApp, commandLine;
#ifdef LLC_WINDOWS
	::llc::sc_t modulePath[MAX_PATH] = {};
	cnst DWORD modulePathLength = GetModuleFileNameA(0, modulePath, ::llc::size(modulePath));
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_EXECUTE, 0 == modulePathLength || ::llc::size(modulePath) == modulePathLength, "Executable path length:%u.", modulePathLength);
	cnst ::llc::vcst_t modulePathView = {modulePath, modulePathLength};
	commandLineApp = modulePathView;
	if_fail_fe(::llc::append_strings(commandLine, '"', modulePathView, "\" --process-echo"));
#else
	commandLineApp = "/proc/self/exe";
	commandLine = "llc_test_core --process-echo";
#endif
	::llc::au0_t request;
	if_fail_fe(request.push_back(0));
	if_fail_fe(request.push_back(0));
	::llc::au0_t input;
	if_fail_fe(input.resize(4096));
	for(::llc::u2_t i = 0; i < input.size(); ++i)
		input[i] = (::llc::u0_t)i;
	if_fail_fe(request.append(input));
	::llc::err_t handle;
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_EXECUTE, ::llc::failed((handle = ::llc::processBrokerCreate(broker, request, commandLineApp, commandLine))), "Handle:%i.", handle);
	::llc::err_t result;
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_EXECUTE, ::llc::failed((result = ::llc::processBrokerRun(broker, handle))), "Result:%i.", result);
	::llc::vcu0_t responseView, errorView;
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_COMPLETION, ::llc::failed((result = ::llc::processBrokerRead(broker, handle, responseView, errorView))), "Result:%i.", result);
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_STDOUT_BYTES, responseView.size() != input.size(), "Output:%u, expected:%u.", responseView.size(), input.size());
	cnst ::llc::vcu0_t inputView = input;
	LLC_TEST_CHECK(errors, PROCESS_BROKER_TEST_RESULT_STDOUT_BYTES, responseView != inputView);
	stxp ::llc::u2_t expectedErrorSize = 16 * 4096;
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_STDERR_BYTES, errorView.size() != expectedErrorSize, "Error output:%u, expected:%u.", errorView.size(), expectedErrorSize);
	bool errorChanged = false;
	for(::llc::u2_t i = 0; i < errorView.size(); ++i)
		errorChanged |= 0 != errorView[i];
	LLC_TEST_CHECK(errors, PROCESS_BROKER_TEST_RESULT_STDERR_BYTES, errorChanged);
	if_fail_fe(::llc::processBrokerClose(broker, handle));

	::llc::string emptyCommandLine;
#ifdef LLC_WINDOWS
	if_fail_fe(::llc::append_strings(emptyCommandLine, '"', modulePathView, "\" --process-child"));
#else
	emptyCommandLine = "llc_test_core --process-child";
#endif
	::llc::au0_t emptyRequest;
	if_fail_fe(emptyRequest.push_back(0));
	if_fail_fe(emptyRequest.push_back(0));
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_EMPTY_INPUT, ::llc::failed((handle = ::llc::processBrokerCreate(broker, emptyRequest, commandLineApp, emptyCommandLine))), "Handle:%i.", handle);
	::llc::err_t emptyResult;
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_EMPTY_INPUT, ::llc::failed((emptyResult = ::llc::processBrokerRun(broker, handle))), "Result:%i.", emptyResult);
	stxp ::llc::sc_t marker[] = "llc process child";
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_COMPLETION, ::llc::failed((result = ::llc::processBrokerRead(broker, handle, responseView, errorView))), "Result:%i.", result);
	cnst ::llc::vcu0_t markerView = {(::llc::u0_c*)marker, ::llc::size(marker) - 1};
	LLC_TEST_CHECKF(errors, PROCESS_BROKER_TEST_RESULT_EMPTY_INPUT, responseView.size() || errorView != markerView, "Output:%u, error:%u, expected error:%u.", responseView.size(), errorView.size(), markerView.size());
	if_fail_fe(::llc::processBrokerClose(broker, handle));

	::llc::au0_t invalidRequest;
	if_fail_fe(invalidRequest.push_back(0));
	LLC_TEST_REQUIREF(errors, PROCESS_BROKER_TEST_RESULT_REQUEST, ::llc::failed((handle = ::llc::processBrokerCreate(broker, invalidRequest, commandLineApp, commandLine))), "Handle:%i.", handle);
	::llc::err_t invalidResult;
	LLC_TEST_CHECKF(errors, PROCESS_BROKER_TEST_RESULT_REQUEST, ::llc::succeeded((invalidResult = ::llc::processBrokerRun(broker, handle))), "Result:%i.", invalidResult);
	if_fail_fe(::llc::processBrokerClose(broker, handle));
#endif
	rtrn 0;
}

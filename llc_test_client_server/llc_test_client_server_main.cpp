#include "llc_test_core_suites.h"

sttc ::llc::err_t client_server_test_entry_point(::llc::SRuntimeValues & runtimeValues);
LLC_OS_ENTRY_POINT(::client_server_test_entry_point);

sttc ::llc::err_t client_server_test_entry_point(::llc::SRuntimeValues & runtimeValues) {
	return ::llc::runSuites(runtimeValues, LLC_TEST_SUITE(client_server));
}

#include "llc_cgi.h"
#include "llc_cgi_module.h"
#include "llc_string_helper.h"
#include "llc_json_expression.h"
#include "llc_parse.h"
#include "llc_file.h"

#include "llc_socket_client.h"

usns llc;

sttc	llc::err_t	initClient			(llc::SSocketClient & bestClient)										{
	bestClient.AddressConnect	= {};
	::llc::tcpipAddress(9998, 0, ::llc::TRANSPORT_PROTOCOL_UDP, bestClient.AddressConnect);	// If loading the remote IP from the json fails, we fall back to the local address.
	::llc::string				fileJSONConfig					= {};
	::llc::SJSONReader			jsonConfig						= {};
	{	// Attempt to load config file.
		::llc::vcst_t					fileNameJSONConfig				= "llc_config.json";
		if_fail_fw(::llc::fileToMemory(fileNameJSONConfig, fileJSONConfig));
		if_fail_w(::llc::jsonParse(jsonConfig, fileJSONConfig));
	}
	{ // attempt to load address from config file.
		{ //
			::llc::vcst_t					jsonIP							= {};
			if_fail_w(::llc::jsonExpressionResolve("application.llc_cgi_rest.remote_ip", jsonConfig, 0, jsonIP))
			else {
				info_printf("Remote IP: %.*s.", LLC_VIEW_ARGS(jsonIP));
				if_fail_e(::llc::tcpipAddress(jsonIP, {}, bestClient.AddressConnect));	// turn the string into a SIPv4Endpoint struct.
			}
		}
		{ // load port from config file
			bestClient.AddressConnect.Port	= 9998;
			::llc::vcst_t					jsonPort							= {};
			if_fail_w(::llc::jsonExpressionResolve("application.llc_cgi_rest.remote_port", jsonConfig, 0, jsonPort))
			else {
				u3_t 					port								= 0;
				::llc::parseIntegerDecimal(jsonPort, port);
				bestClient.AddressConnect.Port	= (u1_t)port;
				info_printf("Remote port: %u.", (u2_t )port);
			}
		}
	}
	return 0;
}

sttc	int					cgiBootstrap			(cnst ::llc::SCGIRuntimeValues & runtimeValues, ::llc::asc_t & output)										{
	::llc::string				environmentBlock		= {};
	{	// Prepare CGI environment and request content packet to send to the service.
		if_fail_fe(llc::environmentBlock(environmentBlock, runtimeValues.RuntimeValues.EntryPointArgs.Environment));
		environmentBlock.append(runtimeValues.Content.Body.begin(), runtimeValues.Content.Body.size());
		environmentBlock.push_back(0);
	}
	{	// Connect the client to the service.
		::llc::SSocketClient				bestClient				= {};
		{	// setup and connect
			bestClient.AddressConnect	= {};
			if_fail_fe(::initClient(bestClient));
			if_fail_fe(llc::clientConnect(bestClient));
		}
		::llc::au0_t						responseRemote;
		{	// Send the request data to the connected service.
			if_true_vef(-1, bestClient.Connection.State != ::llc::CONNECTION_STATE_IDLE, "%s", "Failed to connect to server.");
			if_fail_fe(llc::connectionPushData(bestClient.Connection, bestClient.Connection.Queue, {(cnst u0_t *)environmentBlock.begin(), environmentBlock.size()}, true, true));	// Enqueue the packet
			while(bestClient.Connection.State != ::llc::CONNECTION_STATE_DISCONNECTED) {	// Loop until we ge the response or the client disconnects
				if_fail_fe(llc::clientUpdate(bestClient));
				::llc::apobj<::llc::SMessage>	received;
				{	// pick up messages for later processing
					lock_guard				lockRecv					(bestClient.Connection.Queue.MutexReceive);
					received					= bestClient.Connection.Queue.Received;
					bestClient.Connection.Queue.Received.clear();
				}
				if(received.size()) {	// Response has been received. Break loop.
					responseRemote				= received[0]->Payload;
					break;
				}
			}
		}
		//info_printf("Remote CGI answer: %.*s.", LLC_VIEW_ARGS(responseRemote));
		if_fail_fe(llc::clientDisconnect(bestClient));
		output					= {(sc_t*)responseRemote.begin(), responseRemote.size()};
	}
	return 0;
}

sttc	llc::err_t		cgiMain				(llc::SRuntimeValues & runtimeValues)	{
	if_fail_fef(llc::tcpipInitialize(), "%s", "Failed to initialize network subsystem.");
	llc::SCGIRuntimeValues		cgiRuntimeValues(runtimeValues);
	if_fail_fe(llc::cgiRuntimeValuesLoad(cgiRuntimeValues));
	llc::string					html;
	if(::llc::failed(::cgiBootstrap(cgiRuntimeValues, html))) {
		fprintf(stdout, "%s\r\n", "Content-Type: text/html"
			"\r\nCache-Control: no-store"
			"\r\n\r\n"
			"<html><head><title>Internal server error</title></head><body>Failed to process request.</body></html>"
			"\r\n"
			"\r\n"
		);
	}
	else {
		fprintf(stdout, "%s\r\n", "Content-Type: application/json"
			"\r\nCache-Control: no-store"
		);
		html.push_back('\0');
		fprintf(stdout, "%.*s", LLC_VIEW_ARGS(html));
#ifdef LLC_WINDOWS
		OutputDebugStringA(html.begin());
#endif
	}
	if_fail_fef(llc::tcpipShutdown(), "Failed to shut down network subsystem. %s", "Why!?");
	return 0;
}

LLC_OS_ENTRY_POINT(::cgiMain);
// https://articulo.mercadolibre.com.ar/MLA-800947708-lora-sx1276-esp32-bt-wifi-kit-desarrollo-con-display-arduino-_JM

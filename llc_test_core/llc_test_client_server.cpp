#include "llc_server_app.h"
#include "llc_client_app.h"
#include "llc_system_event.h"
#include "llc_sync.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(CLIENT_SERVER_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, TCPIP_INIT			,  0, "The LLC TCP/IP runtime did not initialize.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, GUI_SETUP			,  1, "The established SServer/SClient GUI state did not initialize.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, SERVER_START		,  2, "SServer did not start its owned socket workers.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, CLIENT_CONNECT		,  3, "SClient did not complete its owned handshake.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, MULTIPLE_CLIENTS	,  4, "SServer did not own both connected clients.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, CLIENT_SEND		,  5, "SClient did not forward its owned application queue.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, SERVER_COLLECT		,  6, "SServer did not collect payloads from its owned connection queues.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, EVENT_LOAD			,  7, "The received event payload did not load.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, EVENT_EXTRACT		,  8, "The received child event did not extract and dispatch.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, PAYLOAD_CONTENT	,  9, "A delivered event changed client, command, or payload in transit.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, ACKNOWLEDGEMENT	, 10, "The connection-owned acknowledgement did not clear sent tracking.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, SERVER_SEND		, 11, "SServer did not forward its owned per-client application queues.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, CLIENT_COLLECT		, 12, "SClient did not collect payloads from its owned connection queue.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, TRUNCATED_INPUT	, 13, "The real event pipeline accepted truncated serialized input.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, MALFORMED_INPUT		, 14, "The real event pipeline accepted a parent event without a valid child event.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, RECONNECT			, 15, "SClient did not reconnect through SServer's recycled connection state.");
GDEFINE_ENUM_VALUED(CLIENT_SERVER_TEST_RESULT, CLEANUP			, 16, "Owned client/server sockets, workers, or queues remained live after cleanup.");

struct SClientServerDispatchState {
	::llc::au2_t			Client;
	::llc::apod<::llc::COMMAND>	Command;
	::llc::aobj<::llc::au0_t>	Data;
};

::llc::err_t test_client_server(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	::llc::pobj<::llc::SServer>	server;
	::llc::SClient			clients[2] = {};
	::llc::SGUI			gui = {};
	::llc::sstring<16>		serverIp = {};
	::llc::astu0_t<5000>		waitStorage = {};
	::llc::vcu0_t			waitAttempts = waitStorage;
	::llc::TQueueSystemEvent	clientEvents[2] = {};
	::llc::TQueueSystemEvent	serverEvents[2] = {};
	::llc::TQueueSystemEvent	truncatedEvents = {};
	::llc::TQueueSystemEvent	reconnectEvents = {};
	::llc::pobj<::llc::au0_t>	truncatedPayload;
	::llc::pobj<::llc::au0_t>	malformedPayload;
	::llc::SEventSystem		malformedEvent = {::llc::SYSTEM_EVENT_Command};
	::SClientServerDispatchState	dispatch = {};
	::llc::err_t			result = 0;
	::llc::err_t			waitResult = -1;
	::llc::s2_t			indexWrite = -1;
	::llc::s2_t			indexRead = -1;
	::llc::s2_t			indexOk = -1;
	::llc::s2_t			indexConnected = -1;
	::llc::s2_t			indexDisconnected = -1;
	bool				tcpipReady = false;
	bool				serverStarted = false;
	bool				clientConnected[2] = {};

	server->Port = "39865";
	server->Adapter = "0";
	clients[0].RemotePort = server->Port;
	clients[1].RemotePort = server->Port;

	result = ::llc::tcpipInitialize();
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_TCPIP_INIT, ::llc::failed(result), "Result:%i.", result);
	if(::llc::failed(result))
		goto cleanup;
	tcpipReady = true;

	result = ::llc::setupGUI(server->UI, gui);
	result = ::llc::min(result, ::llc::setupGUI(clients[0].UI, gui));
	result = ::llc::min(result, ::llc::setupGUI(clients[1].UI, gui));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_GUI_SETUP, ::llc::failed(result), "Result:%i, controls:%u.", result, gui.Controls.States.size());
	if(::llc::failed(result))
		goto cleanup;

	result = ::llc::serverStart(*server, gui);
	serverStarted = ::llc::succeeded(result);
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_SERVER_START, ::llc::failed(result), "Result:%i.", result);
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		cnst bool ready = server->SocketServer.Listen && server->SocketServer.Socket != INVALID_SOCKET;
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_SERVER_START, ::llc::failed(waitResult), "Listen:%u, socket:%llu.", (u2_t)server->SocketServer.Listen, (u3_t)(SOCKET)server->SocketServer.Socket);
	if(::llc::failed(waitResult))
		goto cleanup;

	serverIp = server->SocketServer.Address.toString<16>();
	clients[0].RemoteIp = serverIp;
	clients[1].RemoteIp = serverIp;
	result = ::llc::clientConnect(clients[0], gui);
	clientConnected[0] = ::llc::succeeded(result);
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLIENT_CONNECT, ::llc::failed(result), "Client:0, result:%i, address:%.*s:%.*s.", result, LLC_VIEW_ARGS(clients[0].RemoteIp), LLC_VIEW_ARGS(clients[0].RemotePort));
	if(::llc::failed(result))
		goto cleanup;
	result = ::llc::clientConnect(clients[1], gui);
	clientConnected[1] = ::llc::succeeded(result);
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLIENT_CONNECT, ::llc::failed(result), "Client:1, result:%i, address:%.*s:%.*s.", result, LLC_VIEW_ARGS(clients[1].RemoteIp), LLC_VIEW_ARGS(clients[1].RemotePort));
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool ready = false;
		{
			::llc::lock_guard lock(server->SocketServer.Mutex);
			ready = server->SocketServer.Clients.size() == 2
				&& server->SocketServer.Clients[0]->State == ::llc::CONNECTION_STATE_IDLE
				&& server->SocketServer.Clients[1]->State == ::llc::CONNECTION_STATE_IDLE;
		}
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_MULTIPLE_CLIENTS, ::llc::failed(waitResult), "Wait result:%i, clients:%u.", waitResult, server->SocketServer.Clients.size());
	if(::llc::failed(waitResult))
		goto cleanup;

	result = ::llc::eventEnqueueChild(clientEvents[0], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Write, "client-0-a");
	result = ::llc::min(result, ::llc::eventEnqueueChild(clientEvents[0], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Read, "client-0-b"));
	result = ::llc::min(result, ::llc::eventEnqueueChild(clientEvents[0], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Ok, "client-0-c"));
	result = ::llc::min(result, ::llc::eventEnqueueChild(clientEvents[1], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Connected, "client-1-a"));
	result = ::llc::min(result, ::llc::eventEnqueueChild(clientEvents[1], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Disconnected, "client-1-b"));
	result = ::llc::min(result, clientEvents[0].for_each([&clients](cnst ::llc::pobj<::llc::SEventSystem> & event) {
		::llc::pobj<::llc::au0_t> payload;
		if_null_fe(payload.create());
		if_fail_fe(event->Save(*payload));
		return clients[0].QueueToSend.push_back(payload);
	}));
	result = ::llc::min(result, clientEvents[1].for_each([&clients](cnst ::llc::pobj<::llc::SEventSystem> & event) {
		::llc::pobj<::llc::au0_t> payload;
		if_null_fe(payload.create());
		if_fail_fe(event->Save(*payload));
		return clients[1].QueueToSend.push_back(payload);
	}));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLIENT_SEND, ::llc::failed(result) || clients[0].QueueToSend.size() != 3 || clients[1].QueueToSend.size() != 2, "Result:%i, queues:%u/%u.", result, clients[0].QueueToSend.size(), clients[1].QueueToSend.size());
	if(::llc::failed(result))
		goto cleanup;
	result = ::llc::clientUpdate(clients[0], gui);
	result = ::llc::min(result, ::llc::clientUpdate(clients[1], gui));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLIENT_SEND, ::llc::failed(result) || clients[0].QueueToSend.size() || clients[1].QueueToSend.size(), "Result:%i, queues:%u/%u.", result, clients[0].QueueToSend.size(), clients[1].QueueToSend.size());
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_ACKNOWLEDGEMENT
		, 0 > clients[0].SocketClient.CacheSent.find([](cnst ::llc::pobj<::llc::SMessage> & message) { return message && message->Hashes.size(); })
		|| 0 > clients[1].SocketClient.CacheSent.find([](cnst ::llc::pobj<::llc::SMessage> & message) { return message && message->Hashes.size(); })
		, "Tracked sends:%u/%u.", clients[0].SocketClient.CacheSent.size(), clients[1].SocketClient.CacheSent.size());
	if(::llc::failed(result))
		goto cleanup;

	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool ready = false;
		{
			::llc::lock_guard lockServer(server->SocketServer.Mutex);
			if(server->SocketServer.Clients.size() == 2) {
				::llc::lock_guard lockFirst(server->SocketServer.Clients[0]->Queue.MutexReceive);
				::llc::lock_guard lockSecond(server->SocketServer.Clients[1]->Queue.MutexReceive);
				ready = server->SocketServer.Clients[0]->Queue.Received.size() == 3 && server->SocketServer.Clients[1]->Queue.Received.size() == 2;
			}
		}
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_SERVER_COLLECT, ::llc::failed(waitResult), "Wait result:%i.", waitResult);
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::serverUpdate(*server, gui);
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_SERVER_COLLECT, ::llc::failed(result) || server->QueueReceived.size() != 2 || server->QueueReceived[0].size() != 3 || server->QueueReceived[1].size() != 2, "Result:%i, queues:%u.", result, server->QueueReceived.size());
	if(::llc::failed(result) || server->QueueReceived.size() != 2)
		goto cleanup;

	dispatch = {};
	result = server->QueueReceived.enumerate([&dispatch](::llc::u2_t iClient, ::llc::TPacketQueue & messages) -> ::llc::err_t {
		return messages.for_each([&dispatch, iClient](::llc::pobj<::llc::SMessage> & message) -> ::llc::err_t {
			if(!message)
				return -1;
			::llc::SEventSystem event;
			::llc::vcu0_t input = message->Payload;
			if_fail_fe(event.Load(input));
			return ::llc::eventExtractAndHandle<::llc::COMMAND>(event, [&dispatch, iClient](cnst ::llc::SEViewCommand & child) {
				if_fail_fe(dispatch.Client.push_back(iClient));
				if_fail_fe(dispatch.Command.push_back(child.Type));
				return dispatch.Data.push_back(child.Data);
			});
		});
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_EVENT_LOAD, ::llc::failed(result), "Result:%i.", result);
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_EVENT_EXTRACT, dispatch.Client.size() != 5 || dispatch.Command.size() != 5 || dispatch.Data.size() != 5, "Dispatch sizes:%u/%u/%u.", dispatch.Client.size(), dispatch.Command.size(), dispatch.Data.size());
	if(::llc::failed(result) || dispatch.Data.size() != 5)
		goto cleanup;
	indexWrite = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Write; });
	indexRead = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Read; });
	indexOk = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Ok; });
	indexConnected = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Connected; });
	indexDisconnected = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Disconnected; });
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_PAYLOAD_CONTENT
		, indexWrite < 0 || dispatch.Client[indexWrite] != 0 || ::llc::vcst_t((cnst char*)dispatch.Data[indexWrite].begin(), dispatch.Data[indexWrite].size()) != "client-0-a"
		|| indexRead < 0 || dispatch.Client[indexRead] != 0 || ::llc::vcst_t((cnst char*)dispatch.Data[indexRead].begin(), dispatch.Data[indexRead].size()) != "client-0-b"
		|| indexOk < 0 || dispatch.Client[indexOk] != 0 || ::llc::vcst_t((cnst char*)dispatch.Data[indexOk].begin(), dispatch.Data[indexOk].size()) != "client-0-c"
		|| indexConnected < 0 || dispatch.Client[indexConnected] != 1 || ::llc::vcst_t((cnst char*)dispatch.Data[indexConnected].begin(), dispatch.Data[indexConnected].size()) != "client-1-a"
		|| indexDisconnected < 0 || dispatch.Client[indexDisconnected] != 1 || ::llc::vcst_t((cnst char*)dispatch.Data[indexDisconnected].begin(), dispatch.Data[indexDisconnected].size()) != "client-1-b"
		, "Command indices:%i/%i/%i/%i/%i."
		, indexWrite, indexRead, indexOk, indexConnected, indexDisconnected
		);
	waitResult = waitAttempts.find([&clients](cnst ::llc::u0_t &) {
		bool acknowledged = false;
		{
			::llc::lock_guard lockFirst(clients[0].SocketClient.Connection.Queue.MutexSend);
			::llc::lock_guard lockSecond(clients[1].SocketClient.Connection.Queue.MutexSend);
			acknowledged = 0 == clients[0].SocketClient.Connection.Queue.Sent.size() && 0 == clients[1].SocketClient.Connection.Queue.Sent.size();
		}
		if(false == acknowledged)
			::llc::sleep(1);
		return acknowledged;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_ACKNOWLEDGEMENT, ::llc::failed(waitResult), "Client acknowledgement wait:%i.", waitResult);
	if(::llc::failed(waitResult))
		goto cleanup;

	result = ::llc::eventEnqueueChild(serverEvents[0], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Write, "server-0");
	result = ::llc::min(result, ::llc::eventEnqueueChild(serverEvents[1], ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Read, "server-1"));
	result = ::llc::min(result, server->QueueToSend.resize(2));
	result = ::llc::min(result, serverEvents[0].for_each([&server](cnst ::llc::pobj<::llc::SEventSystem> & event) {
		::llc::pobj<::llc::au0_t> payload;
		if_null_fe(payload.create());
		if_fail_fe(event->Save(*payload));
		return server->QueueToSend[0]->push_back(payload);
	}));
	result = ::llc::min(result, serverEvents[1].for_each([&server](cnst ::llc::pobj<::llc::SEventSystem> & event) {
		::llc::pobj<::llc::au0_t> payload;
		if_null_fe(payload.create());
		if_fail_fe(event->Save(*payload));
		return server->QueueToSend[1]->push_back(payload);
	}));
	result = ::llc::min(result, ::llc::serverUpdate(*server, gui));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_SERVER_SEND, ::llc::failed(result) || server->QueueToSend[0] || server->QueueToSend[1], "Result:%i.", result);
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&clients](cnst ::llc::u0_t &) {
		bool ready = false;
		{
			::llc::lock_guard lockFirst(clients[0].SocketClient.Connection.Queue.MutexReceive);
			::llc::lock_guard lockSecond(clients[1].SocketClient.Connection.Queue.MutexReceive);
			ready = clients[0].SocketClient.Connection.Queue.Received.size() == 1 && clients[1].SocketClient.Connection.Queue.Received.size() == 1;
		}
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLIENT_COLLECT, ::llc::failed(waitResult), "Wait result:%i.", waitResult);
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::clientUpdate(clients[0], gui);
	result = ::llc::min(result, ::llc::clientUpdate(clients[1], gui));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLIENT_COLLECT, ::llc::failed(result) || clients[0].QueueReceived.size() != 1 || clients[1].QueueReceived.size() != 1, "Result:%i, queues:%u/%u.", result, clients[0].QueueReceived.size(), clients[1].QueueReceived.size());
	if(::llc::failed(result) || clients[0].QueueReceived.size() != 1 || clients[1].QueueReceived.size() != 1)
		goto cleanup;
	dispatch = {};
	result = clients[0].QueueReceived.for_each([&dispatch](::llc::pobj<::llc::SMessage> & message) -> ::llc::err_t {
		if(!message)
			return -1;
		::llc::SEventSystem event;
		::llc::vcu0_t input = message->Payload;
		if_fail_fe(event.Load(input));
		return ::llc::eventExtractAndHandle<::llc::COMMAND>(event, [&dispatch](cnst ::llc::SEViewCommand & child) {
			if_fail_fe(dispatch.Client.push_back(0));
			if_fail_fe(dispatch.Command.push_back(child.Type));
			return dispatch.Data.push_back(child.Data);
		});
	});
	result = ::llc::min(result, clients[1].QueueReceived.for_each([&dispatch](::llc::pobj<::llc::SMessage> & message) -> ::llc::err_t {
		if(!message)
			return -1;
		::llc::SEventSystem event;
		::llc::vcu0_t input = message->Payload;
		if_fail_fe(event.Load(input));
		return ::llc::eventExtractAndHandle<::llc::COMMAND>(event, [&dispatch](cnst ::llc::SEViewCommand & child) {
			if_fail_fe(dispatch.Client.push_back(1));
			if_fail_fe(dispatch.Command.push_back(child.Type));
			return dispatch.Data.push_back(child.Data);
		});
	}));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_EVENT_LOAD, ::llc::failed(result), "Server-to-client result:%i.", result);
	indexWrite = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Write; });
	indexRead = dispatch.Command.find([](cnst ::llc::COMMAND & command) { return command == ::llc::COMMAND_Read; });
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_PAYLOAD_CONTENT
		, dispatch.Data.size() != 2
		|| indexWrite < 0 || dispatch.Client[indexWrite] != 0 || ::llc::vcst_t((cnst char*)dispatch.Data[indexWrite].begin(), dispatch.Data[indexWrite].size()) != "server-0"
		|| indexRead < 0 || dispatch.Client[indexRead] != 1 || ::llc::vcst_t((cnst char*)dispatch.Data[indexRead].begin(), dispatch.Data[indexRead].size()) != "server-1"
		, "Dispatch count:%u, command indices:%i/%i.", dispatch.Data.size(), indexWrite, indexRead);
	if(::llc::failed(result) || dispatch.Data.size() != 2)
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool acknowledged = false;
		{
			::llc::lock_guard lockServer(server->SocketServer.Mutex);
			if(server->SocketServer.Clients.size() == 2) {
				::llc::lock_guard lockFirst(server->SocketServer.Clients[0]->Queue.MutexSend);
				::llc::lock_guard lockSecond(server->SocketServer.Clients[1]->Queue.MutexSend);
				acknowledged = 0 == server->SocketServer.Clients[0]->Queue.Sent.size() && 0 == server->SocketServer.Clients[1]->Queue.Sent.size();
			}
		}
		if(false == acknowledged)
			::llc::sleep(1);
		return acknowledged;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_ACKNOWLEDGEMENT, ::llc::failed(waitResult), "Server acknowledgement wait:%i.", waitResult);
	if(::llc::failed(waitResult))
		goto cleanup;

	result = ::llc::eventEnqueueChild(truncatedEvents, ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Write, "truncated");
	if(0 == truncatedPayload.create()) {
		result = -1;
		goto cleanup;
	}
	result = ::llc::min(result, truncatedEvents[0]->Save(*truncatedPayload));
	if(truncatedPayload->size())
		truncatedPayload->resize(truncatedPayload->size() - 1);
	result = ::llc::min(result, clients[0].QueueToSend.push_back(truncatedPayload));
	result = ::llc::min(result, ::llc::clientUpdate(clients[0], gui));
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool ready = false;
		{
			::llc::lock_guard lockServer(server->SocketServer.Mutex);
			if(server->SocketServer.Clients.size()) {
				::llc::lock_guard lockReceive(server->SocketServer.Clients[0]->Queue.MutexReceive);
				ready = server->SocketServer.Clients[0]->Queue.Received.size() == 1;
			}
		}
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::serverUpdate(*server, gui);
	if(::llc::failed(result))
		goto cleanup;
	dispatch = {};
	result = server->QueueReceived.for_each([](::llc::TPacketQueue & messages) -> ::llc::err_t {
		return messages.for_each([](::llc::pobj<::llc::SMessage> & message) -> ::llc::err_t {
			if(!message)
				return -1;
			::llc::SEventSystem event;
			::llc::vcu0_t input = message->Payload;
			return event.Load(input);
		});
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_TRUNCATED_INPUT, ::llc::succeeded(result), "Result:%i, bytes:%u.", result, truncatedPayload->size());

	if(0 == malformedPayload.create()) {
		result = -1;
		goto cleanup;
	}
	result = malformedEvent.Save(*malformedPayload);
	result = ::llc::min(result, clients[0].QueueToSend.push_back(malformedPayload));
	result = ::llc::min(result, ::llc::clientUpdate(clients[0], gui));
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool ready = false;
		{
			::llc::lock_guard lockServer(server->SocketServer.Mutex);
			if(server->SocketServer.Clients.size()) {
				::llc::lock_guard lockReceive(server->SocketServer.Clients[0]->Queue.MutexReceive);
				ready = server->SocketServer.Clients[0]->Queue.Received.size() == 1;
			}
		}
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::serverUpdate(*server, gui);
	if(::llc::failed(result))
		goto cleanup;
	dispatch = {};
	result = server->QueueReceived.for_each([](::llc::TPacketQueue & messages) -> ::llc::err_t {
		return messages.for_each([](::llc::pobj<::llc::SMessage> & message) -> ::llc::err_t {
			if(!message)
				return -1;
			::llc::SEventSystem event;
			::llc::vcu0_t input = message->Payload;
			if_fail_fe(event.Load(input));
			return ::llc::eventExtractAndHandle<::llc::COMMAND>(event, [](cnst ::llc::SEViewCommand &) { return 0; });
		});
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_MALFORMED_INPUT, ::llc::succeeded(result), "Result:%i, parent bytes:%u.", result, malformedPayload->size());

	result = ::llc::clientDisconnect(clients[0].SocketClient);
	clientConnected[0] = false;
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_RECONNECT, ::llc::failed(result), "Disconnect result:%i.", result);
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool disconnected = false;
		{
			::llc::lock_guard lock(server->SocketServer.Mutex);
			disconnected = server->SocketServer.Clients.size() == 2 && server->SocketServer.Clients[0]->State == ::llc::CONNECTION_STATE_DISCONNECTED;
		}
		if(false == disconnected)
			::llc::sleep(1);
		return disconnected;
	});
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::clientConnect(clients[0], gui);
	clientConnected[0] = ::llc::succeeded(result);
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool reconnected = false;
		{
			::llc::lock_guard lock(server->SocketServer.Mutex);
			reconnected = server->SocketServer.Clients.size() == 2 && server->SocketServer.Clients[0]->State == ::llc::CONNECTION_STATE_IDLE;
		}
		if(false == reconnected)
			::llc::sleep(1);
		return reconnected;
	});
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_RECONNECT, ::llc::failed(waitResult), "Connect result:%i, wait:%i, server clients:%u.", result, waitResult, server->SocketServer.Clients.size());
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::eventEnqueueChild(reconnectEvents, ::llc::SYSTEM_EVENT_Command, ::llc::COMMAND_Ok, "reconnected");
	result = ::llc::min(result, reconnectEvents.for_each([&clients](cnst ::llc::pobj<::llc::SEventSystem> & event) {
		::llc::pobj<::llc::au0_t> payload;
		if_null_fe(payload.create());
		if_fail_fe(event->Save(*payload));
		return clients[0].QueueToSend.push_back(payload);
	}));
	result = ::llc::min(result, ::llc::clientUpdate(clients[0], gui));
	if(::llc::failed(result))
		goto cleanup;
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool ready = false;
		{
			::llc::lock_guard lockServer(server->SocketServer.Mutex);
			if(server->SocketServer.Clients.size()) {
				::llc::lock_guard lockReceive(server->SocketServer.Clients[0]->Queue.MutexReceive);
				ready = server->SocketServer.Clients[0]->Queue.Received.size() == 1;
			}
		}
		if(false == ready)
			::llc::sleep(1);
		return ready;
	});
	if(::llc::failed(waitResult))
		goto cleanup;
	result = ::llc::serverUpdate(*server, gui);
	dispatch = {};
	result = ::llc::min(result, server->QueueReceived.enumerate([&dispatch](::llc::u2_t iClient, ::llc::TPacketQueue & messages) -> ::llc::err_t {
		return messages.for_each([&dispatch, iClient](::llc::pobj<::llc::SMessage> & message) -> ::llc::err_t {
			if(!message)
				return -1;
			::llc::SEventSystem event;
			::llc::vcu0_t input = message->Payload;
			if_fail_fe(event.Load(input));
			return ::llc::eventExtractAndHandle<::llc::COMMAND>(event, [&dispatch, iClient](cnst ::llc::SEViewCommand & child) {
				if_fail_fe(dispatch.Client.push_back(iClient));
				if_fail_fe(dispatch.Command.push_back(child.Type));
				return dispatch.Data.push_back(child.Data);
			});
		});
	}));
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_RECONNECT
		, ::llc::failed(result) || dispatch.Data.size() != 1 || dispatch.Client[0] != 0 || dispatch.Command[0] != ::llc::COMMAND_Ok || ::llc::vcst_t((cnst char*)dispatch.Data[0].begin(), dispatch.Data[0].size()) != "reconnected"
		, "Result:%i, dispatch:%u.", result, dispatch.Data.size());

cleanup:
	clients[0].QueueReceived.clear();
	clients[1].QueueReceived.clear();
	server->QueueReceived.clear();
	if(clientConnected[0] || clients[0].SocketClient.Connection.State != ::llc::CONNECTION_STATE_DISCONNECTED)
		::llc::clientDisconnect(clients[0].SocketClient);
	if(clientConnected[1] || clients[1].SocketClient.Connection.State != ::llc::CONNECTION_STATE_DISCONNECTED)
		::llc::clientDisconnect(clients[1].SocketClient);
	clientConnected[0] = clientConnected[1] = false;
	if(serverStarted || server->SocketServer.Listen)
		::llc::serverStop(server->SocketServer);
	waitResult = waitAttempts.find([&server](cnst ::llc::u0_t &) {
		bool stopped = false;
		{
			::llc::lock_guard lock(server->SocketServer.Mutex);
			stopped = false == server->SocketServer.Listen && 0 == server->SocketServer.Clients.size() && 0 == server->SocketServer.Sockets.size();
		}
		if(false == stopped)
			::llc::sleep(1);
		return stopped;
	});
	if(tcpipReady)
		result = ::llc::tcpipShutdown();
	LLC_TEST_CHECKF(errors, CLIENT_SERVER_TEST_RESULT_CLEANUP
		, ::llc::failed(waitResult) || (tcpipReady && ::llc::failed(result))
		|| clients[0].SocketClient.Connection.State != ::llc::CONNECTION_STATE_DISCONNECTED
		|| clients[1].SocketClient.Connection.State != ::llc::CONNECTION_STATE_DISCONNECTED
		, "Wait:%i, shutdown:%i, states:%u/%u.", waitResult, result, clients[0].SocketClient.Connection.State, clients[1].SocketClient.Connection.State);
	return 0;
}

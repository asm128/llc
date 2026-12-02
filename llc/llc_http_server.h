#include "llc_connection_ip.h"

#ifndef LLC_HTTP_SERVER_H_23627
#define LLC_HTTP_SERVER_H_23627

nmsp llc
{
	struct SHTTPServer {
		auto_socket_close			Socket;
		apobj<SConnection>	Connections;
		apobj<SSocketConnection>	Clients;
		mutex						Mutex;
		SIPv4End				Address						= {};
		b8_t								Listen						= false;
		s2_t								Timeout						= 3000000;	// Kill clients timeout
	};

	err_t						serverStart					(SHTTPServer& serverInstance, u1_t port);
	err_t						serverStop					(SHTTPServer& serverInstance);

} // nmsp

#endif // LLC_UDP_SERVER_H_23627

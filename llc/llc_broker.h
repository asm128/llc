#include "llc_array_ptr.h"

#ifndef LLC_PACKETBROKER_H
#define LLC_PACKETBROKER_H

nmsp llc
{
	stct SPacketQueue { apobj<asc_t> Items;};
	stct SPacketBroker {
		::llc::apobj<SPacketQueue>	Readers;
		::llc::apobj<SPacketQueue>	Senders;
	};
} // nmsp

#endif // LLC_PACKETBROKER_H

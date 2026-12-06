#include "llc_event_system.h"

#include "llc_enum.h"

#include "llc_bit.h"

#ifndef LLC_GUI_CORE_H_261120
#define LLC_GUI_CORE_H_261120

#define llc_gui_printf verbose_printf

nmsp llc
{
#pragma pack(push, 1)
	tydf	s1_t			cid_t;
	stxp	cid_t			CID_INVALID		= cid_t(-1);

	tydf	cnst cid_t		ccid_t;
	tydf	apod<cid_t>		acid;
	tydf	view<cid_t>		vcid;
	tydf	view<ccid_t>	vccid;
#pragma pack(pop)
} // nmsp

#endif // LLC_GUI_CORE_H_261120

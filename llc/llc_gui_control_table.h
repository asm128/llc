#include "llc_gui_control.h"

#ifndef LLC_GUI_CONTROL_TABLE_H
#define LLC_GUI_CONTROL_TABLE_H

nmsp llc
{
	err_t			controlInvalid			(cnst SControlTable & gui, cid_t iControl);
	err_t			controlTableSave		(cnst SControlTable & controls, au0_t & output);
	err_t			controlTableLoad		(SControlTable & controls, vcu0_t & input);
} // nmsp

#endif  // LLC_CONTROL_TABLE_H

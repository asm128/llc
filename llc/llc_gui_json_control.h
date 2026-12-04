#include "llc_gui_control_state.h"

#ifndef LLC_GUI_JSON_CONTROL_H
#define LLC_GUI_JSON_CONTROL_H

nmsp llc
{
	err_t json(cnst SControlState & input, asc_t & output);
	err_t json(SControlState & output, vcst_c & input);
} // nmsp

#endif // LLC_GUI_JSON_CONTROL_H

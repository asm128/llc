#include "llc_gui_control_table.h"

#include "llc_json.h"
#ifndef LLC_GUI_CONTROL_SCRIPT_H
#define LLC_GUI_CONTROL_SCRIPT_H

nmsp llc
{

	err_t			controlTableSave		(cnst SControlTable & controls, asc_t & output);
	err_t			controlTableLoad		(SControlTable & controls, cnst SJSONReader & input);
} // nmsp 

#endif // LLC_GUI_CONTROL_SCRIPT_H

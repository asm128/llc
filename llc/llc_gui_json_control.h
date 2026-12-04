#include "llc_gui_control.h"
#include "llc_json.h"

#ifndef LLC_GUI_JSON_CONTROL_H
#define LLC_GUI_JSON_CONTROL_H

nmsp llc
{
	err_t json(cnst SControlState & input, asc_t & output);
	err_t json(SControlState & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlPlacement & input, asc_t & output);
	err_t json(SControlPlacement & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlDraw & input, asc_t & output);
	err_t json(SControlDraw & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlRectangle & input, asc_t & output);
	err_t json(SControlRectangle & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlArea & input, asc_t & output);
	err_t json(SControlArea & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlRectangleGPU & input, asc_t & output);
	err_t json(SControlRectangleGPU & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlAreaGPU & input, asc_t & output);
	err_t json(SControlAreaGPU & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlAttachId & input, asc_t & output);
	err_t json(SControlAttachId & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlConstraints & input, asc_t & output);
	err_t json(SControlConstraints & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlText & input, asc_t & output);
	err_t json(SControlText & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlTheme & input, asc_t & output);
	err_t json(SControlTheme & output, cnst SJSONReader & input, u2_t iNode = 0);
	err_t json(cnst SControlImage & input, asc_t & output);
	err_t json(SControlImage & output, cnst SJSONReader & input, u2_t iNode = 0);
} // nmsp

#endif // LLC_GUI_JSON_CONTROL_H

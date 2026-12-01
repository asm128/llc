#include "llc_gui_json.h"
#include "llc_gui_control_json.h"

llc::err_t llc::guiLoad(SGUI & gui, cnst SJSONReader & input, u2_t iNode) {
	if_fail_fe(guiSetupDefaults(gui));
	rtrn controlTableJSONLoad(gui.Controls, gui.Colors->DefaultColors, input, iNode);
}

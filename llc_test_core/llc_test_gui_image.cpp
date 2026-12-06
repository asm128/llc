#include "llc_gui_image_flag.h"

::llc::err_t testGUIImageStateEvents() {
	::llc::SImageState state = {};
	::llc::apobj<::llc::SEventSystem> events = {};
	if_true_fe(state.IsHovered() || state.IsPressed() || state.IsAction());
	state.SetHovered(5, events, true);
	if_true_fe(!state.IsHovered() || events.size() != 1 || events[0]->Type != ::llc::SYSTEM_EVENT_GUI);
	state.SetPressed(5, events, true);
	if_true_fe(!state.IsPressed() || events.size() != 2);
	state.SetPressed(5, events, false);
	if_true_fe(state.IsPressed() || !state.IsAction() || events.size() != 3);
	rtrn 0;
}

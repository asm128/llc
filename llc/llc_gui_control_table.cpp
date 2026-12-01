#include "llc_gui_control_table.h"

llc::err_t		llc::controlInvalid		(cnst SControlTable & controls, cid_t iControl) {
	if(controls.States.size() <= u2_t(iControl)	) 
		return -1;
	if(controls.IsUnused(iControl)) 
		return -1;
	return 0;
}
llc::err_t		llc::controlTableSave	(cnst SControlTable & controls, au0_t & output) {
	u2_c				controlCount			= controls.States.size();
	if_fail_fe(save(output, controls.States, controls.Constraints, controls.Placement, controls.Area, controls.Draw));
	for(u2_t iControl = 0; iControl < controlCount; ++iControl) {
		cnst SControlText	& text					= controls.Text[iControl];
		if_fail_fef(saveView(output, text.Text), "iControl: %u", iControl);
		if_fail_fef(save(output, text.Align, controls.TextState[iControl], text.FontSelected), "iControl: %u", iControl);
	}
	for(u2_t iControl = 0; iControl < controlCount; ++iControl) {
		n2u2_c				imageMetrics			= controls.Images[iControl].Image.metrics();
		if_fail_fef(savePOD(output, imageMetrics), "iControl: %u", iControl);
	}
	for(u2_t iControl = 0; iControl < controlCount; ++iControl)
		if_fail_fef(saveView(output, controls.Children[iControl]), "iControl: %u", iControl);
	cnst packedu32			eventCount				= controls.EventQueue.size();
	if_fail_fe(savePacked(output, eventCount));
	for(u2_t iEvent = 0; iEvent < controls.EventQueue.size(); ++iEvent) {
		cnst SEventSystem		* event					= controls.EventQueue[iEvent];
		if_fail_fef(event ? event->Save(output) : SEventSystem{}.Save(output), "iEvent: %u", iEvent);
	}
	return 0;
}
llc::err_t		llc::controlTableLoad	(SControlTable & controls, vcu0_t & input) {
	if_fail_fe(load(input, controls.States));
	u2_c				controlCount			= controls.States.size();
	if_fail_fe(resize(controlCount, controls.Text, controls.TextState, controls.Images, controls.Children));
	if_fail_fe(load(input, controls.Constraints, controls.Placement, controls.Area, controls.Draw));
	for(u2_t iControl = 0; iControl < controlCount; ++iControl) {
		SControlText		& text					= controls.Text[iControl];
		if_fail_fef(loadView(input, text.Text), "iControl: %u", iControl);
		if_fail_fef(load(input, text.Align, controls.TextState[iControl], text.FontSelected), "iControl: %u", iControl);
	}
	for(u2_t iControl = 0; iControl < controlCount; ++iControl) {
		n2u2_t				imageMetrics			= {};
		if_fail_fef(load(input, imageMetrics), "iControl: %u", iControl);
	}
	for(u2_t iControl = 0; iControl < controlCount; ++iControl)
		if_fail_fef(loadView(input, controls.Children[iControl]), "iControl: %u", iControl);
	u2_t				eventCount				= {};
	if_fail_fe(loadPacked(input, eventCount));
	if_fail_fe(controls.EventQueue.resize(eventCount));
	for(u2_t iEvent = 0; iEvent < eventCount; ++iEvent)
		if_fail_fef(controls.EventQueue[iEvent]->Load(input), "iEvent: %u", iEvent);
	return 0;
}

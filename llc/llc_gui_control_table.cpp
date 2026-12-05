#include "llc_gui_control_table.h"

llc::err_t		llc::controlInvalid		(cnst SControlTable & controls, cid_t iControl) {
	if(controls.States.size() <= u2_t(iControl)	) 
		return -1;
	if(controls.IsUnused(iControl)) 
		return -1;
	return 0;
}

llc::err_t		llc::controlTextSet		(SControlTable & controls, cid_t iControl, vcst_t text) {
	vcst_t			& oldText		= controls.Text[iControl].Text;
	if(text != oldText) {
		oldText = text;
		controls.SetUpdated(iControl, false);
	}
	return 0;
}

llc::err_t		llc::controlFontSet		(SControlTable & controls, cid_t iControl, int16_t iFont) {
	int16_t			& oldFont		= controls.Text[iControl].FontSelected;
	if(iFont != oldFont) {
		oldFont = iFont;
		controls.SetUpdated(iControl, false);
	}
	return 0;
}

llc::err_t		llc::controlDeselect		(SControlTable & controls) {
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl)
		controls.SetSelected((cid_t)iControl, false);
	return 0;
}

llc::err_t		llc::controlSelect		(SControlTable & controls, cid_t controlToSelect) {
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl)
		controls.SetSelected((cid_t)iControl, controlToSelect == (cid_t)iControl);
	return 0;
}

llc::err_t		llc::controlHidden		(cnst SControlTable & controls, cid_t iControl) {
	cnst bool imHidden = controlInvalid(controls, iControl) || controls.States[iControl].IsHidden();
	return imHidden ? imHidden : (0 == controlInvalid(controls, controls.States[iControl].Parent) && controlHidden(controls, controls.States[iControl].Parent));
}

llc::err_t		llc::controlDisabled	(cnst SControlTable & controls, cid_t iControl) {
	cnst bool imDisabled = controlInvalid(controls, iControl) || controls.States[iControl].IsDisabled();
	return imDisabled ? imDisabled : (false == controlInvalid(controls, controls.States[iControl].Parent) && controlDisabled(controls, controls.States[iControl].Parent));
}

llc::err_t		llc::controlMetricsInvalidate	(SControlTable & controls, cid_t iControl) {
	controls.SetUpdated(iControl, false);
	cnst vcid & controlChildren = controls.Children[iControl];
	for(u2_t iChild = 0, countChild = controlChildren.size(); iChild < countChild; ++iChild)
		if_fail_fef(controlMetricsInvalidate(controls, controlChildren[iChild]), "%s", "Invalid child?");
	return 0;
}

llc::err_t		llc::controlDelete		(SControlTable & controls, cid_t iControl, bool recursive) {
	if_fail_fef(controlInvalid(controls, iControl), "Invalid control id: %u.", iControl);
	info_printf("Deleting control id: %i.", iControl);
	{
		acid children = controls.Children[iControl];
		for(u2_t iChild = 0, countChild = children.size(); iChild < countChild; ++iChild) {
			if(recursive) {
				if_true_ef(failed(controlDelete(controls, children[iChild], true)), "Failed to delete control! Invalid control id? %i.", children[iChild]);
			}
			else {
				if_true_ef(failed(controlSetParent(controls, children[iChild], CID_INVALID)), "Failed to detach child control: %i.", children[iChild]);
			}
		}
	}
	cnst cid_t indexParent = controls.States[iControl].Parent;
#if defined(LLC_DEBUG_ENABLED)
	u2_t childrenRemoved = 0;
#endif
	if((u2_t)indexParent < controls.States.size() && false == controls.IsUnused(indexParent)) {
		acid & children = controls.Children[indexParent];
		for(u2_t iChild = 0; iChild < children.size(); ++iChild)
			if(children[iChild] == iControl) {
				if_fail_fef(children.remove_unordered(iChild), "Failed to remove child at index: %u.", iChild);
#if defined(LLC_DEBUG_ENABLED)
				--iChild;
				++childrenRemoved;
#else
				break;
#endif
			}
	}
#if defined(LLC_DEBUG_ENABLED)
	if_true_ef(childrenRemoved > 1, "Parent should not reference a child control more than once. References found: %i.", childrenRemoved);
#endif
	controls.SetUnused(iControl, true);
	return 0;
}

llc::err_t		llc::controlSetParent	(SControlTable & controls, cid_t iControl, cid_t iParent) {
	if_fail_fef(controlInvalid(controls, iControl), "Invalid control id: %u.", iControl);
	cnst cid_t oldParent = controls.States[iControl].Parent;
	SControlState & control = controls.States[iControl];
	if(control.Parent == iParent)
		return 0;

	if_true_fef(CID_INVALID != iParent && controlInvalid(controls, iParent), "Invalid parent control id: %u.", iParent);
	if_true_fef(iControl == iParent, "A control cannot be its own parent: %u.", iControl);
	for(cid_t ancestor = iParent, iDepth = 0; false == controlInvalid(controls, ancestor) && iDepth < (cid_t)controls.States.size(); ++iDepth) {
		if_true_fef(ancestor == iControl, "Parent cycle for control: %u.", iControl);
		ancestor = controls.States[ancestor].Parent;
	}

	if((u2_t)oldParent < controls.States.size() && false == controls.IsUnused(oldParent)) {
		acid & children = controls.Children[oldParent];
		for(int32_t iChild = 0; iChild < (int32_t)children.size(); ++iChild)
			if(children[iChild] == iControl) {
				controls.SetUpdated(oldParent, false);
				if_fail_fef(children.remove(iChild), "Failed to remove child at index: %u.", iChild);
				break;
			}
	}
	control.Parent = iParent;
	controls.SetUpdated(iControl, false);
	if(CID_INVALID == iParent)
		return 0;

	acid & children = controls.Children[iParent];
	for(int32_t iChild = 0, countChild = children.size(); iChild < countChild; ++iChild)
		if(children[iChild] == iControl)
			return 0;

	controls.SetUpdated(iParent, false);
	if_fail_fe(children.push_back(iControl));
	return 0;
}

llc::err_t		llc::controlToFront		(SControlTable & controls, cid_t iControl) {
	if_true_fe(controlInvalid(controls, iControl));
	cnst cid_t iParent = controls.States[iControl].Parent;
	if_fail_fe(controlSetParent(controls, iControl, CID_INVALID));
	if_fail_fe(controlSetParent(controls, iControl, iParent));
	return 0;
}

llc::err_t		llc::controlActions		(cnst SControlTable & controls, acid & controlIndices) {
	for(u2_t iControl = 0, countControls = controls.States.size(); iControl < countControls; ++iControl) {
		cnst SControlState & controlState = controls.States[iControl];
		if(controlState.IsUnused() || controlDisabled(controls, (cid_t)iControl) || controlHidden(controls, (cid_t)iControl))
			continue;
		if_fail_fe(controlIndices.push_back((cid_t)iControl));
	}
	return controlIndices.size();
}

llc::err_t		llc::controlHandle		(cnst SControlTable & controls, cnst function<err_t(cid_t iControl)> & funcOnExecute) {
	acid controlsToProcess = {};
	if_fail_fe(controlActions(controls, controlsToProcess));
	return controlHandle(controls, controlsToProcess, funcOnExecute);
}

llc::err_t		llc::controlHandle		(cnst SControlTable & controls, vcid controlsToProcess, cnst function<err_t(cid_t iControl)> & funcOnExecute) {
	for(u2_t iControl = 0, countControls = controlsToProcess.size(); iControl < countControls; ++iControl) {
		cnst cid_t idControl = controlsToProcess[iControl];
		cnst SControlState & controlState = controls.States[idControl];
		if(controlState.IsAction()) {
			info_printf("Executed control %i (0x%x).", idControl, idControl);
			return funcOnExecute(idControl);
		}
	}
	return 0;
}

llc::err_t		llc::controlInstanceReset	(SControlTable & controls, cid_t iControl, vs1_t defaultColors) {
	controls.States		[iControl] = {};
	controls.TextState	[iControl].clear();
	controls.Placement	[iControl] = {};
	controls.Area		[iControl] = {};
	controls.Constraints[iControl] = {};
	controls.Draw		[iControl] = {};
	controls.Text		[iControl] = {};
	controls.Children	[iControl] = vcid{};
	controls.Images		[iControl] = {};

	SControlDraw & controlDraw = controls.Draw[iControl];
	for(u2_t iColor = 0, countColors = min(controlDraw.Palettes.size(), defaultColors.size()); iColor < countColors; ++iColor)
		controlDraw.Palettes[iColor] = defaultColors[iColor];
	return 0;
}

llc::cid_t		llc::controlCreate		(SControlTable & controls, vs1_t defaultColors) {
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl) {
		if(controls.IsUnused((cid_t)iControl)) {
			if_fail_fef(controlInstanceReset(controls, (cid_t)iControl, defaultColors), "iControl: %i", iControl);
			return (cid_t)iControl;
		}
	}

	cid_t iControl = -1;
	if_fail_fe(iControl = (cid_t)resize(controls.States.size() + 1
		, controls.States
		, controls.TextState
		, controls.Placement
		, controls.Area
		, controls.Constraints
		, controls.Draw
		, controls.Text
		, controls.Images
		, controls.Children
		) - 1);
	if_fail_fe(controlInstanceReset(controls, iControl, defaultColors));
	return iControl;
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

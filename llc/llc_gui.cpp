#include "llc_gui.h"
#include "llc_gui_control_theme.h"
#include "llc_gui_text.h"
#include "llc_rect_align.h"


::llc::cid_t			llc::controlCreateChild	(::llc::SGUI & gui, cid_t iParent)						{
	::llc::cid_t				idControl				= ::llc::controlCreate(gui);
	::llc::controlSetParent(gui, idControl, iParent);
	return idControl;
}

::llc::cid_t			llc::controlCreate		(::llc::SGUI & gui)							{
	if_fail_fe(::llc::controlColorsDefault(gui.Colors));

	if(0 == gui.Fonts.size()) {
		if_fail_fe(::llc::controlFontsDefault(gui.Fonts));
		if_fail_fe(::llc::guiUpdateMetrics(gui, gui.LastSize, true));
	}

	if(gui.Fonts.size() <= gui.SelectedFont)
		gui.SelectedFont = ::llc::u1_t(gui.Fonts.size() - 1);

	return ::llc::controlCreate(gui.Controls, gui.Colors->DefaultColors);
}

::llc::err_t			llc::controlDelete		(::llc::SGUI & gui, cid_t iControl, bool recursive)			{
	return ::llc::controlDelete(gui.Controls, iControl, recursive);
}

::llc::err_t			llc::controlSetParent	(::llc::SGUI & gui, cid_t iControl, cid_t iParent)	{
	return ::llc::controlSetParent(gui.Controls, iControl, iParent);
}

::llc::err_t			llc::controlToFront	(::llc::SGUI & gui, cid_t iControl) {
	return ::llc::controlToFront(gui.Controls, iControl);
}

sttc	::llc::err_t	buildControlGeometry	(const ::llc::SControlPlacement & control, const ::llc::SControlArea & controlMetrics, const ::llc::SGUIZoom & zoom, ::llc::view<::llc::rect2s1_t> finalRects, ::llc::view<::llc::tri2s1_t> triangles)					{
	::llc::rects1_t				scaledBorders			= {};
	const ::llc::n2f3_t			scaleFinal				= zoom.DPI * zoom.ZoomLevel;
	scaledBorders.Left		= (int16_t)(control.Border.Left		* scaleFinal.x);
	scaledBorders.Top		= (int16_t)(control.Border.Top		* scaleFinal.y);
	scaledBorders.Right		= (int16_t)(control.Border.Right	* scaleFinal.x);
	scaledBorders.Bottom	= (int16_t)(control.Border.Bottom	* scaleFinal.y);
	(void)scaledBorders;

	const ::llc::rect2s1_t		& rectTotal				= controlMetrics.Total.Global;
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND		]	= rectTotal;
	finalRects[::llc::GUI_CONTROL_AREA_OLD_CLIENT			]	= controlMetrics.Client.Global;
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BORDER_LEFT		]	= {rectTotal.Offset , ::llc::n2s1_t{(int16_t)control.Border.Left, rectTotal.Size.y}};
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BORDER_TOP		]	= {rectTotal.Offset , ::llc::n2s1_t{rectTotal.Size.x, (int16_t)control.Border.Top}};
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BORDER_RIGHT		]	= {rectTotal.Offset + ::llc::n2s1_t{int16_t(rectTotal.Size.x - control.Border.Right), 0} , ::llc::n2s1_t{(int16_t)control.Border.Right, controlMetrics.Total.Global.Size.y}};
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BORDER_BOTTOM	]	= {rectTotal.Offset + ::llc::n2s1_t{0, int16_t(rectTotal.Size.y - control.Border.Bottom)}, ::llc::n2s1_t{rectTotal.Size.x, (int16_t)control.Border.Bottom}};
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND		].Offset.x	+= control.Border.Left	;
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND		].Offset.y	+= control.Border.Top	;
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND		].Size	.x	-= control.Border.Left	+ control.Border.Right	;
	finalRects[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND		].Size	.y	-= control.Border.Top	+ control.Border.Bottom	;
	// --- Draw control corners
	::llc::n2s1_t				startOffset				= controlMetrics.Total.Global.Offset;
	triangles[0]			= {startOffset, startOffset + ::llc::n2u1_t{control.Border.Left, control.Border.Top}.s1(), startOffset + ::llc::n2u1_t{control.Border.Left, 0U}.s1()	};
	triangles[1]			= {startOffset, startOffset + ::llc::n2u1_t{0U, control.Border.Top}.s1(), startOffset + ::llc::n2u1_t{control.Border.Left, control.Border.Top}.s1()	};

	int16_t						startOffsetX			= startOffset.x + controlMetrics.Total.Global.Size.x - control.Border.Right;
	startOffset				= {startOffsetX, controlMetrics.Total.Global.Offset.y};
	triangles[2]			= {startOffset, startOffset + ::llc::n2u1_t{0U, control.Border.Top}.s1(), startOffset + ::llc::n2u1_t{control.Border.Right, 0U}.s1()	};
	triangles[3]			= {startOffset + ::llc::n2u1_t{control.Border.Right, 0U}.s1(), startOffset + ::llc::n2u1_t{0U, control.Border.Top}.s1(), startOffset + ::llc::n2u1_t{control.Border.Right, control.Border.Top}.s1()	};

	int16_t						startOffsetY			= startOffset.y + controlMetrics.Total.Global.Size.y - control.Border.Bottom;
	startOffset				= {controlMetrics.Total.Global.Offset.x, startOffsetY};
	triangles[4]			= {startOffset, startOffset + ::llc::n2u1_t{0U, control.Border.Bottom}.s1(), startOffset + ::llc::n2u1_t{control.Border.Left, 0U}.s1()	};
	triangles[5]			= {startOffset + ::llc::n2u1_t{control.Border.Right, 0U}.s1(), startOffset + ::llc::n2u1_t{0U, control.Border.Top}.s1(), startOffset + ::llc::n2u1_t{control.Border.Right, control.Border.Top}.s1()	};

	startOffset				= controlMetrics.Total.Global.Offset + controlMetrics.Total.Global.Size - ::llc::n2u1_t{control.Border.Right, control.Border.Bottom}.s1();
	triangles[6]			= {startOffset, startOffset + ::llc::n2u1_t{control.Border.Right, control.Border.Bottom}.s1(), startOffset + ::llc::n2u1_t{control.Border.Right, 0U}.s1()	};
	triangles[7]			= {startOffset, startOffset + ::llc::n2u1_t{0U, control.Border.Bottom}.s1(), startOffset + ::llc::n2u1_t{control.Border.Right, control.Border.Bottom}.s1()	};
	return 0;
}

sttc	::llc::err_t	controlUpdateMetrics	(::llc::SGUI & gui, ::llc::cid_t iControl, const ::llc::n2<::llc::u1_t> & _targetSize)					{
	if_fail_fef(llc::controlInvalid(gui, iControl), "Invalid control id: %u.", iControl);

	::llc::SControlState		& controlState			= gui.Controls.States[iControl];
	const ::llc::SControlPlacement	& controlPlacement	= gui.Controls.Placement[iControl];
	::llc::n2f3_t				scale					= gui.Zoom.DPI * gui.Zoom.ZoomLevel;
	if(fabs(1.0 - scale.x) < 0.001) scale.x = 1.0;
	if(fabs(1.0 - scale.y) < 0.001) scale.y = 1.0;
	::llc::n2f3_t				scaledPosition			= {controlPlacement.Area.Offset	.x * scale.x, controlPlacement.Area.Offset	.y * scale.y};
	::llc::n2f3_t				scaledSize				= {controlPlacement.Area.Size	.x * scale.x, controlPlacement.Area.Size	.y * scale.y};
	//::llc::rect<double>	scaledBorders		= {(control.Border.Left * scale.x), (control.Border.Top * scale.y), (control.Border.Right * scale.x), (control.Border.Bottom * scale.y)};
	//::llc::rect<double>	scaledMargins		= {(control.Margin.Left * scale.x), (control.Margin.Top * scale.y), (control.Margin.Right * scale.x), (control.Margin.Bottom * scale.y)};

	::llc::SControlArea			& controlMetrics		= gui.Controls.Area[iControl];
	::llc::rect2f3_t				rectText				= {};
	::llc::SControlText			& controlText			= gui.Controls.Text[iControl];
	const ::llc::SRasterFont	& selectedFont			= *gui.Fonts[::llc::in_range(controlText.FontSelected, (int16_t)0, (int16_t)gui.Fonts.size()) ? controlText.FontSelected : gui.SelectedFont];

	const ::llc::n2u0_t			fontCharSize			= selectedFont.CharSize;
	rectText.Size			= {(double)(fontCharSize.x * controlText.Text.size()), (double)fontCharSize.y};

	const ::llc::SControlConstraints	& controlConstraints	= gui.Controls.Constraints[iControl];
	const ::llc::rectu1_t		ncSizes					= ::llc::controlNCRect(controlPlacement);
	const ::llc::rectf3_t		ncSizesScaled			= {(ncSizes.Left * scale.x), (ncSizes.Top * scale.y), (ncSizes.Right * scale.x), (ncSizes.Bottom * scale.y)};
	const ::llc::n2f3_t			ncTotalSize				= {(double)ncSizes.Left + ncSizes.Right, (double)ncSizes.Top + ncSizes.Bottom};
	const ::llc::n2f3_t			ncTotalSizeScaled		= ncTotalSize.GetScaled(scale.x, scale.y);
	if(controlConstraints.AttachSizeToText.x) scaledSize.x	= rectText.Size.x + ncTotalSizeScaled.x;
	if(controlConstraints.AttachSizeToText.y) scaledSize.y	= rectText.Size.y + ncTotalSizeScaled.y;
	const bool					isValidParent			= 0 == ::llc::controlInvalid(gui, controlState.Parent);
	const ::llc::n2u1_t			targetSize				= isValidParent ? gui.Controls.Area[controlState.Parent].Client.Global.Size.u1() : _targetSize.u1();

	if(controlConstraints.AttachSizeToControl.x == iControl) { if(controlConstraints.DockToControl.Left	!= -1) {} else { scaledPosition.x = 0; } scaledSize.x = targetSize.x; } else if(false == ::llc::controlInvalid(gui, controlConstraints.AttachSizeToControl.x)) { if(controlConstraints.DockToControl.Left != -1) {} else { scaledPosition.x = 0;} scaledSize.x = gui.Controls.Area[controlConstraints.AttachSizeToControl.x].Total.Global.Size.x; }
	if(controlConstraints.AttachSizeToControl.y == iControl) { if(controlConstraints.DockToControl.Top	!= -1) {} else { scaledPosition.y = 0; } scaledSize.y = targetSize.y; } else if(false == ::llc::controlInvalid(gui, controlConstraints.AttachSizeToControl.y)) { if(controlConstraints.DockToControl.Top  != -1) {} else { scaledPosition.y = 0;} scaledSize.y = gui.Controls.Area[controlConstraints.AttachSizeToControl.y].Total.Global.Size.y; }

	::llc::n2f3_t				minSizeScaled			= (controlConstraints.SizeMinMax.Min.f3().InPlaceScale(scale.x, scale.y));
	::llc::n2f3_t				maxSizeScaled			= (controlConstraints.SizeMinMax.Max.f3().InPlaceScale(scale.x, scale.y));
	scaledSize.x			= ::llc::max(minSizeScaled.x, ::llc::min(maxSizeScaled.x, scaledSize.x));
	scaledSize.y			= ::llc::max(minSizeScaled.y, ::llc::min(maxSizeScaled.y, scaledSize.y));
	controlMetrics.Client.Local	= {{(int16_t)ncSizesScaled.Left, (int16_t)ncSizesScaled.Top}, (scaledSize - ncTotalSizeScaled).s1()};
	::llc::realignRectangle(targetSize.u2(), ::llc::rect2<int16_t>{scaledPosition.s1(), scaledSize.s1()}, controlMetrics.Total.Local, controlPlacement.Align);
	controlMetrics.Total .Global	= controlMetrics.Total	.Local;
	controlMetrics.Client.Global	= controlMetrics.Client	.Local;
	controlMetrics.Client.Global.Offset	+= controlMetrics.Total	.Local.Offset;
	if(isValidParent) {
		::llc::SControlArea		& parentMetrics			= gui.Controls.Area[controlState.Parent];
		controlMetrics.Client.Global.Offset	+= parentMetrics.Client.Global.Offset;
		controlMetrics.Total .Global.Offset	+= parentMetrics.Client.Global.Offset;
	}

	const ::llc::rectcid		& dockToControl			= controlConstraints.DockToControl;
	if(dockToControl.Right != -1) {
		if_fail_fef(llc::controlInvalid(gui, dockToControl.Right), "Invalid control id: %i.", dockToControl.Right);
		::llc::controlUpdateMetricsTopToDown(gui, dockToControl.Right, targetSize.u1(), true);
		const ::llc::SControlPlacement	& other				= gui.Controls.Placement[dockToControl.Right];
		const ::llc::SControlArea		& otherMetrics		= gui.Controls.Area	[dockToControl.Right];
		if(::llc::bit_true(other.Align, ::llc::ALIGN_RIGHT) && ::llc::bit_false(other.Align, ::llc::ALIGN_HCENTER)) {
			controlMetrics.Total .Global.Offset.x	= otherMetrics.Total.Global.Offset.x - controlMetrics.Total.Global.Size.x;
			controlMetrics.Client.Global.Offset.x	= (int16_t)(controlMetrics.Total.Global.Offset.x + ncSizesScaled.Left);
			int16_t						diffToSubstract		= targetSize.x - otherMetrics.Total.Local.Offset.x;
			if(controlConstraints.AttachSizeToControl.x == iControl) {
				controlMetrics.Total .Global.Size.x		-= diffToSubstract;
				controlMetrics.Client.Global.Size.x		-= diffToSubstract;
				controlMetrics.Total .Global.Offset.x	+= diffToSubstract;
				controlMetrics.Client.Global.Offset.x	+= diffToSubstract;
			}
		}
		else {
			controlMetrics.Total .Global.Offset.x	= otherMetrics.Total.Global.Offset.x + otherMetrics.Total.Global.Size.x;
			controlMetrics.Client.Global.Offset.x	= (int16_t)(controlMetrics.Total.Global.Offset.x + ncSizesScaled.Left);
		}
	}
	if(dockToControl.Bottom != -1) {
		if_fail_fef(llc::controlInvalid(gui, dockToControl.Bottom), "Invalid control id: %i.", dockToControl.Bottom);
		const ::llc::SControlPlacement	& other					= gui.Controls.Placement[dockToControl.Bottom];
		const ::llc::SControlArea		& otherMetrics			= gui.Controls.Area[dockToControl.Bottom	];
		if(::llc::bit_true(other.Align, ::llc::ALIGN_BOTTOM	) && ::llc::bit_false(other.Align, ::llc::ALIGN_VCENTER)) {
			controlMetrics.Total.Global.Offset.y	= otherMetrics.Total.Global.Offset.y - controlMetrics.Total.Global.Size.y;
			controlMetrics.Client.Global.Offset.y	= (int16_t)(controlMetrics.Total.Global.Offset.y + ncSizesScaled.Top);
		} else {
			controlMetrics.Total.Global.Offset.y	= otherMetrics.Total.Global.Offset.y + otherMetrics.Total.Global.Size.y;
			controlMetrics.Client.Global.Offset.y	= (int16_t)(controlMetrics.Total.Global.Offset.y + ncSizesScaled.Top);
		}
	}
	if(dockToControl.Left != -1) {
		if_fail_fef(llc::controlInvalid(gui, dockToControl.Left), "Invalid control id: %i.", dockToControl.Left);
		::llc::controlUpdateMetricsTopToDown(gui, dockToControl.Left, targetSize, true);
		const ::llc::SControlPlacement	& other			= gui.Controls.Placement[dockToControl.Left];
		const ::llc::SControlArea		& otherMetrics	= gui.Controls.Area	[dockToControl.Left];
		if(::llc::bit_true(other.Align, ::llc::ALIGN_RIGHT) && ::llc::bit_false(other.Align, ::llc::ALIGN_HCENTER)) {
			controlMetrics.Total	.Global.Offset.x	= otherMetrics				.Total.Global.Offset.x + otherMetrics.Total.Global.Size.x - controlMetrics.Total.Global.Size.x;
			controlMetrics.Client	.Global.Offset.x	= int16_t(controlMetrics	.Total.Global.Offset.x + ncSizesScaled.Left);
		}
		else {
			controlMetrics.Total	.Global.Offset.x	= otherMetrics				.Total.Global.Offset.x;
			controlMetrics.Client	.Global.Offset.x	= int16_t(controlMetrics	.Total.Global.Offset.x + ncSizesScaled.Left);
		}
	}
	if(dockToControl.Top	!= -1) {
		if_fail_fef(llc::controlInvalid(gui, dockToControl.Top), "Invalid control id: %i.", dockToControl.Top);
		const ::llc::SControlPlacement	& other					= gui.Controls.Placement[dockToControl.Top ];
		const ::llc::SControlArea		& otherMetrics			= gui.Controls.Area	[dockToControl.Top ];
		if(::llc::bit_true(other.Align, ::llc::ALIGN_BOTTOM	) && ::llc::bit_false(other.Align, ::llc::ALIGN_VCENTER)) {
			controlMetrics.Total.Global.Offset.y	= otherMetrics.Total.Global.Offset.y - controlMetrics.Total.Global.Size.y;
			controlMetrics.Client.Global.Offset.y	= controlMetrics.Total.Global.Offset.y + ncSizes.Top ;
		}
		else {
			controlMetrics.Total.Global.Offset.y	= otherMetrics.Total.Global.Offset.y + controlMetrics.Total.Global.Offset.y;
			controlMetrics.Client.Global.Offset.y	= controlMetrics.Total.Global.Offset.y + ncSizes.Top ;
		}
	}
	{ // calculate text rectangle
		const ::llc::rect2s1_t		& targetRect			= controlMetrics.Client.Global;
		controlMetrics.Text.Offset	= {};
		controlMetrics.Text.Size	= rectText.Size.s1();
		::llc::realignRectangle(targetRect.Size.u2(), controlMetrics.Text, controlMetrics.Text, controlText.Align);
		controlMetrics.Text.Offset	+= controlMetrics.Client.Global.Offset.s1();
	}
	::buildControlGeometry(controlPlacement, controlMetrics, gui.Zoom, controlMetrics.Rectangles, controlMetrics.Triangles);
	gui.Controls.SetUpdated(iControl, true);
	
	return 0;
}

::llc::err_t			llc::controlUpdateMetricsTopToDown							(::llc::SGUI & gui, ::llc::cid_t iControl, const ::llc::n2<::llc::u1_t> & targetSize, bool forceUpdate)				{
	if(false == gui.Controls.IsUpdated(iControl) || forceUpdate) {
		if_fail_fef(::controlUpdateMetrics(gui, iControl, targetSize), "Failed to update metrics for control %i", iControl);
	}

	::llc::vcid					& children												= gui.Controls.Children[iControl];
	for(::llc::u2_t iChild = 0; iChild < children.size(); ++iChild)
		if_fail_fef(llc::controlUpdateMetricsTopToDown(gui, children[iChild], targetSize, forceUpdate), "Failed to update metrics for control %i", children[iChild]);
	return 0;
}

::llc::err_t			llc::guiUpdateMetrics									(::llc::SGUI & gui, const ::llc::n2<::llc::u1_t> & targetSize, bool forceUpdate)								{
	for(::llc::u2_t iControl = 0; iControl < gui.Controls.States.size(); ++iControl)
		if(::llc::controlInvalid(gui, gui.Controls.States[iControl].Parent) && false == ::llc::controlInvalid(gui, (::llc::cid_t)iControl)) {
			if_fail_fef(llc::controlUpdateMetricsTopToDown(gui, (::llc::cid_t)iControl, targetSize, forceUpdate), "Failed to update metrics for control %i", iControl);
		}
	gui.LastSize = targetSize;
	gui.LastZoom = gui.Zoom;
	return 0;
}

sttc	::llc::cid_t	updateGUIControlHovered	(::llc::SGUI & gui, ::llc::cid_t iControl, ::llc::SControlState & controlState, const ::llc::SInput & inputSystem, bool disabled)	noexcept	{
	if(controlState.IsHovered()) {
		if(inputSystem.ButtonDown(0) && false == controlState.IsPressed())
			gui.Controls.SetPressed(iControl, true);
		else if(inputSystem.ButtonUp(0))
		{
			gui.Controls.SetPressed(iControl, false);
			gui.Controls.SetDragging(iControl, false);
		}
	}
	else {
		if(false == disabled) {
			gui.Controls.SetHovered(iControl, true);//controlFlags.Disabled;
		}
	}
	return controlState.IsHovered() ? iControl : -1;
}

sttc	::llc::cid_t	controlProcessInput		(::llc::SGUI & gui, const ::llc::SInput & input, ::llc::cid_t iControl, const ::llc::rect2s2_t & clip)														{
	//--------------------
	::llc::SControlState		& controlState			= gui.Controls.States[iControl];
	::llc::cid_t				controlHovered			= -1;
	::llc::cid_t				controlBranch			= -1;
	cnst ::llc::rect2s2_t bounds = clip.Intersection(gui.Controls.Area[iControl].Total.Global.s2());
	if(controlState.IsPressed() && input.MouseCurrent.ButtonState[0]) {
		if(input.MouseCurrent.Position != input.MousePrevious.Position)
			gui.Controls.SetDragging(iControl, true);
		return iControl;
	}
	{
		::llc::vcid					& children				= gui.Controls.Children[iControl];
		for(::llc::u2_t iChild = 0, countChild = children.size(); iChild < countChild; ++iChild) {
			if(::llc::controlHidden(gui, children[iChild]))
				continue;
			::llc::cid_t				controlPressed			= ::controlProcessInput(gui, input, children[iChild], bounds);
			if(gui.Controls.States.size() > (::llc::u2_t)controlPressed) {
				gui.Controls.SetPressed(iControl, false);
				controlHovered			= controlPressed;
				controlBranch			= children[iChild];
			}
		}
	}
	if(input.ButtonDown(0) && ::llc::controlInvalid(gui, controlState.Parent) && false == ::llc::controlInvalid(gui, controlBranch))
		if_fail_fe(::llc::controlToFront(gui, controlBranch));
	if(controlHovered == -1 && ::llc::in_range(gui.CursorPos.s2(), bounds))
		controlHovered = ::updateGUIControlHovered(gui, iControl, controlState, input, ::llc::controlDisabled(gui, iControl) || ::llc::controlHidden(gui, iControl));
	else {
		gui.Controls.SetHovered(iControl, false);
		if(input.ButtonUp(0)) {
			gui.Controls.SetPressed(iControl, false);
			gui.Controls.SetDragging(iControl, false);
		}
	}
	return controlHovered;
}

::llc::err_t			llc::guiProcessInput	(::llc::SGUI & gui, const ::llc::SInput & input, ::llc::vpobj<::llc::SEventSystem> sysEvents)	{
	if(0 == gui.LastSize.LengthSquared()) 
		return 0;

	gui.Controls.EventQueue.clear();
	::llc::cid_t				controlHovered			= -1;
	::llc::acid					rootControlsToProcess	= {};
	rootControlsToProcess.reserve(1000);
	(void)sysEvents;
	for(::llc::u2_t iControl = 0, countControls = gui.Controls.States.size(); iControl < countControls; ++iControl) {	// Only process root parents
		const ::llc::SControlState	& controlState			= gui.Controls.States[iControl];
		if(controlState.IsUnused())
			continue;

		gui.Controls.SetAction((::llc::cid_t)iControl, false);

		if(controlState.IsDisabled())
			continue;

		if(::llc::controlHidden(gui, (::llc::cid_t)iControl))
			continue;

		if(false == ::llc::controlInvalid(gui, controlState.Parent))
			continue;

		rootControlsToProcess.push_back((::llc::cid_t)iControl);
	}

	gui.CursorPos			= {(float)input.MouseCurrent.Position.x, (float)input.MouseCurrent.Position.y}; //+= {(float)input.MouseCurrent.Deltas.x, (float)input.MouseCurrent.Deltas.y};
	for(::llc::u2_t iControl = 0, countControls = rootControlsToProcess.size(); iControl < countControls; ++iControl) {
		if(::llc::controlHidden(gui, rootControlsToProcess[iControl]))
			continue;

		::llc::cid_t				controlPressed		= ::controlProcessInput(gui, input, rootControlsToProcess[iControl], {{}, gui.LastSize.s2()});
		if(gui.Controls.States.size() > (::llc::u2_t)controlPressed)
			controlHovered			= controlPressed;
	}
	for(::llc::u2_t iControl = 0, countControls = gui.Controls.States.size(); iControl < countControls; ++iControl) {
		if(input.ButtonDown(0))
			gui.Controls.SetFocused((::llc::cid_t)iControl, (::llc::cid_t)iControl == controlHovered);
		if(iControl != (::llc::u2_t)controlHovered) {
			gui.Controls.SetHovered((::llc::cid_t)iControl, false);;
			if(0 == input.MouseCurrent.ButtonState[0]) {
				gui.Controls.SetPressed((::llc::cid_t)iControl, false);
				gui.Controls.SetDragging((::llc::cid_t)iControl, false);
			}
		}
		::llc::SControlState & controlState = gui.Controls.States[iControl];
		if(controlState.IsDragging()) {
			::llc::n2s1_t mouseDeltas = (input.MouseCurrent.Position - input.MousePrevious.Position).s1();
			mouseDeltas.InPlaceScale(1 / gui.Zoom.DPI.x, 1 / gui.Zoom.DPI.y);
			mouseDeltas.InPlaceScale(1 / gui.Zoom.ZoomLevel);
			if(mouseDeltas.x || mouseDeltas.y) {
				::llc::rectcid locks = gui.Controls.Constraints[iControl].LockToControl;
				if(locks == ::llc::rectcid{-1, -1, -1, -1} && ::llc::controlInvalid(gui, controlState.Parent))
					locks = {(::llc::cid_t)iControl, (::llc::cid_t)iControl, (::llc::cid_t)iControl, (::llc::cid_t)iControl};
				cnst ::llc::cid_t targets[] = {locks.Left, locks.Top, locks.Right, locks.Bottom};
				if_fail_fe((::llc::view<cnst ::llc::cid_t>{targets}).enumerate([&](::llc::u2_t iTarget, cnst ::llc::cid_t & id) {
					if(::llc::controlInvalid(gui, id) || (::llc::view<cnst ::llc::cid_t>{targets}).find(id) != (::llc::err_t)iTarget)
						rtrn 0;
					::llc::SControlPlacement & placement = gui.Controls.Placement[id];
					cnst ::llc::minmax2s1_t & limits = gui.Controls.Constraints[id].SizeMinMax;
					::llc::n2s2_t first = {locks.Left == id ? mouseDeltas.x : 0, locks.Top == id ? mouseDeltas.y : 0};
					::llc::n2s2_t last = {locks.Right == id ? mouseDeltas.x : 0, locks.Bottom == id ? mouseDeltas.y : 0};
					cnst ::llc::n2s2_t oldSize = placement.Area.Size.s2();
					cnst ::llc::n2s2_t size = {first.x == last.x ? oldSize.x : ::llc::clamped(oldSize.x + last.x - first.x, (::llc::s2_t)limits.Min.x, (::llc::s2_t)limits.Max.x), first.y == last.y ? oldSize.y : ::llc::clamped(oldSize.y + last.y - first.y, (::llc::s2_t)limits.Min.y, (::llc::s2_t)limits.Max.y)};
					if(locks.Left == id && locks.Right != id) first.x = oldSize.x - size.x;
					if(locks.Right == id && locks.Left != id) last.x = size.x - oldSize.x;
					if(locks.Top == id && locks.Bottom != id) first.y = oldSize.y - size.y;
					if(locks.Bottom == id && locks.Top != id) last.y = size.y - oldSize.y;
					placement.Area.Offset.x += (::llc::s1_t)(((placement.Align & ::llc::ALIGN_HCENTER) == ::llc::ALIGN_RIGHT) ? -last.x : ((placement.Align & ::llc::ALIGN_HCENTER) == ::llc::ALIGN_HCENTER) ? first.x + (size.x >> 1) - (oldSize.x >> 1) : first.x);
					placement.Area.Offset.y += (::llc::s1_t)(((placement.Align & ::llc::ALIGN_VCENTER) == ::llc::ALIGN_BOTTOM) ? -last.y : ((placement.Align & ::llc::ALIGN_VCENTER) == ::llc::ALIGN_VCENTER) ? first.y + (size.y >> 1) - (oldSize.y >> 1) : first.y);
					placement.Area.Size = size.s1();
					rtrn ::llc::controlMetricsInvalidate(gui, id);
				}));
			}
		}
	}

	return controlHovered == -1 ? gui.Controls.States.size() : controlHovered;
}

::llc::err_t			llc::guiDeselect		(::llc::SGUI & gui)	{
	return ::llc::controlDeselect(gui.Controls);
}

::llc::err_t			llc::guiSelect			(::llc::SGUI & gui, ::llc::cid_t controlToSelect)	{
	return ::llc::controlSelect(gui.Controls, controlToSelect);
}

::llc::err_t			llc::controlHidden		(const ::llc::SGUI & gui, ::llc::cid_t iControl)	{
	return ::llc::controlHidden(gui.Controls, iControl);
}

::llc::err_t			llc::controlDisabled	(const ::llc::SGUI & gui, ::llc::cid_t iControl)	{
	return ::llc::controlDisabled(gui.Controls, iControl);
}

::llc::err_t			llc::controlMetricsInvalidate	(::llc::SGUI & gui, ::llc::cid_t iControl)	{
	return ::llc::controlMetricsInvalidate(gui.Controls, iControl);
}

::llc::err_t			llc::guiGetProcessableControls	(const ::llc::SGUI & gui, ::llc::acid & controlIndices) {
	return ::llc::controlActions(gui.Controls, controlIndices);
}

::llc::err_t			llc::guiProcessControls		(const ::llc::SGUI & gui, const ::llc::function<::llc::err_t(::llc::cid_t iControl)> & funcOnExecute) {
	return ::llc::controlHandle(gui.Controls, funcOnExecute);
}

::llc::err_t			llc::guiProcessControls		(const ::llc::SGUI & gui, ::llc::vcid controlsToProcess, const ::llc::function<::llc::err_t(::llc::cid_t iControl)> & funcOnExecute) {
	return ::llc::controlHandle(gui.Controls, controlsToProcess, funcOnExecute);
}

::llc::err_t			llc::controlTextSet		(::llc::SGUI & gui, ::llc::cid_t iControl, ::llc::vcst_t text) {
	return ::llc::controlTextSet(gui.Controls, iControl, text);
}

::llc::err_t			llc::controlFontSet		(::llc::SGUI & gui, ::llc::cid_t iControl, int16_t iFont) {
	return ::llc::controlFontSet(gui.Controls, iControl, iFont);
}

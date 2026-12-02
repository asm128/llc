#include "llc_gui_viewport.h"
#include "llc_label.h"

bool					llc::viewportIsPressed	(cnst ::llc::SGUI & gui, cnst ::llc::SViewport & viewport)											nxpt	{
	rtrn gui.Controls.IsPressed(viewport.IdControl)
		|| gui.Controls.IsPressed(viewport.IdControls[::llc::VIEWPORT_CONTROL_TITLE])
		|| gui.Controls.IsPressed(viewport.IdControls[::llc::VIEWPORT_CONTROL_TARGET])
		;
}

::llc::err_t			llc::viewportActivate	(::llc::SGUI & gui, ::llc::cid_t idParent, ::llc::view<cnst ::llc::SViewport> viewports, ::llc::u0_t iViewport) {
	if_true_fe(iViewport >= viewports.size());
	cnst ::llc::cid_t			idRoot				= viewports[iViewport].IdControl;
	::llc::acid					& parentChildren		= gui.Controls.Children[idParent];
	if(0 == parentChildren.size() || parentChildren[parentChildren.size() - 1] != idRoot) {
		if_fail_fe(::llc::controlToFront(gui, idRoot));
	}
	if_fail_fe(viewports.for_each([&gui, idRoot](cnst ::llc::SViewport & viewport) {
		cnst bool active = viewport.IdControl == idRoot;
		gui.Controls.SetSelected(viewport.IdControl, active);
		gui.Controls.SetSelected(viewport.IdControls[::llc::VIEWPORT_CONTROL_TITLE], active);
		rtrn 0;
	}));
	rtrn 0;
}

::llc::err_t			llc::viewportFold		(::llc::SGUI & gui, ::llc::SViewport & viewport) {
	::llc::SControlPlacement	& root					= gui.Controls.Placement[viewport.IdControl];
	cnst ::llc::cid_t			idClient				= viewport.IdControls[::llc::VIEWPORT_CONTROL_TARGET];
	cnst bool wasHidden = gui.Controls.IsHidden(idClient);
	gui.Controls.SetHidden(idClient, !wasHidden);
	if(wasHidden == gui.Controls.IsHidden(idClient)) rtrn 0;
	if(wasHidden) {
		root.Area.Size		= viewport.UnfoldedSize;
	}
	else {
		viewport.UnfoldedSize	= root.Area.Size;
		root.Area.Size.y		= 30;
	}
	rtrn ::llc::controlMetricsInvalidate(gui, viewport.IdControl);
}

::llc::err_t			llc::viewportInitialize	(::llc::SGUI & gui, ::llc::SViewport & viewport)			{
	const ::llc::n2u0_t			fontCharSize			= gui.Fonts[gui.SelectedFont]->CharSize;
	int16_t						heightTitleBar			= fontCharSize.y + 4;
	::llc::u2_t					widthTarget				= 800;
	const ::llc::n2f3_t			targetSize				= {(double)widthTarget, widthTarget * (9 / 16.0)};

	//if(-1 == viewport.IdControl)
	{
		viewport.IdControl		= ::llc::controlCreate(gui);
		//::llc::SControlMode			& controlMode			= gui.Controls.Modes		[viewport.IdControl];
		//controlMode.Design		= true;
		::llc::SControlPlacement	& control				= gui.Controls.Placement	[viewport.IdControl];
		control.Align			= ::llc::ALIGN_TOP_LEFT;
		control.Border = control.Margin	= {1, 1, 1, 1};

		const ::llc::u2_t				widthViewport			= (::llc::u2_t)(targetSize.x + ::llc::controlNCSpacing(control).x);
		const ::llc::u2_t				heightViewport			= (::llc::u2_t)(targetSize.y + ((int64_t)heightTitleBar + ::llc::controlNCSpacing(control).y));
		control.Area.Size		= {(int16_t)widthViewport, (int16_t)heightViewport};
		for(::llc::u2_t iElement = 0; iElement < viewport.IdControls.size(); ++iElement) {
			if_fail_fe(viewport.IdControls[iElement] = ::llc::controlCreate(gui));
			::llc::SControlConstraints	& controlConstraints	= gui.Controls.Constraints	[viewport.IdControls[iElement]];
			controlConstraints.AttachSizeToControl.x	= viewport.IdControls[iElement];
			if_fail_fef(llc::controlSetParent(gui, viewport.IdControls[iElement], viewport.IdControl), "iElement: %i, viewport.IdControl: %i", iElement, viewport.IdControl);
		}
		for(::llc::u2_t iElement = 0; iElement < VIEWPORT_CONTROL_TITLE; ++iElement) {
			gui.Controls.Placement  [viewport.IdControls[iElement]].Area.Size			= {16, 16};
			gui.Controls.Placement  [viewport.IdControls[iElement]].Area.Offset			= {-2, -2};
			gui.Controls.Constraints[viewport.IdControls[iElement]].AttachSizeToControl	= {-1, -1};
		}
	}
	{
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_LEFT			]].Align = ::llc::ALIGN_CENTER_LEFT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_TOP			]].Align = ::llc::ALIGN_CENTER_TOP		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_RIGHT			]].Align = ::llc::ALIGN_CENTER_RIGHT	;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_BOTTOM		]].Align = ::llc::ALIGN_CENTER_BOTTOM	;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_TOP_LEFT		]].Align = ::llc::ALIGN_TOP_LEFT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_TOP_RIGHT		]].Align = ::llc::ALIGN_TOP_RIGHT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_BOTTOM_LEFT	]].Align = ::llc::ALIGN_BOTTOM_LEFT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT	]].Align = ::llc::ALIGN_BOTTOM_RIGHT	;

	}
	{
		::llc::SControlPlacement	& control				= gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_CLOSE]];
		::llc::SControlText			& controlText			= gui.Controls.Text		[viewport.IdControls[VIEWPORT_CONTROL_CLOSE]];
		control.Area.Size		= {(int16_t)heightTitleBar, (int16_t)heightTitleBar};
		control.Align			= ::llc::ALIGN_TOP_RIGHT;
		controlText.Text		= {"X", (::llc::u2_t)1};
		controlText.Align		= ::llc::ALIGN_CENTER;
		::llc::SControlConstraints	& controlConstraints	= gui.Controls.Constraints[viewport.IdControls[VIEWPORT_CONTROL_CLOSE]];
		controlConstraints.AttachSizeToControl	= {-1, -1};
	}
	{
		::llc::SControlPlacement	& control				= gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_TITLE]];
		::llc::SControlText			& controlText			= gui.Controls.Text		[viewport.IdControls[VIEWPORT_CONTROL_TITLE]];
		control.Area.Size.y		= heightTitleBar;
		sttc	int32_t				counterVPs				= 0;
		++counterVPs;
		sc_t						buffer [256];
		const int32_t				titleLen				= snprintf(buffer, ::llc::size(buffer) - 2, "Viewport #%i", counterVPs);
		controlText.Text		= {::llc::label(buffer).begin(), (::llc::u2_t)titleLen};
		controlText.Align		= ::llc::ALIGN_CENTER;
		control.Area.Offset.x	= heightTitleBar;
		control.Align			= ::llc::ALIGN_TOP_RIGHT;
		::llc::SControlConstraints	& controlConstraints	= gui.Controls.Constraints[viewport.IdControls[VIEWPORT_CONTROL_TITLE]];
		controlConstraints.DockToControl	= {-1, -1, viewport.IdControls[VIEWPORT_CONTROL_CLOSE], -1};
	}
	{
		::llc::SControlDraw				& controlDraw		= gui.Controls.Draw		[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		::llc::SControlPlacement		& control			= gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		::llc::SControlText				& controlText		= gui.Controls.Text		[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		controlText.Align			= ::llc::ALIGN_CENTER_TOP;
		control.Border				= {};
		control.Margin				= {};
		control.Area.Size			= targetSize.s1();
		//control.Area.Offset.y		= heightTitleBar;
		controlDraw.ColorTheme			= 60;
		::llc::SControlConstraints		& controlConstraints	= gui.Controls.Constraints[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		controlConstraints.DockToControl	= {-1, -1, -1, viewport.IdControls[VIEWPORT_CONTROL_TITLE]};
		//controlConstraints.AttachSizeToControl	= {-1, viewport.IdControl};
	}
	//for(::llc::u2_t i = 0; i < 2; ++i)
	//	::llc::controlUpdateMetricsTopToDown(gui, viewport.IdControl, gui.LastSize, true);
	return 0;
}

namespace llc {
sttc llc::err_t viewportResize(SGUI & gui, cnst SInput & input, SViewport & viewport, llc::VIEWPORT_CONTROL resizeControl) {
	cnst cid_t idViewport = viewport.IdControl;
	cnst cid_t idTarget = viewport.IdControls[VIEWPORT_CONTROL_TARGET];
	n2s1_t mouseDeltas = (input.MouseCurrent.Position - input.MousePrevious.Position).s1();
	if(0 == mouseDeltas.x && 0 == mouseDeltas.y)
		rtrn 0;
	mouseDeltas.InPlaceScale(1 / gui.Zoom.DPI.x, 1 / gui.Zoom.DPI.y);
	mouseDeltas.InPlaceScale(1 / gui.Zoom.ZoomLevel);
	b8_c resizeLeft = VIEWPORT_CONTROL_RESIZE_LEFT == resizeControl || VIEWPORT_CONTROL_RESIZE_TOP_LEFT == resizeControl || VIEWPORT_CONTROL_RESIZE_BOTTOM_LEFT == resizeControl;
	b8_c resizeRight = VIEWPORT_CONTROL_RESIZE_RIGHT == resizeControl || VIEWPORT_CONTROL_RESIZE_TOP_RIGHT == resizeControl || VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT == resizeControl;
	b8_c resizeTop = VIEWPORT_CONTROL_RESIZE_TOP == resizeControl || VIEWPORT_CONTROL_RESIZE_TOP_LEFT == resizeControl || VIEWPORT_CONTROL_RESIZE_TOP_RIGHT == resizeControl;
	b8_c resizeBottom = VIEWPORT_CONTROL_RESIZE_BOTTOM == resizeControl || VIEWPORT_CONTROL_RESIZE_BOTTOM_LEFT == resizeControl || VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT == resizeControl;
	SControlPlacement & placementViewport = gui.Controls.Placement[idViewport];
	SControlPlacement & placementTarget = gui.Controls.Placement[idTarget];
	if(resizeLeft) {
		mouseDeltas.x = min(mouseDeltas.x, placementTarget.Area.Size.x);
		placementViewport.Area.Offset.x += mouseDeltas.x;
		placementViewport.Area.Size.x -= mouseDeltas.x;
		placementTarget.Area.Size.x -= mouseDeltas.x;
	}
	else if(resizeRight) {
		mouseDeltas.x = max(mouseDeltas.x, (s1_t)-placementTarget.Area.Size.x);
		placementViewport.Area.Size.x += mouseDeltas.x;
		placementTarget.Area.Size.x += mouseDeltas.x;
	}
	if(resizeTop) {
		mouseDeltas.y = min(mouseDeltas.y, placementTarget.Area.Size.y);
		placementViewport.Area.Offset.y += mouseDeltas.y;
		placementViewport.Area.Size.y -= mouseDeltas.y;
		placementTarget.Area.Size.y -= mouseDeltas.y;
	}
	else if(resizeBottom) {
		mouseDeltas.y = max(mouseDeltas.y, (s1_t)-placementTarget.Area.Size.y);
		placementViewport.Area.Size.y += mouseDeltas.y;
		placementTarget.Area.Size.y += mouseDeltas.y;
	}
	viewport.UnfoldedSize = placementViewport.Area.Size;
	rtrn controlMetricsInvalidate(gui, idViewport);
}

err_t viewportUpdate(SGUI & gui, cnst SInput & input, SViewport & viewport) {
	cnst cid_t idViewport = viewport.IdControl;
	if_true_vef(-1, controlInvalid(gui, idViewport), "Invalid viewport control: %i.", idViewport);
	if(controlHidden(gui, idViewport))
		rtrn 0;
	cnst cid_t idTitle = viewport.IdControls[VIEWPORT_CONTROL_TITLE];
	cnst cid_t idTarget = viewport.IdControls[VIEWPORT_CONTROL_TARGET];
	if_true_fe(controlInvalid(gui, idTitle) || controlInvalid(gui, idTarget));
	cnst SControlState & titleState = gui.Controls.States[idTitle];
	if(input.ButtonDown(0) && titleState.IsPressed())
		if_fail_fe(controlToFront(gui, idViewport));
	if(titleState.IsDragging()) {
		n2s1_t mouseDeltas = (input.MouseCurrent.Position - input.MousePrevious.Position).s1();
		if(mouseDeltas.x || mouseDeltas.y) {
			mouseDeltas.InPlaceScale(1 / gui.Zoom.DPI.x, 1 / gui.Zoom.DPI.y);
			mouseDeltas.InPlaceScale(1 / gui.Zoom.ZoomLevel);
			SControlPlacement & placement = gui.Controls.Placement[idViewport];
			placement.Area.Offset.x += ((placement.Align & ALIGN_HCENTER) == ALIGN_RIGHT) ? -mouseDeltas.x : mouseDeltas.x;
			placement.Area.Offset.y += ((placement.Align & ALIGN_VCENTER) == ALIGN_BOTTOM) ? -mouseDeltas.y : mouseDeltas.y;
			if_fail_fe(controlMetricsInvalidate(gui, idViewport));
		}
		rtrn 0;
	}
	if(false == gui.Controls.IsHidden(idTarget)) {
		cnst err_t iResize = view<cid_t>{viewport.IdControls.Storage, VIEWPORT_CONTROL_TITLE}.find([&gui](cnst cid_t & id) { rtrn gui.Controls.IsDragging(id); });
		if(iResize >= 0)
			rtrn viewportResize(gui, input, viewport, (VIEWPORT_CONTROL)iResize);
	}
	rtrn 0;
}
}

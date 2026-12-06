#include "llc_gui_viewport.h"
#include "llc_label.h"

llc::cid_t llc::viewportControl(cnst SGUI & gui, cid_t idViewport, VIEWPORT_CONTROL control) {
	if_true_vef(CID_INVALID, controlInvalid(gui.Controls, idViewport), "Invalid viewport control: %i.", idViewport);
	if_true_vef(CID_INVALID, control < 0 || control >= VIEWPORT_CONTROL_COUNT, "Invalid viewport part: %i.", control);
	if_true_vef(CID_INVALID, gui.Controls.Children[idViewport].size() < VIEWPORT_CONTROL_COUNT, "Control %i is not a viewport.", idViewport);
	rtrn gui.Controls.Children[idViewport][control];
}

llc::cid_t llc::viewportCreate(SGUI & gui, cid_t idParent) {
	if_true_vef(CID_INVALID, gui.Fonts.size() <= gui.SelectedFont, "Invalid GUI font index: %u.", gui.SelectedFont);
	cnst n2u0_t fontCharSize = gui.Fonts[gui.SelectedFont]->CharSize;
	cnst s1_t heightTitleBar = fontCharSize.y + 4;
	cnst n2f3_t targetSize = {800.0, 800 * (9 / 16.0)};
	cid_t idViewport = CID_INVALID;
	if_fail_fe(idViewport = controlCreate(gui));
	if(idParent != CID_INVALID)
		if_fail_fe(controlSetParent(gui.Controls, idViewport, idParent));
	SControlPlacement & viewport = gui.Controls.Placement[idViewport];
	viewport.Align = ALIGN_TOP_LEFT;
	viewport.Border = {1, 1, 1, 1};
	viewport.Margin = {1, (u0_t)(heightTitleBar + 1), 1, 1};
	viewport.Area.Size =
		{ (s1_t)(targetSize.x + controlNCSpacing(viewport).x)
		, (s1_t)(targetSize.y + controlNCSpacing(viewport).y)
		};
	astcid<VIEWPORT_CONTROL_COUNT> parts = {};
	if_fail_fe((view<cid_t>{parts}).for_each([&](cid_t & idControl) -> err_t {
		if_fail_fe(idControl = controlCreateChild(gui, idViewport));
		rtrn 0;
	}));
	view<cid_t> resizeControls = gui.Controls.Children[idViewport];
	if_fail_fe(resizeControls.slice(resizeControls, 0, VIEWPORT_CONTROL_TITLE));
	if_fail_fe(resizeControls.for_each([&](cid_t & idControl) -> err_t {
		gui.Controls.Placement[idControl].Area.Size = {16, 16};
		gui.Controls.Placement[idControl].Area.Offset = {-2, -2};
		rtrn 0;
	}));
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_LEFT        )].Align = ALIGN_CENTER_LEFT;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_TOP         )].Align = ALIGN_CENTER_TOP;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_RIGHT       )].Align = ALIGN_CENTER_RIGHT;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_BOTTOM      )].Align = ALIGN_CENTER_BOTTOM;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_TOP_LEFT    )].Align = ALIGN_TOP_LEFT;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_TOP_RIGHT   )].Align = ALIGN_TOP_RIGHT;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_BOTTOM_LEFT )].Align = ALIGN_BOTTOM_LEFT;
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT)].Align = ALIGN_BOTTOM_RIGHT;
	cnst cid_t idClose = viewportControl(gui, idViewport, VIEWPORT_CONTROL_CLOSE);
	gui.Controls.Placement[idClose].Area.Size = {heightTitleBar, heightTitleBar};
	gui.Controls.Placement[idClose].Align = ALIGN_TOP_RIGHT;
	gui.Controls.Text[idClose].Text = "X";
	gui.Controls.Text[idClose].Align = ALIGN_CENTER;
	gui.Controls.Placement[idClose].Area.Offset.y = (s1_t)-(heightTitleBar + 1);
	cnst cid_t idTitle = viewportControl(gui, idViewport, VIEWPORT_CONTROL_TITLE);
	gui.Controls.Placement[idTitle].Area.Size.y = heightTitleBar;
	gui.Controls.Placement[idTitle].Area.Offset.y = (s1_t)-(heightTitleBar + 1);
	gui.Controls.Text[idTitle].Align = ALIGN_CENTER;
	gui.Controls.Placement[idTitle].Area.Offset.x = heightTitleBar;
	gui.Controls.Placement[idTitle].Align = ALIGN_TOP_RIGHT;
	gui.Controls.Constraints[idTitle].AttachSizeToControl.x = idTitle;
	gui.Controls.Constraints[idTitle].DockToControl = {-1, -1, idClose, -1};
	cnst cid_t idTarget = viewportControl(gui, idViewport, VIEWPORT_CONTROL_TARGET);
	gui.Controls.Text[idTarget].Align = ALIGN_CENTER_TOP;
	gui.Controls.Placement[idTarget].Border = {};
	gui.Controls.Placement[idTarget].Margin = {};
	gui.Controls.Placement[idTarget].Area.Size = targetSize.s1();
	gui.Controls.Draw[idTarget].ColorTheme = 60;
	gui.Controls.Constraints[idTarget].AttachSizeToControl = {idTarget, idTarget};
	cnst rectcid locks[] =
		{ {idViewport, -1, -1, -1}, {-1, idViewport, -1, -1}, {-1, -1, idViewport, -1}, {-1, -1, -1, idViewport}
		, {idViewport, idViewport, -1, -1}, {-1, idViewport, idViewport, -1}, {idViewport, -1, -1, idViewport}, {-1, -1, idViewport, idViewport}
		, {idViewport, idViewport, idViewport, idViewport}
		};
	if_fail_fe((view<cnst rectcid>{locks}).enumerate([&](u2_t i, cnst rectcid & lock) -> err_t {
		gui.Controls.Constraints[gui.Controls.Children[idViewport][i]].LockToControl = lock;
		rtrn 0;
	}));
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_TOP      )].Area.Offset.y = (s1_t)-(heightTitleBar + 4);
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_TOP_LEFT )].Area.Offset.y = (s1_t)-(heightTitleBar + 4);
	gui.Controls.Placement[viewportControl(gui, idViewport, VIEWPORT_CONTROL_RESIZE_TOP_RIGHT)].Area.Offset.y = (s1_t)-(heightTitleBar + 4);
	gui.Controls.Constraints[idViewport].SizeMinMax.Min = viewport.Area.Size - gui.Controls.Placement[idTarget].Area.Size;
	rtrn idViewport;
}

llc::b8_t llc::viewportIsPressed(cnst SGUI & gui, cnst SViewport & viewport) nxpt {
	rtrn gui.Controls.IsPressed(viewport.IdControl)
		|| gui.Controls.IsPressed(viewport.IdControls[VIEWPORT_CONTROL_TITLE])
		|| gui.Controls.IsPressed(viewport.IdControls[VIEWPORT_CONTROL_TARGET])
		;
}

llc::err_t llc::viewportActivate(SGUI & gui, cid_t idParent, view<cnst SViewport> viewports, u0_t iViewport) {
	if_true_fe(iViewport >= viewports.size());
	cnst cid_t idRoot = viewports[iViewport].IdControl;
	acid & parentChildren = gui.Controls.Children[idParent];
	if(0 == parentChildren.size() || parentChildren[parentChildren.size() - 1] != idRoot)
		if_fail_fe(controlToFront(gui.Controls, idRoot));
	if_fail_fe(viewports.for_each([&gui, idRoot](cnst SViewport & viewport) {
		cnst b8_t active = viewport.IdControl == idRoot;
		gui.Controls.SetSelected(viewport.IdControl, active);
		gui.Controls.SetSelected(viewport.IdControls[VIEWPORT_CONTROL_TITLE], active);
		rtrn 0;
	}));
	rtrn 0;
}

llc::err_t llc::viewportFold(SGUI & gui, SViewport & viewport) {
	SControlPlacement & root = gui.Controls.Placement[viewport.IdControl];
	cnst cid_t idClient = viewport.IdControls[VIEWPORT_CONTROL_TARGET];
	cnst b8_t wasHidden = gui.Controls.IsHidden(idClient);
	gui.Controls.SetHidden(idClient, !wasHidden);
	if(wasHidden == gui.Controls.IsHidden(idClient))
		rtrn 0;
	if(wasHidden)
		root.Area.Size = viewport.UnfoldedSize;
	else {
		viewport.UnfoldedSize = root.Area.Size;
		root.Area.Size.y = 30;
	}
	rtrn controlMetricsInvalidate(gui.Controls, viewport.IdControl);
}

llc::err_t 		llc::viewportInitialize	(SGUI & gui, SViewport & viewport)			{
	cnst n2u0_t			fontCharSize			= gui.Fonts[gui.SelectedFont]->CharSize;
	s1_t						heightTitleBar			= fontCharSize.y + 4;
	u2_t					widthTarget				= 800;
	cnst n2f3_t			targetSize				= {(f3_t)widthTarget, widthTarget * (9 / 16.0)};

	//if(-1 == viewport.IdControl)
	{
		viewport.IdControl		= controlCreate(gui);
		//SControlMode			& controlMode			= gui.Controls.Modes		[viewport.IdControl];
		//controlMode.Design		= true;
		SControlPlacement	& control				= gui.Controls.Placement	[viewport.IdControl];
		control.Align			= ALIGN_TOP_LEFT;
		control.Border = control.Margin	= {1, 1, 1, 1};

		u2_c				widthViewport			= (u2_t)(targetSize.x + controlNCSpacing(control).x);
		u2_c				heightViewport			= (u2_t)(targetSize.y + ((s3_t)heightTitleBar + controlNCSpacing(control).y));
		control.Area.Size		= {(s1_t)widthViewport, (s1_t)heightViewport};
		for(u2_t iElement = 0; iElement < viewport.IdControls.size(); ++iElement) {
			if_fail_fe(viewport.IdControls[iElement] = controlCreate(gui));
			SControlConstraints	& controlConstraints	= gui.Controls.Constraints	[viewport.IdControls[iElement]];
			controlConstraints.AttachSizeToControl.x	= viewport.IdControls[iElement];
			if_fail_fef(controlSetParent(gui.Controls, viewport.IdControls[iElement], viewport.IdControl), "iElement: %i, viewport.IdControl: %i", iElement, viewport.IdControl);
		}
		for(u2_t iElement = 0; iElement < VIEWPORT_CONTROL_TITLE; ++iElement) {
			gui.Controls.Placement  [viewport.IdControls[iElement]].Area.Size			= {16, 16};
			gui.Controls.Placement  [viewport.IdControls[iElement]].Area.Offset			= {-2, -2};
			gui.Controls.Constraints[viewport.IdControls[iElement]].AttachSizeToControl	= {-1, -1};
		}
	}
	{
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_LEFT			]].Align = ALIGN_CENTER_LEFT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_TOP			]].Align = ALIGN_CENTER_TOP		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_RIGHT			]].Align = ALIGN_CENTER_RIGHT	;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_BOTTOM		]].Align = ALIGN_CENTER_BOTTOM	;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_TOP_LEFT		]].Align = ALIGN_TOP_LEFT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_TOP_RIGHT		]].Align = ALIGN_TOP_RIGHT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_BOTTOM_LEFT	]].Align = ALIGN_BOTTOM_LEFT		;
		gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT	]].Align = ALIGN_BOTTOM_RIGHT	;

	}
	{
		SControlPlacement	& control				= gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_CLOSE]];
		SControlText			& controlText			= gui.Controls.Text		[viewport.IdControls[VIEWPORT_CONTROL_CLOSE]];
		control.Area.Size		= {(s1_t)heightTitleBar, (s1_t)heightTitleBar};
		control.Align			= ALIGN_TOP_RIGHT;
		controlText.Text		= {"X", (u2_t)1};
		controlText.Align		= ALIGN_CENTER;
		SControlConstraints	& controlConstraints	= gui.Controls.Constraints[viewport.IdControls[VIEWPORT_CONTROL_CLOSE]];
		controlConstraints.AttachSizeToControl	= {-1, -1};
	}
	{
		SControlPlacement	& control				= gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_TITLE]];
		SControlText			& controlText			= gui.Controls.Text		[viewport.IdControls[VIEWPORT_CONTROL_TITLE]];
		control.Area.Size.y		= heightTitleBar;
		sttc	s2_t				counterVPs				= 0;
		++counterVPs;
		sc_t						buffer [256];
		cnst s2_t				titleLen				= snprintf(buffer, size(buffer) - 2, "Viewport #%i", counterVPs);
		controlText.Text		= {label(buffer).begin(), (u2_t)titleLen};
		controlText.Align		= ALIGN_CENTER;
		control.Area.Offset.x	= heightTitleBar;
		control.Align			= ALIGN_TOP_RIGHT;
		SControlConstraints	& controlConstraints	= gui.Controls.Constraints[viewport.IdControls[VIEWPORT_CONTROL_TITLE]];
		controlConstraints.DockToControl	= {-1, -1, viewport.IdControls[VIEWPORT_CONTROL_CLOSE], -1};
	}
	{
		SControlDraw				& controlDraw		= gui.Controls.Draw		[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		SControlPlacement		& control			= gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		SControlText				& controlText		= gui.Controls.Text		[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		controlText.Align			= ALIGN_CENTER_TOP;
		control.Border				= control.Margin				= {};
		control.Area.Size			= targetSize.s1();
		//control.Area.Offset.y		= heightTitleBar;
		controlDraw.ColorTheme			= 60;
		SControlConstraints		& controlConstraints	= gui.Controls.Constraints[viewport.IdControls[VIEWPORT_CONTROL_TARGET]];
		controlConstraints.DockToControl	= {-1, -1, -1, viewport.IdControls[VIEWPORT_CONTROL_TITLE]};
		//controlConstraints.AttachSizeToControl	= {-1, viewport.IdControl};
	}
	cnst cid_t root = viewport.IdControl;
	cnst rectcid locks[] = {
		{root, -1, -1, -1}, {-1, root, -1, -1}, {-1, -1, root, -1}, {-1, -1, -1, root},
		{root, root, -1, -1}, {-1, root, root, -1}, {root, -1, -1, root}, {-1, -1, root, root},
		{root, root, root, root}
	};
	if_fail_fe((view<cnst rectcid>{locks}).enumerate([&](u2_t i, cnst rectcid & lock) {
		gui.Controls.Constraints[viewport.IdControls[i]].LockToControl = lock;
		rtrn 0;
	}));
	viewport.UnfoldedSize = gui.Controls.Placement[root].Area.Size;
	gui.Controls.Constraints[root].SizeMinMax.Min = viewport.UnfoldedSize - gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_TARGET]].Area.Size;
	//for(u2_t i = 0; i < 2; ++i)
	//	controlUpdateMetricsTopToDown(gui, viewport.IdControl, gui.Controls.LastSize, true);
	return 0;
}

llc::err_t llc::viewportUpdate(SGUI & gui, cnst SInput & input, SViewport & viewport) {
	cnst cid_t idViewport = viewport.IdControl;
	if_true_vef(-1, controlInvalid(gui.Controls, idViewport), "Invalid viewport control: %i.", idViewport);
	if(controlHidden(gui.Controls, idViewport))
		rtrn 0;
	cnst cid_t idTitle = viewport.IdControls[VIEWPORT_CONTROL_TITLE];
	cnst cid_t idTarget = viewport.IdControls[VIEWPORT_CONTROL_TARGET];
	if_true_fe(controlInvalid(gui.Controls, idTitle) || controlInvalid(gui.Controls, idTarget));
	if(input.ButtonDown(0) && gui.Controls.IsPressed(idTitle))
		if_fail_fe(controlToFront(gui.Controls, idViewport));
	if(false == gui.Controls.IsHidden(idTarget)) {
		cnst n2s1_t size = gui.Controls.Placement[idViewport].Area.Size;
		SControlPlacement & client = gui.Controls.Placement[idTarget];
		if(size != viewport.UnfoldedSize) {
			client.Area.Size += size - viewport.UnfoldedSize;
			viewport.UnfoldedSize = size;
			if_fail_fe(controlMetricsInvalidate(gui.Controls, idViewport));
		}
		gui.Controls.Constraints[idViewport].SizeMinMax.Min = size - client.Area.Size;
	}
	rtrn 0;
}

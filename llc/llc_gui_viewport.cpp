#include "llc_gui_viewport.h"
#include "llc_label.h"

::llc::cid_t llc::viewportControl(cnst ::llc::SGUI & gui, ::llc::cid_t idViewport, ::llc::VIEWPORT_CONTROL control) {
	if_true_vef(::llc::CID_INVALID, ::llc::controlInvalid(gui, idViewport), "Invalid viewport control: %i.", idViewport);
	if_true_vef(::llc::CID_INVALID, control < 0 || control >= ::llc::VIEWPORT_CONTROL_COUNT, "Invalid viewport part: %i.", control);
	if_true_vef(::llc::CID_INVALID, gui.Controls.Children[idViewport].size() < ::llc::VIEWPORT_CONTROL_COUNT, "Control %i is not a viewport.", idViewport);
	rtrn gui.Controls.Children[idViewport][control];
}

::llc::cid_t llc::viewportCreate(::llc::SGUI & gui, ::llc::cid_t idParent) {
	if_true_vef(::llc::CID_INVALID, gui.Fonts.size() <= gui.SelectedFont, "Invalid GUI font index: %u.", gui.SelectedFont);
	cnst ::llc::n2u0_t fontCharSize = gui.Fonts[gui.SelectedFont]->CharSize;
	cnst ::llc::s1_t heightTitleBar = fontCharSize.y + 4;
	cnst ::llc::n2f3_t targetSize = {800.0, 800 * (9 / 16.0)};
	::llc::cid_t idViewport = ::llc::CID_INVALID;
	if_fail_fe(idViewport = ::llc::controlCreate(gui));
	if(idParent != ::llc::CID_INVALID)
		if_fail_fe(::llc::controlSetParent(gui, idViewport, idParent));
	::llc::SControlPlacement & viewport = gui.Controls.Placement[idViewport];
	viewport.Align = ::llc::ALIGN_TOP_LEFT;
	viewport.Border = {1, 1, 1, 1};
	viewport.Margin = {1, (::llc::u0_t)(heightTitleBar + 1), 1, 1};
	viewport.Area.Size =
		{ (::llc::s1_t)(targetSize.x + ::llc::controlNCSpacing(viewport).x)
		, (::llc::s1_t)(targetSize.y + ::llc::controlNCSpacing(viewport).y)
		};
	::llc::astcid<::llc::VIEWPORT_CONTROL_COUNT> parts = {};
	if_fail_fe((::llc::view<::llc::cid_t>{parts}).for_each([&](::llc::cid_t & idControl) -> ::llc::err_t {
		if_fail_fe(idControl = ::llc::controlCreateChild(gui, idViewport));
		rtrn 0;
	}));
	::llc::view<::llc::cid_t> resizeControls = gui.Controls.Children[idViewport];
	if_fail_fe(resizeControls.slice(resizeControls, 0, ::llc::VIEWPORT_CONTROL_TITLE));
	if_fail_fe(resizeControls.for_each([&](::llc::cid_t & idControl) -> ::llc::err_t {
		gui.Controls.Placement[idControl].Area.Size = {16, 16};
		gui.Controls.Placement[idControl].Area.Offset = {-2, -2};
		rtrn 0;
	}));
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_LEFT        )].Align = ::llc::ALIGN_CENTER_LEFT;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_TOP         )].Align = ::llc::ALIGN_CENTER_TOP;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_RIGHT       )].Align = ::llc::ALIGN_CENTER_RIGHT;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_BOTTOM      )].Align = ::llc::ALIGN_CENTER_BOTTOM;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_TOP_LEFT    )].Align = ::llc::ALIGN_TOP_LEFT;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_TOP_RIGHT   )].Align = ::llc::ALIGN_TOP_RIGHT;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_BOTTOM_LEFT )].Align = ::llc::ALIGN_BOTTOM_LEFT;
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_BOTTOM_RIGHT)].Align = ::llc::ALIGN_BOTTOM_RIGHT;
	cnst ::llc::cid_t idClose = ::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_CLOSE);
	gui.Controls.Placement[idClose].Area.Size = {heightTitleBar, heightTitleBar};
	gui.Controls.Placement[idClose].Align = ::llc::ALIGN_TOP_RIGHT;
	gui.Controls.Text[idClose].Text = "X";
	gui.Controls.Text[idClose].Align = ::llc::ALIGN_CENTER;
	gui.Controls.Placement[idClose].Area.Offset.y = (::llc::s1_t)-(heightTitleBar + 1);
	cnst ::llc::cid_t idTitle = ::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_TITLE);
	gui.Controls.Placement[idTitle].Area.Size.y = heightTitleBar;
	gui.Controls.Placement[idTitle].Area.Offset.y = (::llc::s1_t)-(heightTitleBar + 1);
	gui.Controls.Text[idTitle].Align = ::llc::ALIGN_CENTER;
	gui.Controls.Placement[idTitle].Area.Offset.x = heightTitleBar;
	gui.Controls.Placement[idTitle].Align = ::llc::ALIGN_TOP_RIGHT;
	gui.Controls.Constraints[idTitle].AttachSizeToControl.x = idTitle;
	gui.Controls.Constraints[idTitle].DockToControl = {-1, -1, idClose, -1};
	cnst ::llc::cid_t idTarget = ::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_TARGET);
	gui.Controls.Text[idTarget].Align = ::llc::ALIGN_CENTER_TOP;
	gui.Controls.Placement[idTarget].Border = {};
	gui.Controls.Placement[idTarget].Margin = {};
	gui.Controls.Placement[idTarget].Area.Size = targetSize.s1();
	gui.Controls.Draw[idTarget].ColorTheme = 60;
	gui.Controls.Constraints[idTarget].AttachSizeToControl = {idTarget, idTarget};
	cnst ::llc::rectcid locks[] =
		{ {idViewport, -1, -1, -1}, {-1, idViewport, -1, -1}, {-1, -1, idViewport, -1}, {-1, -1, -1, idViewport}
		, {idViewport, idViewport, -1, -1}, {-1, idViewport, idViewport, -1}, {idViewport, -1, -1, idViewport}, {-1, -1, idViewport, idViewport}
		, {idViewport, idViewport, idViewport, idViewport}
		};
	if_fail_fe((::llc::view<cnst ::llc::rectcid>{locks}).enumerate([&](::llc::u2_t i, cnst ::llc::rectcid & lock) -> ::llc::err_t {
		gui.Controls.Constraints[gui.Controls.Children[idViewport][i]].LockToControl = lock;
		rtrn 0;
	}));
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_TOP      )].Area.Offset.y = (::llc::s1_t)-(heightTitleBar + 4);
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_TOP_LEFT )].Area.Offset.y = (::llc::s1_t)-(heightTitleBar + 4);
	gui.Controls.Placement[::llc::viewportControl(gui, idViewport, ::llc::VIEWPORT_CONTROL_RESIZE_TOP_RIGHT)].Area.Offset.y = (::llc::s1_t)-(heightTitleBar + 4);
	gui.Controls.Constraints[idViewport].SizeMinMax.Min = viewport.Area.Size - gui.Controls.Placement[idTarget].Area.Size;
	rtrn idViewport;
}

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
	cnst ::llc::cid_t root = viewport.IdControl;
	cnst ::llc::rectcid locks[] = {
		{root, -1, -1, -1}, {-1, root, -1, -1}, {-1, -1, root, -1}, {-1, -1, -1, root},
		{root, root, -1, -1}, {-1, root, root, -1}, {root, -1, -1, root}, {-1, -1, root, root},
		{root, root, root, root}
	};
	if_fail_fe((::llc::view<cnst ::llc::rectcid>{locks}).enumerate([&](::llc::u2_t i, cnst ::llc::rectcid & lock) {
		gui.Controls.Constraints[viewport.IdControls[i]].LockToControl = lock;
		rtrn 0;
	}));
	viewport.UnfoldedSize = gui.Controls.Placement[root].Area.Size;
	gui.Controls.Constraints[root].SizeMinMax.Min = viewport.UnfoldedSize - gui.Controls.Placement[viewport.IdControls[VIEWPORT_CONTROL_TARGET]].Area.Size;
	//for(::llc::u2_t i = 0; i < 2; ++i)
	//	::llc::controlUpdateMetricsTopToDown(gui, viewport.IdControl, gui.LastSize, true);
	return 0;
}

namespace llc {
err_t viewportUpdate(SGUI & gui, cnst SInput & input, SViewport & viewport) {
	cnst cid_t idViewport = viewport.IdControl;
	if_true_vef(-1, controlInvalid(gui, idViewport), "Invalid viewport control: %i.", idViewport);
	if(controlHidden(gui, idViewport))
		rtrn 0;
	cnst cid_t idTitle = viewport.IdControls[VIEWPORT_CONTROL_TITLE];
	cnst cid_t idTarget = viewport.IdControls[VIEWPORT_CONTROL_TARGET];
	if_true_fe(controlInvalid(gui, idTitle) || controlInvalid(gui, idTarget));
	if(input.ButtonDown(0) && gui.Controls.IsPressed(idTitle))
		if_fail_fe(controlToFront(gui, idViewport));
	if(false == gui.Controls.IsHidden(idTarget)) {
		cnst n2s1_t size = gui.Controls.Placement[idViewport].Area.Size;
		SControlPlacement & client = gui.Controls.Placement[idTarget];
		if(size != viewport.UnfoldedSize) {
			client.Area.Size += size - viewport.UnfoldedSize;
			viewport.UnfoldedSize = size;
			if_fail_fe(controlMetricsInvalidate(gui, idViewport));
		}
		gui.Controls.Constraints[idViewport].SizeMinMax.Min = size - client.Area.Size;
	}
	rtrn 0;
}
}

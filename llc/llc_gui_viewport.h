#include "llc_gui.h"

#ifndef LLC_GUI_VIEWPORT_H_23627
#define LLC_GUI_VIEWPORT_H_23627

nmsp llc
{
#pragma pack(push, 1)
	GDEFINE_ENUM_TYPE(VIEWPORT_CONTROL, s0_t);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_LEFT, 0);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_TOP, 1);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_RIGHT, 2);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_BOTTOM, 3);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_TOP_LEFT, 4);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_TOP_RIGHT, 5);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_BOTTOM_LEFT, 6);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, RESIZE_BOTTOM_RIGHT, 7);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, TITLE, 8);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, CLOSE, 9);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, TARGET, 10);
	GDEFINE_ENUM_VALUE(VIEWPORT_CONTROL, COUNT, 11);

	GDEFINE_ENUM_TYPE(GUI_CONTROL_TYPE, s0_t);
	GDEFINE_ENUM_VALUE(GUI_CONTROL_TYPE, Viewport, 0);
	GDEFINE_ENUM_VALUE(GUI_CONTROL_TYPE, PaletteGrid, 1);
	GDEFINE_ENUM_VALUE(GUI_CONTROL_TYPE, ControlList, 2);
	GDEFINE_ENUM_VALUE(GUI_CONTROL_TYPE, COUNT, 3);
	stct SViewport {
		cid_t					IdControl			= (s2_t)-1;
		astcid<VIEWPORT_CONTROL_COUNT>	IdControls		= {};
		cid_t					IdDesktopElement	= (s2_t)-1;
		GUI_CONTROL_TYPE		ControlType			= (GUI_CONTROL_TYPE)-1;
		n2s1_t					UnfoldedSize		= {};
	};

	cid_t		viewportControl		(cnst SGUI & gui, cid_t idViewport, VIEWPORT_CONTROL control);
	cid_t		viewportCreate		(SGUI & gui, cid_t idParent = CID_INVALID);
	b8_t		viewportIsPressed	(cnst SGUI & gui, cnst SViewport & viewport)		nxpt;
	err_t		viewportActivate	(SGUI & gui, cid_t idParent, view<cnst SViewport> viewports, u0_t iViewport);
	err_t		viewportFold			(SGUI & gui, SViewport & viewport);
	err_t 		viewportInitialize	(SGUI & gui, SViewport & viewport);
	err_t		viewportUpdate		(SGUI & gui, cnst SInput & input, SViewport & viewport);
#pragma pack(pop)
}

#endif // LLC_GUI_VIEWPORT_H_23627

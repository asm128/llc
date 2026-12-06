#include "llc_gui.h"
#include "llc_virtual_keyboard.h"
#include "llc_event_input.h"

#ifndef LLC_GUI_INPUTBOX_H_23627
#define LLC_GUI_INPUTBOX_H_23627

nmsp llc
{
	err_t 		virtualKeyboardSetup	(SGUI & gui, SVirtualKeyboard & vk, u0_t rowWidth, vcu0_c & keys);
	err_t 		virtualKeyboardSetup437	(SGUI & gui, SVirtualKeyboard & vk);

	struct SInputBox {
		cid_t				IdRoot				= {};
		cid_t				IdText				= {};
		SVirtualKeyboard	VirtualKeyboard		= {};
		string				Text				= {};
		u2_t				Cursor				= 0;
		u2_t				MaxLength			= 16;
		b8_t				Editing				= false;

		inln	err_t		SetText				(SGUI & gui, vcst_t text) {
			Text				= text;
			Cursor				= Text.size();
			return controlTextSet(gui.Controls, IdText, vcst_t{Text});
		}
		err_t 				Edit				(SGUI & gui, b8_t editing) {
			Editing				= editing;
			gui.Controls.SetHidden(IdRoot, false == Editing);
			return one_if(Editing);
		}
#ifndef LLC_ATMEL		
		err_t 				Update				(SGUI & gui, cnst SVirtualKeyboard & virtualKeyboard, view<cnst pobj<SEventSystem>> frameEvents, vcid processableControls);
#endif // LLC_ATMEL
	};

	err_t 		inputBoxCreate		(SInputBox & inputBox, SGUI & gui, cid_t iParent = -1);
} // nmsp

#endif // LLC_GUI_INPUTBOX_H_23627

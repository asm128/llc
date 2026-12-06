#include "llc_enum.h"
#include "llc_gui_control_flag.h"
#include "llc_gui_keyboard.h"

#ifndef LLC_VIRTUAL_KEYBOARD_H_23627
#define LLC_VIRTUAL_KEYBOARD_H_23627

nmsp llc
{
	tydf SGUIKeyboardEvent SVirtualKeyboardEvent;

	struct SVirtualKeyboard {
		cid_t						IdRoot		= -1;
		acid						IdKeys		= {};
		au0_t						Keys		= {};

		apod<SVirtualKeyboardEvent>	Events		= {};
	};
	err_t 		virtualKeyboardHandleEvent	(cnst SVirtualKeyboard & vk, cid_t iControl, apod<SVirtualKeyboardEvent> & events);

	//stin	llc::err_t virtualKeyboardHandleEvent	(SVirtualKeyboard & vk, cid_t iControl) { return virtualKeyboardHandleEvent(vk, iControl, vk.Events); }
} // nmsp 

#endif // LLC_VIRTUAL_KEYBOARD_H_23627

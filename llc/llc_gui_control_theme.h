#include "llc_gui_control.h"
#include "llc_font.h"

#include "llc_ascii_color.h"

#ifndef LLC_GUI_CONTROL_THEME_H
#define LLC_GUI_CONTROL_THEME_H

nmsp llc
{
    stct SControlColors {
        papod<bgra>				Palette					= {};
        papod<SControlTheme>	ControlThemes			= {};

        asts1_t<GUI_CONTROL_PALETTE_COUNT>	DefaultColors			= {};

        apod<asttc<bgra, UI_CONTROL_AREA_COUNT>>
                                Palettes;
    };
	err_t	controlColorsDefault	(SControlColors & output);
	err_t	controlColorsDefault	(pobj<SControlColors> & output);
	err_t	controlFontsDefault		(apobj<SRasterFont> & output);
	err_t	controlColorsShade
		( asttc<bgra, UI_CONTROL_AREA_COUNT>	& output
		, view<cnst bgra>						base
		, u2_t shade
		, u2_t shades
		);
} // nmsp 

#endif //  LLC_GUI_CONTROL_THEME_H

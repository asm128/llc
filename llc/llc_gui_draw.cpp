#include "llc_gui.h"

#include "llc_grid_copy.h"
#include "llc_bitmap_target.h"
#include "llc_gui_text.h"
#include "llc_rect_align.h"
#include "llc_view_color.h"
#include "llc_raster_lh.h"

tplt<tpnm _tCoord, tpnm _tColor>
sttc ::llc::err_t drawRectangle(::llc::grid<_tColor> & target, cnst _tColor & color, cnst ::llc::rect2<_tCoord> & rectangle, cnst ::llc::rect2s2_t & clip) {
	cnst ::llc::rect2s2_t bounds = rectangle.s2().Intersection(clip).Intersection({{}, target.metrics().s2()});
	::llc::n2s2_t{1, bounds.Size.y}.for_each([&](cnst ::llc::n2s2_t & row) { target[bounds.Offset.y + row.y].fill(color, bounds.Offset.x, bounds.Offset.x + bounds.Size.x); });
	rtrn bounds.Size.Area();
}

tplt<tpnm _tCoord, tpnm _tColor>
sttc ::llc::err_t drawControlTriangle(::llc::grid<_tColor> & target, cnst _tColor & color, cnst ::llc::tri2<_tCoord> & triangle, cnst ::llc::rect2s2_t & clip) {
	rtrn ::llc::rasterTriangle(target.metrics(), triangle, [&](cnst ::llc::n2u2_t & cell) -> ::llc::err_t {
		if(!::llc::in_range(cell.s2(), clip))
			rtrn 0;
		target[cell] = color;
		rtrn 1;
	});
}

sttc	llc::err_t	controlTextDraw		(::llc::SGUI & gui, ::llc::s2_t iControl, ::llc::g8bgra & target, ::llc::b8_t bDisabled, cnst ::llc::rect2s2_t & clip)				{
    ::llc::SControlState		& controlState		= gui.Controls.States	[iControl];
    ::llc::SControlDraw			& controlDraw		= gui.Controls.Draw	[iControl];
    ::llc::bgra					colorFace			= {0xFF, 0x00, 0xFF, 0xFF};
	::llc::bgra					colorBack			= {};
    if(0 == gui.Controls.Draw[iControl].UseNewPalettes) {
        cnst ::llc::SControlTheme	& theme				= (*gui.Colors->ControlThemes)[(0 == controlDraw.ColorTheme) ? gui.ThemeDefault : controlDraw.ColorTheme - 1];
        cnst ::llc::astu2_t<::llc::UI_CONTROL_AREA_COUNT>	
                                    & colorCombo		= theme.ColorCombos
			[ bDisabled                 ? ::llc::GUI_CONTROL_PALETTE_DISABLED
			: controlState.IsDragging() ? ::llc::GUI_CONTROL_PALETTE_DRAGGING
			: controlState.IsPressed () ? ::llc::GUI_CONTROL_PALETTE_PRESSED
			: controlState.IsSelected() ? ::llc::GUI_CONTROL_PALETTE_SELECTED
			: controlState.IsHovered () ? ::llc::GUI_CONTROL_PALETTE_HOVER
			: ::llc::GUI_CONTROL_PALETTE_NORMAL
			];
        colorFace				= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_TEXT_FACE]];
		colorBack				= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_CLIENT]];
    }
    else {
        cnst ::llc::astatic<::llc::bgra, ::llc::UI_CONTROL_AREA_COUNT>	& colorCombo											=
            gui.Colors->Palettes[controlDraw.Palettes
				[::llc::paletteIndexFromState(bDisabled, controlState)]]
                ;
        colorFace				= colorCombo[::llc::UI_CONTROL_AREA_TEXT_FACE];
		colorBack				= colorCombo[::llc::UI_CONTROL_AREA_CLIENT];
    }

    ::llc::SControlArea		& controlMetrics	= gui.Controls.Area[iControl];
    ::llc::rect2s1_t				rectText			= controlMetrics.Text;
    if(controlState.IsPressed() || controlState.IsHovered()) { // shift text offset by one pixel to give the effect of being pushed.
        rectText.Offset			+= ::llc::n2s1_t{1, 1};
        rectText.Size			-= ::llc::n2s1_t{1, 1};
        if(rectText.Size.x < 0) rectText.Size.x = 0;
        if(rectText.Size.y < 0) rectText.Size.y = 0;
    } // This isn't done in updateMetrics() because the function is only executed for outdated metrics.
    // Changhing the state from idle to hover however doesn't cause the control metrics to become outdated (and in general it's pointless for other than the effect we're applying here).

    ::llc::SControlText			& controlText		= gui.Controls.Text		[iControl];
	cnst ::llc::apod<::llc::STextState> & textStates = gui.Controls.TextState[iControl];
    ::llc::apod<::llc::n2u1_t>	dstCoords;
    cnst ::llc::u2_t				iFont				= ::llc::in_range(controlText.FontSelected, (::llc::s1_t)0, (::llc::s1_t)gui.Fonts.size()) ? controlText.FontSelected : gui.SelectedFont;
    cnst ::llc::SRasterFont	& selectedFont		= *gui.Fonts[iFont];
	::llc::bgra colorSelectedFace = colorFace;
	::llc::bgra colorSelectedBack = {};
	if(0 == controlDraw.UseNewPalettes) {
		cnst ::llc::SControlTheme & theme = (*gui.Colors->ControlThemes)[(0 == controlDraw.ColorTheme) ? gui.ThemeDefault : controlDraw.ColorTheme - 1];
		cnst ::llc::astu2_t<::llc::UI_CONTROL_AREA_COUNT> & selectedColors = theme.ColorCombos[::llc::GUI_CONTROL_PALETTE_SELECTED];
		colorSelectedFace = (*gui.Colors->Palette)[selectedColors[::llc::UI_CONTROL_AREA_TEXT_FACE]];
		colorSelectedBack = (*gui.Colors->Palette)[selectedColors[::llc::UI_CONTROL_AREA_TEXT_BACKGROUND]];
	}
	else {
		cnst ::llc::astatic<::llc::bgra, ::llc::UI_CONTROL_AREA_COUNT> & selectedColors = gui.Colors->Palettes[controlDraw.Palettes[::llc::GUI_CONTROL_PALETTE_SELECTED]];
		colorSelectedFace = selectedColors[::llc::UI_CONTROL_AREA_TEXT_FACE];
		colorSelectedBack = selectedColors[::llc::UI_CONTROL_AREA_TEXT_BACKGROUND];
	}
	for(::llc::u2_t iCharacter = 0, countCharacter = ::llc::min(textStates.size(), controlText.Text.size()); iCharacter < countCharacter; ++iCharacter) {
		if(false == textStates[iCharacter].IsSelected() && false == textStates[iCharacter].IsSwapColors())
			continue;
		cnst ::llc::rect2s1_t characterRectangle = {{(::llc::s1_t)(rectText.Offset.x + selectedFont.CharSize.x * iCharacter), rectText.Offset.y}, selectedFont.CharSize.s1()};
		::drawRectangle(target, textStates[iCharacter].IsSwapColors() ? colorFace : colorSelectedBack, characterRectangle, clip);
	}
    if_fail_fe(llc::textLineRaster(target.metrics(), selectedFont.CharSize, rectText, selectedFont.Texture, controlText.Text, dstCoords));
	if_fail_fe(dstCoords.for_each([&](cnst ::llc::n2u1_t & dstCoord) {
		if(!::llc::in_range(dstCoord.s2(), clip))
			rtrn 0;
		cnst ::llc::s2_t characterOffsetX = (::llc::s2_t)dstCoord.x - rectText.Offset.x;
		cnst ::llc::u2_t iCharacter = 0 <= characterOffsetX && selectedFont.CharSize.x ? characterOffsetX / selectedFont.CharSize.x : controlText.Text.size();
		::llc::bgra colorGlyph = colorFace;
		if(iCharacter < textStates.size()) {
			if(textStates[iCharacter].IsSwapColors())
				colorGlyph = colorBack;
			else if(textStates[iCharacter].IsSelected())
				colorGlyph = colorSelectedFace;
		}
		target[dstCoord.y][dstCoord.x] = colorGlyph;
		rtrn 0;
	}));
    return 0;
}
sttc	llc::err_t	fillColorTableBorders3D			(cnst ::llc::SControlState & controlState, ::llc::view<::llc::bgra> & colors)					{
    double						bright;
    double						shaded;
    bright					= controlState.IsPressed() ? 0.4 : controlState.IsHovered() ? 0.8 : 1.2;
    shaded					= controlState.IsPressed() ? 1.5 : controlState.IsHovered() ? 1.2 : 0.8;
    ::llc::bgra					colorBackground											= colors[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_LEFT		]	= colorBackground * bright;
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_TOP		]	= colorBackground * bright;
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_RIGHT		]	= colorBackground * shaded;
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_BOTTOM	]	= colorBackground * shaded;
    return 0;					  
}
sttc	llc::err_t	fillColorTableNew				(::llc::SGUI & gui, ::llc::GUI_COLOR_MODE colorMode, cnst ::llc::SControlState & controlState, cnst ::llc::SControlDraw & controlDraw, bool disabled, ::llc::v8bgra & colors)					{
    cnst ::llc::astatic<::llc::bgra, ::llc::UI_CONTROL_AREA_COUNT>
                                & colorCombo					= gui.Colors->Palettes[controlDraw.Palettes[::llc::paletteIndexFromState(disabled, controlState)]];
    colors[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND	]	= colorCombo[::llc::UI_CONTROL_AREA_BACKGROUND	];
    colors[::llc::GUI_CONTROL_AREA_OLD_CLIENT		]	= colorCombo[::llc::UI_CONTROL_AREA_CLIENT		];
    if(colorMode == ::llc::GUI_COLOR_MODE_3D || colorMode == ::llc::GUI_COLOR_MODE_Default)
        return ::fillColorTableBorders3D(controlState, colors);

    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_LEFT	]	= colorCombo[::llc::UI_CONTROL_AREA_BORDER_LEFT	];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_TOP	]	= colorCombo[::llc::UI_CONTROL_AREA_BORDER_TOP	];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_RIGHT	]	= colorCombo[::llc::UI_CONTROL_AREA_BORDER_RIGHT	];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_BOTTOM]	= colorCombo[::llc::UI_CONTROL_AREA_BORDER_BOTTOM	];
    return 0;
}
sttc	llc::err_t	fillColorTableOld				(::llc::SGUI & gui, ::llc::GUI_COLOR_MODE colorMode, cnst ::llc::SControlState & controlState, cnst ::llc::SControlDraw & controlDraw, bool disabled, ::llc::v8bgra & colors)					{
    cnst ::llc::SControlTheme	& theme							= (*gui.Colors->ControlThemes)[(0 == controlDraw.ColorTheme) ? gui.ThemeDefault : controlDraw.ColorTheme - 1];
    cnst ::llc::astu2_t<::llc::UI_CONTROL_AREA_COUNT>	
                                & colorCombo					= theme.ColorCombos
		[ disabled                  ? ::llc::GUI_CONTROL_PALETTE_DISABLED
		: controlState.IsDragging() ? ::llc::GUI_CONTROL_PALETTE_DRAGGING
		: controlState.IsPressed () ? ::llc::GUI_CONTROL_PALETTE_PRESSED
		: controlState.IsSelected() ? ::llc::GUI_CONTROL_PALETTE_SELECTED
		: controlState.IsHovered () ? ::llc::GUI_CONTROL_PALETTE_HOVER
		: ::llc::GUI_CONTROL_PALETTE_NORMAL
		];
    colors[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND	]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_BACKGROUND	]];
    colors[::llc::GUI_CONTROL_AREA_OLD_CLIENT		]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_CLIENT		]];
    if(colorMode == ::llc::GUI_COLOR_MODE_3D || colorMode == ::llc::GUI_COLOR_MODE_Default)
        return ::fillColorTableBorders3D(controlState, colors);

    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_LEFT	]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_BORDER_LEFT	]];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_TOP	]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_BORDER_TOP	]];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_RIGHT	]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_BORDER_RIGHT	]];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_BOTTOM]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_BORDER_BOTTOM]];
    return 0;
}
sttc	llc::err_t	fillColorTable					(::llc::SGUI & gui, ::llc::cid_t iControl, bool disabled, ::llc::view<::llc::bgra> colors)					{
    cnst ::llc::SControlDraw	& draw							= gui.Controls.Draw		[iControl];
    cnst ::llc::SControlState	& state							= gui.Controls.States	[iControl];
    ::llc::GUI_COLOR_MODE		colorMode						= (::llc::GUI_COLOR_MODE)((draw.ColorMode == ::llc::GUI_COLOR_MODE_Default) ? gui.ColorModeDefault : draw.ColorMode);
    if_fail_fe((false == draw.UseNewPalettes) 
        ? fillColorTableOld(gui, colorMode, state, draw, disabled, colors) 
        : fillColorTableNew(gui, colorMode, state, draw, disabled, colors)
        );

    return 0;
}
llc::err_t	    llc::controlDraw				(SGUI & gui, cid_t iControl, g8bgra & target, cnst rect2s2_t & clip)					{
    bgra					colors[GUI_CONTROL_AREA_OLD_COUNT]	= {}; // -- Fill color table
    cnst bool					disabled						= controlDisabled(gui.Controls, iControl);
    cnst SControlArea	& controlMetrics				= gui.Controls.Area[iControl];
    cnst SControlDraw	& controlDraw					= gui.Controls.Draw  [iControl];
    {
        ::fillColorTable(gui, iControl, disabled, colors);

        for(u2_t iElement = 0; iElement < GUI_CONTROL_AREA_OLD_COUNT; ++iElement) {
            if( iElement == GUI_CONTROL_AREA_OLD_CLIENT
             || (controlDraw.NoBorder && iElement != GUI_CONTROL_AREA_OLD_BACKGROUND)
             || ((controlDraw.NoClient || !bit_true(gui.Controls.States[iControl].Mask, GUI_CONTROL_FLAG_DrawClient)) && iElement == GUI_CONTROL_AREA_OLD_BACKGROUND)
            )
                continue;
			::drawRectangle(target, colors[iElement], controlMetrics.Rectangles[iElement], clip);
        }
    }
    s2_t						colorIndices [8]				=
        { GUI_CONTROL_AREA_OLD_BORDER_TOP
        , GUI_CONTROL_AREA_OLD_BORDER_LEFT
        , GUI_CONTROL_AREA_OLD_BORDER_TOP
        , GUI_CONTROL_AREA_OLD_BORDER_RIGHT
        , GUI_CONTROL_AREA_OLD_BORDER_LEFT
        , GUI_CONTROL_AREA_OLD_BORDER_BOTTOM
        , GUI_CONTROL_AREA_OLD_BORDER_RIGHT
        , GUI_CONTROL_AREA_OLD_BORDER_BOTTOM
        };
    if(false == controlDraw.NoBorder && controlNCSpacing(gui.Controls.Placement[iControl]).Area()) {
        for(u2_t iTri = 0; iTri < 8; ++iTri)
			::drawControlTriangle(target, colors[colorIndices[iTri]], controlMetrics.Triangles[iTri], clip);
    }

    cnst SControlImage	& controlImage			= gui.Controls.Images[iControl];
    cnst g8bgra & image = gui.Controls.Views[iControl];
    if(image.metrics().x && image.metrics().y) {
        cnst SControlState	& controlState			= gui.Controls.States[iControl];
        //rect2<s2_t>	rectImage						=
        //	{ controlMetrics.Client.Global.Offset
        //	, controlMetrics.Client.Global.Size
        //		+ n2<s2_t>
        //			{ min(0, min(controlMetrics.Client.Global.Offset.x, controlMetrics.Client.Local.Offset.x))
        //			, min(0, min(controlMetrics.Client.Global.Offset.y, controlMetrics.Client.Local.Offset.y))
        //			}
        //	};
        rect2s1_t				rectImage				= {{}, image.metrics().s1()};
        realignRectangle(controlMetrics.Client.Global.Size, rectImage, rectImage, (ALIGN)controlImage.ImageAlign);
        rectImage.Offset		+= controlMetrics.Client.Global.Offset;
        if(controlState.IsHovered())
            rectImage.Offset		+= {1, 1};
		cnst rect2s1_t & client = controlMetrics.Client.Global.Intersection(clip.s1());
        if(0 == controlImage.ImageInvertY)
			grid_copy_blend(target, image, client, rectImage, controlImage.ImageOffset);
        else {
            prtbgra8d32			& imageTemp			= gui.Controls.Temp[iControl];
            img8bgra				& inverted			= imageTemp->Color;
            if_fail_fe(imageTemp->resize(image.metrics()));
            grid_mirror_y(inverted.View, image);
			grid_copy_blend(target, inverted.View, client, rectImage, controlImage.ImageOffset);
        }
    }

    if_true_e(failed(::controlTextDraw(gui, iControl, target, disabled, clip)));
    return 0;
}

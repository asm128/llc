#include "llc_gui.h"

#include "llc_grid_copy.h"
#include "llc_bitmap_target.h"
#include "llc_gui_text.h"
#include "llc_rect_align.h"
#include "llc_view_color.h"
#include "llc_raster_lh.h"

sttc	llc::err_t	controlTextDraw		(::llc::SGUI & gui, ::llc::s2_t iControl, ::llc::g8bgra & target, bool bDisabled)				{
    ::llc::SControlState		& controlState		= gui.Controls.States	[iControl];
    ::llc::SControlDraw			& controlDraw		= gui.Controls.Draw	[iControl];
    ::llc::bgra					colorFace			= {0xFF, 0x00, 0xFF, 0xFF};
    if(0 == gui.Controls.Draw[iControl].UseNewPalettes) {
        cnst ::llc::SControlTheme	& theme				= (*gui.Colors->ControlThemes)[(0 == controlDraw.ColorTheme) ? gui.ThemeDefault : controlDraw.ColorTheme - 1];
        cnst ::llc::astu2_t<::llc::UI_CONTROL_AREA_COUNT>	
                                    & colorCombo		= theme.ColorCombos
            [ bDisabled					? ::llc::GUI_CONTROL_PALETTE_DISABLED
            : controlState.IsDragging() ? ::llc::GUI_CONTROL_PALETTE_DRAGGING
            : controlState.IsPressed () ? ::llc::GUI_CONTROL_PALETTE_PRESSED
            : controlState.IsSelected() ? ::llc::GUI_CONTROL_PALETTE_SELECTED
            : controlState.IsHovered () ? ::llc::GUI_CONTROL_PALETTE_HOVER
            : ::llc::GUI_CONTROL_PALETTE_NORMAL
            ];
        colorFace				= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_TEXT_FACE]];
        //cnst ::llc::bgra			colorBack			= gui.Palette[colorCombo[::llc::UI_CONTROL_AREA_TEXT_BACKGROUND]];
    }
    else {
        cnst ::llc::astatic<::llc::bgra, ::llc::UI_CONTROL_AREA_COUNT>	& colorCombo											=
            gui.Colors->Palettes[controlDraw.Palettes
                [ bDisabled					? ::llc::GUI_CONTROL_PALETTE_DISABLED
                : controlState.IsDragging() ? ::llc::GUI_CONTROL_PALETTE_DRAGGING
                : controlState.IsPressed () ? ::llc::GUI_CONTROL_PALETTE_PRESSED
                : controlState.IsSelected() ? ::llc::GUI_CONTROL_PALETTE_SELECTED
                : controlState.IsHovered () ? ::llc::GUI_CONTROL_PALETTE_HOVER
                : ::llc::GUI_CONTROL_PALETTE_NORMAL
                ]]
                ;
        colorFace				= colorCombo[::llc::UI_CONTROL_AREA_TEXT_FACE];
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
    ::llc::apod<::llc::n2u1_t>	dstCoords;
    cnst ::llc::u2_t				iFont				= ::llc::in_range(controlText.FontSelected, (::llc::s1_t)0, (::llc::s1_t)gui.Fonts.size()) ? controlText.FontSelected : gui.SelectedFont;
    cnst ::llc::SRasterFont	& selectedFont		= *gui.Fonts[iFont];
    if_fail_fe(llc::textLineRaster(target.metrics(), selectedFont.CharSize, rectText, selectedFont.Texture, controlText.Text, dstCoords));
    for(::llc::u2_t iCoord = 0; iCoord < dstCoords.size(); ++iCoord) {
        cnst ::llc::n2u1_t			dstCoord			= dstCoords[iCoord];
        target[dstCoord.y][dstCoord.x]	= colorFace;
        //::llc::drawPixelLight(target, dstCoords[iCoord], colorFace, controlState.Pressed ? 0.75f : 0.5f, controlState.Pressed ? 1.0f : 0.95);
    }
    return 0;
}
sttc	::llc::GUI_CONTROL_PALETTE	paletteIndexFromState	(bool disabled, cnst ::llc::SControlState & controlState)					{
    return disabled					? ::llc::GUI_CONTROL_PALETTE_DISABLED
        : controlState.IsDragging() ? ::llc::GUI_CONTROL_PALETTE_DRAGGING
        : controlState.IsPressed () ? ::llc::GUI_CONTROL_PALETTE_PRESSED
        : controlState.IsSelected() ? ::llc::GUI_CONTROL_PALETTE_SELECTED
        : controlState.IsHovered () ? ::llc::GUI_CONTROL_PALETTE_HOVER
        : ::llc::GUI_CONTROL_PALETTE_NORMAL
        ;
}
sttc	llc::err_t	fillColorTableBorders3D			(cnst ::llc::SControlState & controlState, ::llc::view<::llc::bgra> & colors)					{
    double						bright;
    double						shaded;
    bright					= controlState.IsPressed() ? 0.4 : controlState.IsHovered() ? 0.8 : 1.2;
    shaded					= controlState.IsPressed() ? 1.5 : controlState.IsHovered() ? 1.2 : 0.8;
    ::llc::bgra					colorBackground											= colors[::llc::GUI_CONTROL_AREA_OLD_CLIENT];
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_LEFT		]	= colorBackground * bright;
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_TOP		]	= colorBackground * bright;
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_RIGHT		]	= colorBackground * shaded;
    colors[::llc::GUI_CONTROL_AREA_OLD_BORDER_BOTTOM	]	= colorBackground * shaded;
    return 0;					  
}
sttc	llc::err_t	fillColorTableNew				(::llc::SGUI & gui, ::llc::GUI_COLOR_MODE colorMode, cnst ::llc::SControlState & controlState, cnst ::llc::SControlDraw & controlDraw, bool disabled, ::llc::v8bgra & colors)					{
    cnst ::llc::astatic<::llc::bgra, ::llc::UI_CONTROL_AREA_COUNT>
                                & colorCombo					= gui.Colors->Palettes[controlDraw.Palettes[::paletteIndexFromState(disabled, controlState)]];
    //colors[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND	]	= colorCombo[::llc::UI_CONTROL_AREA_BACKGROUND	];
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
                                & colorCombo					= theme.ColorCombos[::paletteIndexFromState(disabled, controlState)];
    //colors[::llc::GUI_CONTROL_AREA_OLD_BACKGROUND	]	= (*gui.Colors->Palette)[colorCombo[::llc::UI_CONTROL_AREA_BACKGROUND	]];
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
llc::err_t	    llc::controlDraw				(SGUI & gui, cid_t iControl, g8bgra & target)					{
    bgra					colors[GUI_CONTROL_AREA_OLD_COUNT]	= {}; // -- Fill color table
    cnst bool					disabled						= controlDisabled(gui.Controls, iControl);
    cnst SControlArea	& controlMetrics				= gui.Controls.Area[iControl];
    cnst SControlDraw	& controlDraw					= gui.Controls.Draw  [iControl];
    {
        ::fillColorTable(gui, iControl, disabled, colors);

        for(u2_t iElement = 0; iElement < GUI_CONTROL_AREA_OLD_COUNT; ++iElement) {
            if( (controlDraw.NoBorder && iElement != GUI_CONTROL_AREA_OLD_CLIENT) // (iElement >= GUI_CONTROL_AREA_OLD_BORDER_LEFT || iElement <= GUI_CONTROL_AREA_OLD_BORDER_BOTTOM))
             || (controlDraw.NoClient && iElement == GUI_CONTROL_AREA_OLD_CLIENT) //(iElement == GUI_CONTROL_AREA_OLD_BACKGROUND || iElement == GUI_CONTROL_AREA_OLD_CLIENT))
            )
                continue;
            drawRectangle(target, controlMetrics.Rectangles[iElement], colors[iElement]);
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
            drawTriangle(target, colors[colorIndices[iTri]], controlMetrics.Triangles[iTri]);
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
        rectImage.Size.x		= min(rectImage.Limit().x, controlMetrics.Client.Global.Limit().x) - rectImage.Offset.x;
        rectImage.Size.y		= min(rectImage.Limit().y, controlMetrics.Client.Global.Limit().y) - rectImage.Offset.y;
        if(controlState.IsHovered())
            rectImage.Offset		+= {1, 1};
        if(0 == controlImage.ImageInvertY)
            grid_copy_blend(target, image, rectImage, controlImage.ImageOffset);
        else {
            prtbgra8d32			& imageTemp			= gui.Controls.Temp[iControl];
            img8bgra				& inverted			= imageTemp->Color;
            if_fail_fe(imageTemp->resize(image.metrics()));
            grid_mirror_y(inverted.View, image);
            grid_copy_blend(target, inverted.View, rectImage, controlImage.ImageOffset);
        }
    }

    if_true_e(failed(::controlTextDraw(gui, iControl, target, disabled)));
    return 0;
}

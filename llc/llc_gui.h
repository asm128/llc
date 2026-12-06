#include "llc_gui_control_table.h"
#include "llc_gui_control_theme.h"

#include "llc_input.h"

#ifndef LLC_GUI_H_23627
#define LLC_GUI_H_23627

nmsp llc
{
	stct SGUIZoom {
		n2f3_t				DPI					= {1.0, 1.0};
		minmaxf3_t			ZoomLimits			= {0.1, 10.0};
		f3_t				ZoomLevel			= 1.0;

		b8_t				oper==				(cnst SGUIZoom & other)		csnx	{
			return DPI			== other.DPI
				&& ZoomLevel	== other.ZoomLevel
				;
		}
		inln	b8_t		oper!=				(cnst SGUIZoom & other)		csnx	{ return !oper==(other); }
	};


	stct SGUI {
		n2f2_t				CursorPos			= {};
		SControlTable		Controls			= {};
		pobj<SControlColors>	Colors;
		// Font
		apobj<SRasterFont>	Fonts				= {};
		SGUIZoom			LastZoom			= {};
		SGUIZoom			Zoom				= {};
		u1_t				SelectedFont		= 7;
		u1_t				ThemeDefault		= ASCII_COLOR_Cyan * 16 + 8;
		GUI_COLOR_MODE		ColorModeDefault	= GUI_COLOR_MODE_3D;//GUI_COLOR_MODE_DEFAULT;
		b8_t				InputModeTouch		= true;
	};

	err_t				guiProcessInput					(SGUI & gui, cnst SInput & input, vpobj<SEventSystem> in_Events = {});
	err_t				guiUpdate						(SGUI & gui, n2u1_c & targetMetrics); //, vpobj<SEventSystem> in_Events = {});
	err_t				guiUpdateMetrics				(SGUI & gui, n2u1_c & targetSize, b8_t forceUpdate);
	err_t				guiSetupDefaults				(SGUI & gui);
	cid_t 				controlCreate					(SGUI & gui);
	cid_t				controlCreateChild				(SGUI & gui, cid_t iParent);
	err_t				controlDraw						(SGUI & gui, cid_t iControl, g8bgra & target, cnst rect2s2_t & clip);
	err_t				controlUpdateMetricsTopToDown	(SGUI & gui, cid_t iControl, cnst n2u1_t & targetSize, b8_t forceUpdate);
 	err_t				controlDrawHierarchy			(SGUI & gui, cid_t iControl, g8bgra target, cnst rect2s2_t & clip = {{}, {0x7FFFFFFF, 0x7FFFFFFF}});
	stin	err_t		guiDraw							(SGUI & gui, g8bgra target)	{
		rtrn gui.Controls.RootControls.for_each([&](cid_t iControl) -> err_t {
			if(false == controlInvalid(gui.Controls, iControl) && controlInvalid(gui.Controls, gui.Controls.States[iControl].Parent))
				if_true_e(failed(controlDrawHierarchy(gui, iControl, target)));
			rtrn 0;
		});
	}
	//err_t				controlUpdateMetrics			(SGUI & gui, s2_t iControl, cnst n2<u2_t> & targetSize);
	stin	cid_t 		controlCreate					(SGUI & gui, cnst FControlInitialize & funcInitialize) {
		cid_t				iControl;
		if_fail_fe(iControl = controlCreate(gui));
		if_true_block_log(error_printf, failed(funcInitialize
			( gui.Controls.States			[iControl]  
			, gui.Controls.TextState		[iControl]  
			, gui.Controls.Identifier		[iControl]
			, gui.Controls.Constraints		[iControl]  
			//, gui.Controls.Previous			[iControl]  
			, gui.Controls.Placement		[iControl]  
			, gui.Controls.Area				[iControl]  
			, gui.Controls.Draw				[iControl]  
			, gui.Controls.Text				[iControl]  
			, gui.Controls.Images			[iControl]  
			)), {
				controlDelete(gui.Controls, iControl);
				return -1;
			}
		);
		return iControl;
	}
	//stin	err_t		controlHidden					(cnst SGUI & gui, cid_t iControl)					{ rtrn controlHidden   (gui.Controls, iControl); }
	//stin	err_t		controlDisabled					(cnst SGUI & gui, cid_t iControl)					{ rtrn controlDisabled (gui.Controls, iControl); }
	//stin	err_t		controlInvalid					(cnst SGUI & gui, cid_t iControl)					{ rtrn controlInvalid  (gui.Controls, iControl); }
	//stin	cid_t		controlParent					(cnst SGUI & gui, cid_t iControl)					{ rtrn controlParent   (gui.Controls, iControl); }
	//stin	err_t		controlMetricsInvalidate		(SGUI & gui, cid_t iControl)						{ rtrn controlMetricsInvalidate (gui.Controls, iControl); }
	//stin	err_t		controlDelete					(SGUI & gui, cid_t iControl, b8_t recursive = true)	{ rtrn controlDelete   (gui.Controls, iControl, recursive); }
	//stin	err_t		controlSetParent				(SGUI & gui, cid_t iControl, cid_t	iParent)		{ rtrn controlSetParent(gui.Controls, iControl, iParent); }
	//stin	err_t		controlFontSet					(SGUI & gui, cid_t iControl, s1_t	iFont)			{ rtrn controlFontSet  (gui.Controls, iControl, iFont); }
	//stin	err_t		controlTextSet					(SGUI & gui, cid_t iControl, vcst_t	text)			{ rtrn controlTextSet  (gui.Controls, iControl, text); }
	//stin	err_t		controlToFront					(SGUI & gui, cid_t iControl)						{ rtrn controlToFront  (gui.Controls, iControl); }
	//stin	err_t		guiSelect						(SGUI & gui, cid_t controlToSelect)					{ rtrn controlSelect   (gui.Controls, controlToSelect); }
	//stin	err_t		guiDeselect						(SGUI & gui)										{ rtrn controlDeselect (gui.Controls); }
	//stin	err_t		guiGetProcessableControls		(cnst SGUI & gui, acid & controlIndices)														{ rtrn controlActions(gui.Controls, controlIndices)	; }		
	//stin	err_t		guiProcessControls				(cnst SGUI & gui, cnst function<err_t(cid_t iControl)> & funcOnAction)							{ rtrn controlHandle(gui.Controls, funcOnAction)	; }			
	//stin	err_t		guiProcessControls				(cnst SGUI & gui, vcid controlsToProcess, cnst function<err_t(cid_t iControl)> & funcOnAction)	{ rtrn controlHandle(gui.Controls, controlsToProcess, funcOnAction)	; }		

} // nmsp

#endif // LLC_GUI_H_23627

#include "llc_gui_control.h"

#ifndef LLC_GUI_CONTROL_TABLE_H
#define LLC_GUI_CONTROL_TABLE_H

nmsp llc
{
    struct SControlTable {
        apod<SControlState			>	States		    = {};
        aobj<apod<STextState>		>	TextState	    = {};
        apod<SControlPlacement		>	Placement	    = {};
        apod<SControlArea			>	Area		    = {};
        apod<SControlConstraints	>	Constraints	    = {};
        apod<SControlDraw			>	Draw		    = {};
        aobj<SControlText			>	Text		    = {};
        aobj<SControlImage			>	Images		    = {};
        aobj<acid					>	Children	    = {};
        //
        apobj<SEventSystem			>	EventQueue	    = {};

        inln	bool		SetHovered		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetHovered (iControl, EventQueue, value); }
        inln	bool		SetPressed		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetPressed (iControl, EventQueue, value); }
        inln	bool		SetHidden		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetHidden  (iControl, EventQueue, value); }
        inln	bool		SetFocused		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetFocused (iControl, EventQueue, value); }
        inln	bool		SetSelected		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetSelected(iControl, EventQueue, value); }
        inln	bool		SetDisabled		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetDisabled(iControl, EventQueue, value); }
        inln	bool		SetUpdated		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetUpdated (iControl, EventQueue, value); }
        inln	bool		SetAction		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetAction  (iControl, EventQueue, value); }
        inln	bool		SetDragging		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetDragging(iControl, EventQueue, value); }
        inln	bool		SetUnused		(cid_t iControl, bool value)	nxpt	{ return States[iControl].SetUnused  (iControl, EventQueue, value); }

        inln	bool		IsHovered		(cid_t iControl)		        csnx	{ return States[iControl].IsHovered  (); }
        inln	bool		IsPressed		(cid_t iControl)		        csnx	{ return States[iControl].IsPressed  (); }
        inln	bool		IsHidden		(cid_t iControl)		        csnx	{ return States[iControl].IsHidden   (); }
        inln	bool		IsFocused		(cid_t iControl)		        csnx	{ return States[iControl].IsFocused  (); }
        inln	bool		IsSelected		(cid_t iControl)		        csnx	{ return States[iControl].IsSelected (); }
        inln	bool		IsDisabled		(cid_t iControl)		        csnx	{ return States[iControl].IsDisabled (); }
        inln	bool		IsUpdated		(cid_t iControl)		        csnx	{ return States[iControl].IsUpdated  (); }
        inln	bool		IsAction		(cid_t iControl)		        csnx	{ return States[iControl].IsAction   (); }
        inln	bool		IsDragging		(cid_t iControl)		        csnx	{ return States[iControl].IsDragging (); }
        inln	bool		IsUnused		(cid_t iControl)		        csnx	{ return States[iControl].IsUnused   (); }
    };

	err_t			controlTableSave		(cnst SControlTable & controls, au0_t & output);
	err_t			controlTableLoad		(SControlTable & controls, vcu0_t & input);
	err_t			controlUpdateMetrics	(SControlTable & controls, cid_t iControl, n2u1_c & targetSize);

    err_t			controlInvalid			(cnst SControlTable & controls, cid_t iControl);
	err_t			controlDelete			(SControlTable & controls, cid_t iControl, bool recursive = true);
    cid_t		    controlCreate			(SControlTable & controls, vs1_t defaultColors);

	err_t			controlHidden		    	(cnst SControlTable & controls, cid_t iControl);
	err_t			controlDisabled	        	(cnst SControlTable & controls, cid_t iControl);
	err_t			controlInvalid		    	(cnst SControlTable & controls, cid_t iControl);
	err_t			controlActions		    	(cnst SControlTable & controls, acid & controlIndices);
	err_t			controlHandle		    	(cnst SControlTable & controls, cnst function<err_t(cid_t iControl)> & funcOnExecute);
	err_t			controlHandle		    	(cnst SControlTable & controls, vcid controlsToProcess, cnst function<err_t(cid_t iControl)> & funcOnExecute);
	err_t			controlDeselect		    	(SControlTable & controls);
	err_t			controlSelect		    	(SControlTable & controls, cid_t controlToSelect);
	err_t			controlDelete		    	(SControlTable & controls, cid_t iControl, bool recursive = true);
	err_t			controlSetParent	    	(SControlTable & controls, cid_t iControl, cid_t iParent);
	err_t			controlToFront		    	(SControlTable & controls, cid_t iControl);
	err_t			controlMetricsInvalidate	(SControlTable & controls, cid_t iControl);
	err_t			controlInstanceReset		(SControlTable & controls, cid_t iControl, vs1_t defaultColors);
	cid_t			controlCreate			(SControlTable & controls, vs1_t defaultColors);
	err_t			controlSetParent		(SControlTable & controls, cid_t iControl, cid_t iParent);
	err_t			controlToFront			(SControlTable & controls, cid_t iControl);
	err_t			controlTextSet			(SControlTable & controls, cid_t iControl, vcst_t text);
	err_t			controlFontSet			(SControlTable & controls, cid_t iControl, s1_t iFont);

} // nmsp

#endif  // LLC_CONTROL_TABLE_H

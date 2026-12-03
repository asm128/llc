#include "llc_gui.h"
#include "llc_minmax.h"

#ifndef LLC_GUI_SLIDER_H_23627
#define LLC_GUI_SLIDER_H_23627

namespace llc
{
	stct SSlider {
		::llc::cid_t		IdRoot		= ::llc::CID_INVALID;
		::llc::cid_t		IdThumb		= ::llc::CID_INVALID;
		::llc::minmaxs3_t	ValueLimits	= {0, 100};
		::llc::s3_t		ValueCurrent	= 0;
		::llc::s3_t		ValueStep	= 1;
		::llc::s3_t		ValuePage	= 10;
		bool			Vertical	= false;
		::llc::astsc_t<64>	ValueText	= {};
	};

	::llc::err_t	sliderCreate	(::llc::SSlider & slider, ::llc::SGUI & gui, ::llc::cid_t idParent, cnst ::llc::rect2s1_t & area, bool vertical, ::llc::s3_t value);
	::llc::err_t	sliderSetValue	(::llc::SSlider & slider, ::llc::SGUI & gui, ::llc::s3_t value);
	::llc::err_t	sliderUpdate	(::llc::SSlider & slider, ::llc::SGUI & gui, cnst ::llc::SInput & input, bool useWheel = true);
} // namespace llc

#endif // LLC_GUI_SLIDER_H_23627

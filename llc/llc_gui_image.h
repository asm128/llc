#include "llc_align.h"
#include "llc_n2.h"

#ifndef LLC_GUI_IMAGE_H_23627
#define LLC_GUI_IMAGE_H_23627

namespace llc
{
	struct SControlImage {
		n2s1_t		ImageOffset		= {};
		u0_t		ImageAlign		= ALIGN_CENTER;
		u0_t		ImageInvertX	: 1;
		u0_t		ImageInvertY	: 1;
		u0_t		Rotation		: 2;
	};
}

#endif // LLC_GUI_IMAGE_H_23627

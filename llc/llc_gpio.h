#include "llc_typeint.h"

#ifndef LLC_GPIO_H
#define LLC_GPIO_H

nmsp llc
{
	struct SPinOut {
		u1_t	I	= {};	// Pin/channel number for RX (In)
		u1_t	O	= {};	// Pin/channel number for TX (Out)
	};
} // nmsp 

#endif // LLC_GPIO_H

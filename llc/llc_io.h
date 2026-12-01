#include "llc_log.h"
#include "llc_cstring.h"

#ifdef LLC_ARDUINO
#	include <stdio.h>
#else
#	include <cstdio>
#endif

#ifndef LLC_IO_H_56847984984__
#define LLC_IO_H_56847984984__

nmsp llc
{
	stin llc::err_t fopen_s		(FILE** out_fp, sc_c* pFilename, sc_c* mode) {
		if_true_vef(-1, 0 == out_fp, "File pointer cannot be a null pointer. File name: %s.", pFilename);
#if defined(LLC_WINDOWS)
		return ::fopen_s(out_fp, pFilename, mode);
#else
		FILE						* fp		= fopen(pFilename, mode);
		return (0 == (*out_fp = fp)) ? -1:  0;
#endif
	}
} // nmsp

#endif // LLC_IO_H_56847984984__

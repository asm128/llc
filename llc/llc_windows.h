#include "llc_array.h"

#ifndef LLC_WINDOWS_H
#define LLC_WINDOWS_H

namespace llc
{
#ifdef LLC_WINDOWS
	apod<char>	getWindowsErrorAsString	(cnst ::llc::s2_t lastError); // Get the error message, if any.
	err_t		wcstombs				(apod<char> & output, cnst view<wchar_t> input);
	err_t		mbstowcs				(apod<wchar_t> & output, vcs0_t input);
#endif
} // namespace

#endif // LLC_WINDOWS_H
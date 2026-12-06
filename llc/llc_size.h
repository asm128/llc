#include "llc_typeint.h"

#ifndef LLC_SIZE_H_23627
#define LLC_SIZE_H_23627

namespace llc
{
	tplT 										sinx	::llc::u2_t	size		(cnst T & sized)										nxpt	{ return sized.size();							}
	tplt<tpnm _t, size_t _arraySize>					sinx	::llc::u2_t	size		(cnst _t (&/*staticArray*/)[_arraySize])				nxpt	{ return _arraySize;							}
	tplt<tpnm _t, size_t _arraySize>					sinx	::llc::u2_t	byte_count	(cnst _t (&/*staticArray*/)[_arraySize])				nxpt	{ return szof(_t) * (_arraySize);				}
}

#endif // LLC_SIZE_H_23627

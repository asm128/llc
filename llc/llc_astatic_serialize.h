#include "llc_array_static.h"

#include "llc_view_serialize.h"

#ifndef LLC_ASTATIC_SERIALIZE_H_23627
#define LLC_ASTATIC_SERIALIZE_H_23627

namespace llc
{
	tplt<tpnm _tPOD, u2_t N> 
	err_t			loadView					(vcu0_t & input, astatic<_tPOD, N> & output) { 
		view<cnst _tPOD>	readView					= {}; 
		u2_t					bytesRead					= 0;
		if_fail_fe(bytesRead = viewRead(readView, input)); 
		if_fail_fe(input.slice(input, bytesRead));
		memcpy(output.begin(), readView.begin(), min(readView.byte_count(), view<_tPOD>{output}.byte_count()));
		return 0;
	}
	tplt<tpnm T, u2_t N>
	err_t			load						(vcu0_t & input, astatic<T, N> & output) { rtrn loadView(input, output); }
} // namespace

#endif // LLC_ASTATIC_SERIALIZE_H_23627

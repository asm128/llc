#include "llc_datatype.h"
#include "llc_enum.h"
#include "llc_linear_map_pobj.h"

#ifndef LLC_ENGINE_SOUNDBUFFER_H_23_05_08
#define LLC_ENGINE_SOUNDBUFFER_H_23_05_08

namespace llc
{
	GDEFINE_ENUM_TYPE(SOUND_BUFFER_MODE, ::llc::u0_t);
	GDEFINE_ENUM_VALUE(SOUND_BUFFER_MODE, Loop				,   0);
	GDEFINE_ENUM_VALUE(SOUND_BUFFER_MODE, Discard			,   1);
	GDEFINE_ENUM_VALUE(SOUND_BUFFER_MODE, Bitfield			, 100);

#pragma pack(push, 1)
	struct SSoundBufferDescription {
		::llc::SDataTypeID							Format				= {};
		SOUND_BUFFER_MODE							Usage				= {};
	};
#pragma pack(pop)

	struct SSoundBuffer {
		SSoundBufferDescription						Desc			= {};
		::llc::au0_t									Data			= {};

		::llc::err_t								Save			(::llc::apod<::llc::u0_t> & output)	const	{ 
			if_fail_fe(llc::savePOD	(output, Desc));
			if_fail_fe(llc::saveView(output, Data));
			return 0; 
		}

		::llc::err_t								Load			(::llc::vcu0_t & input)	{ 
			if_fail_fe(llc::loadPOD (input, Desc));
			if_fail_fe(llc::loadView(input, Data));
			return 0;
		}
	};

	typedef	::llc::llc_linear_map_pobj<::llc::SSoundBuffer>	SSoundBufferManager;

} // namespace

#endif // LLC_ENGINE_SOUNDBUFFER_H_23_05_08

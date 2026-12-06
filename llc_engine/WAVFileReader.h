// Functions for loading WAV audio files. Copyright (c) Microsoft Corporation. Licensed under the MIT License.
// http://go.microsoft.com/fwlink/?LinkId=248929
// http://go.microsoft.com/fwlink/?LinkID=615561
#include "llc_array_ptr.h"
#include "llc_array.h"

#ifdef LLC_WINDOWS

#include <objbase.h>

#include <mmreg.h>

#ifndef WAVFILEREADER_H_23627
#define WAVFILEREADER_H_23627

namespace DirectX
{
	HRESULT					LoadWAVAudioInMemory	(::llc::vcu0_t wavData, _Outptr_ cnst WAVEFORMATEX* * wfx, ::llc::vcu0_t & audioView) nxpt;
	HRESULT					LoadWAVAudioFromFile	(::llc::vcst_t szFileName, ::llc::au0_t & wavData, cnst WAVEFORMATEX* * wfx, ::llc::vcu0_t & audioView) nxpt;
							
	stct WAVData {		
		cnst WAVEFORMATEX		* WaveFormat			= 0;
		::llc::vcu0_t				AudioView				= {};
		::llc::u2_t				LoopStart				= 0;
		::llc::u2_t				LoopLength				= 0;
		cnst ::llc::u2_t			* Seek					= 0;	// Note: XMA Seek data is Big-Endian
		::llc::u2_t				SeekCount				= 0;
	};						
							
	HRESULT					LoadWAVAudioInMemoryEx	(::llc::vcu0_t wavData, WAVData & result) nxpt;
	HRESULT					LoadWAVAudioFromFileEx	(::llc::vcst_t szFileName, ::llc::au0_t & wavData, WAVData & result) nxpt;
}

#endif // LLC_WINDOWS

#endif // WAVFILEREADER_H_02397492830
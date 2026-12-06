//--------------------------------------------------------------------------------------
// File: WaveBankReader.h
//
// Functions for loading audio data from Wave Banks
//
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.
//
// http://go.microsoft.com/fwlink/?LinkId=248929
// http://go.microsoft.com/fwlink/?LinkID=615561
//-------------------------------------------------------------------------------------
#include <objbase.h>
#include <mmreg.h>

#include <cstdint>
#include <memory>

#ifndef WAVEBANKREADER_H_23627
#define WAVEBANKREADER_H_23627

namespace DirectX
{
	LLC_USING_TYPEINT();

	class WaveBankReader {
		class WaveBankReaderImpl;	// Private implementation.
		std::unique_ptr<WaveBankReaderImpl>	pImpl;
	public:
								WaveBankReader		()						nxpt(false);
								WaveBankReader		(WaveBankReader&&)		= default;
								WaveBankReader		(WaveBankReader cnst&) = delete;

		WaveBankReader&			operator=			(WaveBankReader&&)		= default;
		WaveBankReader&			operator=			(WaveBankReader cnst&)	= delete;

		HRESULT					Open				(_In_z_ cnst wchar_t * szFileName)	nxpt;
		uint32_t				Find				(_In_z_ cnst sc_t * name)			cnst;

		bool					IsPrepared			()	nxpt;
		void					WaitOnPrepare		()	nxpt;

		bool					HasNames			()	csnx;
		bool					IsStreamingBank		()	csnx;
		cnst sc_t*				BankName			()	csnx;
		uint32_t				Count				()	csnx;
		uint32_t				BankAudioSize		()	csnx;
		HANDLE					GetAsyncHandle		()	csnx;
		uint32_t				GetWaveAlignment	()	csnx;
		HRESULT					GetFormat			(_In_ uint32_t index, _Out_writes_bytes_(maxsize) WAVEFORMATEX * pFormat, _In_ size_t maxsize)			csnx;
		HRESULT					GetWaveData			(_In_ uint32_t index, _Outptr_ cnst uint8_t* * pData, _Out_ uint32_t & dataSize)						csnx;
		HRESULT					GetSeekTable		(_In_ uint32_t index, _Out_ cnst uint32_t* * pData, _Out_ uint32_t & dataCount, _Out_ uint32_t & tag)	csnx;

		stct Metadata {
			uint32_t				Duration;
			uint32_t				LoopStart;
			uint32_t				LoopLength;
			uint32_t				OffsetBytes;
			uint32_t				LengthBytes;
		};
		HRESULT					GetMetadata			(_In_ uint32_t index, _Out_ Metadata & metadata)	csnx;
	};
}

#endif // WAVEBANKREADER_H_0924289
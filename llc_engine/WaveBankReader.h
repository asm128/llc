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
		::llc::u2_t				Find				(_In_z_ cnst sc_t * name)			cnst;

		bool					IsPrepared			()	nxpt;
		void					WaitOnPrepare		()	nxpt;

		bool					HasNames			()	csnx;
		bool					IsStreamingBank		()	csnx;
		cnst sc_t*				BankName			()	csnx;
		::llc::u2_t				Count				()	csnx;
		::llc::u2_t				BankAudioSize		()	csnx;
		HANDLE					GetAsyncHandle		()	csnx;
		::llc::u2_t				GetWaveAlignment	()	csnx;
		HRESULT					GetFormat			(_In_ ::llc::u2_t index, _Out_writes_bytes_(maxsize) WAVEFORMATEX * pFormat, _In_ size_t maxsize)			csnx;
		HRESULT					GetWaveData			(_In_ ::llc::u2_t index, _Outptr_ cnst ::llc::u0_t* * pData, _Out_ ::llc::u2_t & dataSize)						csnx;
		HRESULT					GetSeekTable		(_In_ ::llc::u2_t index, _Out_ cnst ::llc::u2_t* * pData, _Out_ ::llc::u2_t & dataCount, _Out_ ::llc::u2_t & tag)	csnx;

		stct Metadata {
			::llc::u2_t				Duration;
			::llc::u2_t				LoopStart;
			::llc::u2_t				LoopLength;
			::llc::u2_t				OffsetBytes;
			::llc::u2_t				LengthBytes;
		};
		HRESULT					GetMetadata			(_In_ ::llc::u2_t index, _Out_ Metadata & metadata)	csnx;
	};
}

#endif // WAVEBANKREADER_H_0924289
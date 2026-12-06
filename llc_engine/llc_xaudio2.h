#include "llc_complus.h"

#ifdef LLC_WINDOWS

#include "llc_n3.h"
#include "llc_array_ptr.h"

#define WIN32_LEAN_AND_MEAN
#include "XAudio2Versions.h"

#include <wrl/client.h>

#ifndef USING_XAUDIO2_7_DIRECTX
#	pragma comment(lib,"runtimeobject.lib")
#	include <Windows.Devices.Enumeration.h>
#	include <wrl.h>
#	include <ppltasks.h>
#endif

#ifdef USING_XAUDIO2_REDIST
#	include <mmdeviceapi.h>
#	include <Functiondiscoverykeys_devpkey.h>
#endif

#ifndef LLC_XAUDIO2_H_23627
#define LLC_XAUDIO2_H_23627

namespace llc
{
	stxp ::llc::u0_t		INPUTCHANNELS	= 1;// number of source channels
	stxp ::llc::u0_t		OUTPUTCHANNELS	= 8;// maximum number of destination channels supported in this sample
	stxp ::llc::u0_t		NUM_PRESETS		= 30;

	// Constants to define our world space
	stxp int32_t		XMIN			= -10;
	stxp int32_t		XMAX			= 10;
	stxp int32_t		ZMIN			= -10;
	stxp int32_t		ZMAX			= 10;

	struct AudioDevice {
		std::wstring	Id;
		std::wstring	Description;
	};

	struct SSoundState {
		::llc::pobj<::llc::au0_t>	WaveData;
		IXAudio2SourceVoice		* SourceVoice			= 0;

		X3DAUDIO_EMITTER		Emitter					= {};
		X3DAUDIO_CONE			EmitterCone				= {};
		::llc::n3f2_t			EmitterPos				= {};
		float					EmitterAzimuths			[INPUTCHANNELS]                     = {};
		float					MatrixCoefficients		[INPUTCHANNELS * OUTPUTCHANNELS]    = {};

		::llc::u2_t				ChannelMask				= 0;
		::llc::u2_t				nChannels				= 0;
		X3DAUDIO_DSP_SETTINGS	dspSettings				= {};
		bool					Playing					= false;

		HRESULT					PrepareAudio			(::llc::vcst_t wavname, IXAudio2 * pXAudio2, IXAudio2MasteringVoice * pMasterVoice, IXAudio2SubmixVoice * pSubmixVoice);
	};

	// Struct to hold audio game state
	struct AUDIO_STATE {
		bool					bInitialized			= false;

		// XAudio2
#ifdef USING_XAUDIO2_7_DIRECTX
		HMODULE					mXAudioDLL;
#endif
		::llc::pcom<IXAudio2>	XAudio2					= {};

		IXAudio2MasteringVoice	* pMasterVoice			= 0;
		IXAudio2SubmixVoice		* pSubmixVoice			= 0;

		::llc::pcom<IUnknown>	pVolumeLimiter;
		::llc::pcom<IUnknown>	pReverbEffect;
		// 3D
		X3DAUDIO_HANDLE			x3DInstance				= {};
		int						nFrameToApply3DAudio	= 0;

		::llc::apod<::llc::u0_t>	WaveData;
		IXAudio2SourceVoice		* SourceVoice			= 0;


		::llc::u2_t				ChannelMask				= 0;
		::llc::u2_t				nChannels				= 0;
		X3DAUDIO_DSP_SETTINGS	dspSettings				= {};

		X3DAUDIO_LISTENER		listener				= {};
		X3DAUDIO_EMITTER		emitter					= {};
		X3DAUDIO_CONE			emitterCone				= {};

		::llc::n3f2_t			vListenerPos			= {};
		::llc::n3f2_t			vEmitterPos				= {};
		float					fListenerAngle			= (float)(::llc::math_pi_2 * .5);
		bool					fUseListenerCone		= true;
		bool					fUseInnerRadius			= true;
		bool					fUseRedirectToLFE		= 0;
		bool					Playing					= false;
		float					FrequencyRatio			= 1.0f;
#ifdef USING_XAUDIO2_7_DIRECTX
		::llc::u2_t				SampleRateOriginal		= 0;
		::llc::u2_t				SampleRateCurrent		= 0;
#endif

		FLOAT32					emitterAzimuths			[INPUTCHANNELS]                     = {};
		FLOAT32					matrixCoefficients		[INPUTCHANNELS * OUTPUTCHANNELS]    = {};


		::llc::err_t			InitAudio				();
		::llc::err_t			PrepareAudio			(::llc::vcst_t wavname);
		::llc::err_t			UpdateAudio				(double fElapsedTime);
		::llc::err_t			SetReverb				(int nReverb);
		::llc::err_t			PauseAudio				(bool resume);
		::llc::err_t			CleanupAudio			();

		::llc::err_t			PlayWave				(::llc::vcst_t wavname);
	};
} // namespace
#endif // LLC_XAUDIO2_H_23627


#endif // LLC_WINDOWS
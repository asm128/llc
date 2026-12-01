#include "llc_input.h"
#include "llc_event_input.h"
#include "llc_event_screen.h"

#include "llc_array_static.h"
#include "llc_ptr_obj.h"
#include "llc_image.h"
#include "llc_rect.h"
#include "llc_grid_color.h"
#include "llc_string.h"
#include "llc_color_type.h"

#if defined(LLC_WINDOWS)
#	include <Windows.h>
#elif defined(LLC_XCB)
#	include <xcb/xcb.h>
#	include <xkbcommon/xkbcommon.h>
#	include <xkbcommon/xkbcommon-compose.h>
#elif defined(LLC_FRAMEBUFFER)
#	include <linux/fb.h>
#	include <linux/input.h>
#	include <xkbcommon/xkbcommon.h>
#endif

#ifndef LLC_WINDOW_H_23627
#define LLC_WINDOW_H_23627

namespace llc
{

	struct SWindowPlatformDetail {
#if defined(LLC_WINDOWS)
		tydf	bgra				TOSWindowNativeTexel;
		stxp	astatic<WCHAR, 256>	DefaultRootWindowClassName	= {L"LLC_WINDOW"};

		::HWND						WindowHandle				= {};
		::WNDCLASSEXW				WindowClass					= {sizeof(::WNDCLASSEXW), CS_DBLCLKS, 0, 0, 0, 0, 0, 0, 0, 0, DefaultRootWindowClassName.begin(), 0};
		u2_t						BitmapInfoSize				= 0;
		::BITMAPINFO				BitmapInfo					= {sizeof(::BITMAPINFO)};
		::HDC						IntermediateDeviceContext	= 0;    // <- note, we're creating, so it needs to be destroyed
		::HBITMAP					IntermediateBitmap			= 0;
		view<TOSWindowNativeTexel>	PixelBits					= {};
		u1_t						PendingHighSurrogate		= {};

									~SWindowPlatformDetail		()	{
			if(IntermediateBitmap			) ::DeleteObject	(IntermediateBitmap			);
			if(IntermediateDeviceContext	) ::DeleteDC		(IntermediateDeviceContext	);
			if(WindowHandle					) ::DestroyWindow	(WindowHandle);
		}
#elif defined(LLC_XCB)
		tydf	bgra				TOSWindowNativeTexel;
		xcb_connection_t			* Connection				= {};
		xcb_gcontext_t				GC							= {};
		xcb_drawable_t				IdDrawable					= {};
		xcb_drawable_t				IdDrawableBackPixmap		= {};
		xcb_atom_t					WMDelete					= {};
		::xkb_context				* XKBContext				= {};
		::xkb_keymap					* XKBKeymap				= {};
		::xkb_state					* XKBState					= {};
		::xkb_compose_table			* XKBComposeTable			= {};
		::xkb_compose_state			* XKBComposeState			= {};
		s2_t							XKBDeviceId				= -1;

									~SWindowPlatformDetail		()	{
			if(Connection && GC) {
				xcb_free_gc(Connection, GC);
				info_printf("%s.", "Window graphics context freed");
			}
		}
#elif defined(LLC_FRAMEBUFFER)
		tydf	bgra						TOSWindowNativeTexel;
		stxp	u2_c						InputDeviceLimit			= 32;
		stxp	u2_c						KeyboardLayoutCount		= 3;

		int							Framebuffer				= -1;
		u0_t						* FramebufferMemory		= {};
		size_t						FramebufferBytes			= {};
		::fb_var_screeninfo			FramebufferVariable		= {};
		::fb_fix_screeninfo			FramebufferFixed			= {};
		COLOR_TYPE					FramebufferSourceFormat		= COLOR_TYPE_BGRA;
		u2_t						FramebufferPixelBytes		= {};
		b8_t						FramebufferNativeCopy		= {};
		color_bgra<u2_t>				FramebufferChannelMaximum	= {};
		astatic<int, InputDeviceLimit>	InputDevices				= {};
		u2_t						InputDeviceCount			= {};
		::xkb_context				* XKBContext				= {};
		::xkb_keymap					* XKBKeymaps[KeyboardLayoutCount]	= {};
		::xkb_state					* XKBStates [KeyboardLayoutCount]	= {};
		u2_t						XKBActiveLayout			= {};
		s2_t						PointerX					= {};
		s2_t						PointerY					= {};
		b8_t						ControlDown				= {};
		b8_t						AltDown					= {};
		b8_t						LayoutSwitchHeld			= {};
#endif // LLC_WINDOWS
	};

	struct SWindow {
		typedef	bgra					TTexel;
		typedef	rt<TTexel, uint32_t>	TOffscreen;

		SWindowPlatformDetail			PlatformDetail			= {};
		apobj<SEventSystem>				EventQueue				= {};
		pobj<TOffscreen>				BackBuffer				= {};
		pobj<SInput>					Input					= {};
		string							ScreenshotFile		= {};
		n2u1_t							PreviousSize			= {};
		n2u1_t							Size					= {320, 200};
		rectu1_t						WindowedWindowRect		= {0, 0, 320, 200};
		bool							Resized					: 1;
		bool							Repaint					: 1;
		bool							NoDraw					: 1;
		bool							MinOrMaxed				: 1;
		bool							Closed					: 1;
		bool							FullScreen				: 1;
	};

	err_t						windowPresentTarget		(SWindow & windowInstance, const g8bgra & targetToPresent);
#if defined(LLC_FRAMEBUFFER)
	err_t						windowSetFramebufferFormat(SWindow & windowInstance, COLOR_TYPE sourceFormat);
#endif
	err_t						windowSaveFramebuffer	(SWindow & windowInstance);
	err_t						windowScreenshotHotkey	(SWindow & windowInstance, vcst_t programName, vcst_t screenshotDirectory);
	err_t						windowUpdate			(SWindow & windowInstance);
	err_t						windowUpdateTick		(SWindow & windowInstance);
	err_t						fullScreenExit			(SWindow & windowInstance);
	err_t						fullScreenEnter			(SWindow & windowInstance);

	stin err_t					fullScreenToggle		(SWindow & windowInstance) { 
		return windowInstance.FullScreen ? fullScreenExit(windowInstance) : fullScreenEnter(windowInstance); 
	}

} // namespace

#endif // LLC_WINDOW_H_23627

#ifndef LLC_ATMEL

// Tip: Best viewed with zoom level at 81%.
// Tip: Hold Left ALT + SHIFT while tapping or holding the arrow keys in order to select multiple columns and write on them at once.
//		Also useful for copy & paste operations in which you need to copy a bunch of variable or function names and you can't afford the time of copying them one by one.
#include "llc_framework.h"
//#include "llc_safe.h"
#include "llc_apod_serialize.h"

#if defined(LLC_WINDOWS)
#	include <Windows.h>
#	include <ShellScalingApi.h>	// for GetDpiForMonitor()
#	include <joystickapi.h>
#	include <xinput.h>
#	pragma warning(disable: 4995)
#elif defined(LLC_XCB)
#	include <xkbcommon/xkbcommon-x11.h>
#	include <locale.h>
#elif defined(LLC_FRAMEBUFFER)
#	include "llc_file.h"
#	include "llc_string_compose.h"
#	include <fcntl.h>
#	include <sys/ioctl.h>
#	include <sys/mman.h>
#	include <unistd.h>
#endif

using ::llc::sc_t;

sttc	::llc::err_t	updateDPI									(::llc::SFramework & framework)													{
#if defined(LLC_WINDOWS)
	if(0 != framework.RootWindow.PlatformDetail.WindowHandle) {
		RECT			rcWindow									= {};
		::GetWindowRect(framework.RootWindow.PlatformDetail.WindowHandle, &rcWindow);
		POINT			point										= {rcWindow.left + 8, rcWindow.top};
		::llc::n2<uint32_t>																	dpi											= {96, 96};
#define LLC_WINDOWS7_COMPAT
#if defined(LLC_WINDOWS7_COMPAT)
		cnst ::llc::n2f3_t dpiScale = {dpi.x / 96.0, dpi.y / 96.0};
		if(framework.PlatformDetail.DPI != dpiScale) {
			framework.PlatformDetail.DPI = dpiScale;
			if(false == framework.Settings.GUIZoom)
				framework.GUI->Zoom.DPI = dpiScale;
		}
#else
		HMONITOR				hMonitor									= ::MonitorFromPoint(point, MONITOR_DEFAULTTONEAREST);
		HRESULT			hr											= ::GetDpiForMonitor(hMonitor, MDT_EFFECTIVE_DPI, &dpi.x, &dpi.y);
		cnst ::llc::n2f3_t dpiScale = {dpi.x / 96.0, dpi.y / 96.0};
		if(0 == hr && framework.PlatformDetail.DPI != dpiScale) {
			framework.PlatformDetail.DPI = dpiScale;
			if(false == framework.Settings.GUIZoom)
				framework.GUI->Zoom.DPI = dpiScale;
		}
#endif
	}
#endif
	return 0;
}
sttc ::llc::err_t frameworkScaleControlsSetup(::llc::SFramework & framework, ::llc::SGUI & gui) {
	if(false == ::llc::controlInvalid(gui, framework.SliderZoom.IdRoot) && false == ::llc::controlInvalid(gui, framework.SliderDPI.IdRoot))
		rtrn 0;

	framework.SliderZoom = {};
	framework.SliderZoom.ValueLimits = {75, 200};
	if_fail_fe(::llc::sliderCreate(framework.SliderZoom, gui, ::llc::CID_INVALID, {{20, 16}, {200, 28}}, false, (::llc::s3_t)(gui.Zoom.ZoomLevel * 100)));
	gui.Controls.Draw[framework.SliderZoom.IdRoot ].UseNewPalettes = true;
	gui.Controls.Draw[framework.SliderZoom.IdThumb].UseNewPalettes = true;
	gui.Controls.Placement[framework.SliderZoom.IdRoot].Align = ::llc::ALIGN_BOTTOM_RIGHT;
	if_fail_fe(::llc::controlTextSet(gui, framework.SliderZoom.IdRoot, "ZOOM %"));
	if_fail_fe(::llc::controlMetricsInvalidate(gui, framework.SliderZoom.IdRoot));

	framework.SliderDPI = {};
	framework.SliderDPI.ValueLimits = framework.SliderZoom.ValueLimits;
	if_fail_fe(::llc::sliderCreate(framework.SliderDPI, gui, ::llc::CID_INVALID, {{230, 16}, {200, 28}}, false, 100));
	gui.Controls.Draw[framework.SliderDPI.IdRoot ].UseNewPalettes = true;
	gui.Controls.Draw[framework.SliderDPI.IdThumb].UseNewPalettes = true;
	gui.Controls.Placement[framework.SliderDPI.IdRoot].Align = ::llc::ALIGN_BOTTOM_RIGHT;
	if_fail_fe(::llc::controlTextSet(gui, framework.SliderDPI.IdRoot, "DPI %"));
	rtrn ::llc::controlMetricsInvalidate(gui, framework.SliderDPI.IdRoot);
}

sttc ::llc::err_t frameworkScaleControlsUpdate(::llc::SFramework & framework, ::llc::SGUI & gui, cnst ::llc::SInput & input) {
	if(false == framework.Settings.GUIZoom) {
		gui.Zoom.DPI = framework.PlatformDetail.DPI;
		if(false == ::llc::controlInvalid(gui, framework.SliderZoom.IdRoot))
			gui.Controls.SetHidden(framework.SliderZoom.IdRoot, true);
		if(false == ::llc::controlInvalid(gui, framework.SliderDPI.IdRoot))
			gui.Controls.SetHidden(framework.SliderDPI.IdRoot, true);
		rtrn 0;
	}
	if_fail_fe(::frameworkScaleControlsSetup(framework, gui));
	gui.Controls.SetHidden(framework.SliderZoom.IdRoot, false);
	gui.Controls.SetHidden(framework.SliderDPI.IdRoot, false);

	cnst ::llc::s3_t zoomPercent = (::llc::s3_t)(gui.Zoom.ZoomLevel * 100);
	if(zoomPercent != framework.SliderZoom.ValueCurrent)
		if_fail_fe(::llc::sliderSetValue(framework.SliderZoom, gui, zoomPercent));
	cnst bool controlDown = input.KeyboardCurrent.KeyState[::llc::SYSTEM_KEY_Control];
	if_fail_fe(::llc::sliderUpdate(framework.SliderZoom, gui, input, controlDown));
	if_fail_fe(::llc::sliderUpdate(framework.SliderDPI, gui, input, controlDown));

	cnst bool zoomActive = gui.Controls.IsFocused(framework.SliderZoom.IdRoot) || gui.Controls.IsFocused(framework.SliderZoom.IdThumb) || gui.Controls.IsHovered(framework.SliderZoom.IdRoot) || gui.Controls.IsHovered(framework.SliderZoom.IdThumb);
	cnst bool dpiActive = gui.Controls.IsFocused(framework.SliderDPI.IdRoot) || gui.Controls.IsFocused(framework.SliderDPI.IdThumb) || gui.Controls.IsHovered(framework.SliderDPI.IdRoot) || gui.Controls.IsHovered(framework.SliderDPI.IdThumb);
	if(controlDown && input.MouseCurrent.Deltas.z && false == zoomActive && false == dpiActive)
		if_fail_fe(::llc::sliderSetValue(framework.SliderZoom, gui, framework.SliderZoom.ValueCurrent + (input.MouseCurrent.Deltas.z > 0 ? framework.SliderZoom.ValueStep : -framework.SliderZoom.ValueStep)));

	gui.Zoom.ZoomLevel = framework.SliderZoom.ValueCurrent * .01;
	gui.Zoom.DPI = framework.PlatformDetail.DPI * (framework.SliderDPI.ValueCurrent * .01);
	rtrn 0;
}
::llc::err_t			llc::updateFramework						(::llc::SFramework& framework)													{
	if(0 == framework.GUI.get_ref())
		framework.GUI.create();
	::llc::SWindow				& mainWindow								= framework.RootWindow;
	::llc::SInput				& input										= *mainWindow.Input;
	input.KeyboardPrevious	= input.KeyboardCurrent;
	input.MousePrevious		= input.MouseCurrent;
	input.MouseCurrent.Deltas	= {};
	for(uint32_t iJoy = 0; iJoy < input.JoystickCurrent.size(); ++iJoy) {
		input.JoystickCurrent[iJoy].Deltas	= {};
		//XINPUT_STATE xistate = {};
		//HRESULT err = XInputGetState(iJoy, &xistate);
		//if(0 == err) {
		//	if(xistate.Gamepad.sThumbLX) { 
		//		input.JoystickCurrent[iJoy].Deltas.x = xistate.Gamepad.sThumbLX; }
		//	if(xistate.Gamepad.sThumbLY) { 
		//		input.JoystickCurrent[iJoy].Deltas.y = xistate.Gamepad.sThumbLY; }
		//	if(xistate.Gamepad.sThumbRX) { 
		//		input.JoystickCurrent[iJoy].Deltas.x = xistate.Gamepad.sThumbRX; }
		//	if(xistate.Gamepad.sThumbRX) { 
		//		input.JoystickCurrent[iJoy].Deltas.y = xistate.Gamepad.sThumbRX; }
		//}
	}

	::llc::SFrameInfo							& frameInfo									= framework.FrameInfo;
	::llc::STimer								& timer										= framework.Timer;
	timer		.Frame();
	frameInfo	.Frame(::llc::min(timer.LastTimeMicroseconds, (uint64_t)200000));
	::llc::err_t				updateResult		= ::llc::windowUpdate(mainWindow);
	if_true_fe(llc::failed(updateResult));
	if_true_vi(1, mainWindow.Closed);
	if_true_vi(1, 1 == updateResult);
	::llc::pobj<::llc::SWindow::TOffscreen>	offscreen	= framework.RootWindow.BackBuffer;
#if defined(LLC_WINDOWS)
	if(mainWindow.PlatformDetail.WindowHandle) {
#endif
		if(offscreen && offscreen->Color.Texels.size())
			if_true_e(llc::failed(::llc::windowPresentTarget(mainWindow, offscreen->Color.View)));
#if defined(LLC_WINDOWS)
	}
#endif
	::llc::SGUI						& gui				= *framework.GUI;
	{
		::std::lock_guard				lock										(framework.LockGUI);
		::llc::guiProcessInput(gui, *mainWindow.Input, mainWindow.EventQueue);
	}

	if_fail_fe(::updateDPI(framework));
	if_fail_fe(::frameworkScaleControlsUpdate(framework, gui, input));
	if(gui.LastSize != mainWindow.Size || gui.LastZoom != gui.Zoom) {
		for(::llc::u2_t iOutdated = 0; iOutdated < gui.Controls.States.size(); ++iOutdated)
			gui.Controls.SetUpdated((::llc::cid_t)iOutdated, false);
	}
	{
		::std::lock_guard lock(framework.LockGUI);
		return ::llc::guiUpdateMetrics(gui, mainWindow.Size, false);
	}
}

#if defined(LLC_WINDOWS)
#	include <Windowsx.h>

sttc	::RECT			minClientRect			= {100, 100, 100 + 320, 100 + 200};

sttc	::llc::u0_t	win32ScanCode			(LPARAM lParam) {
	return (::llc::u0_t)((lParam >> 16) & 0xFF);
}

sttc	::llc::u0_t	win32SystemKey			(WPARAM wParam, LPARAM lParam) {
	const ::llc::u0_t	scanCode				= ::win32ScanCode(lParam);
	switch(wParam) {
	default			: return (::llc::u0_t)wParam;
	case VK_SHIFT	: return (::llc::u0_t)::MapVirtualKeyExW(scanCode, MAPVK_VSC_TO_VK_EX, ::GetKeyboardLayout(0));
	case VK_CONTROL	: return lParam & (1 << 24) ? VK_RCONTROL : VK_LCONTROL;
	case VK_MENU		: return lParam & (1 << 24) ? VK_RMENU : VK_LMENU;
	}
}

sttc	::llc::u2_t	win32TextCodePoint		(::llc::SWindowPlatformDetail & detail, ::llc::u1_t codeUnit) {
	if(codeUnit >= 0xD800 && codeUnit <= 0xDBFF) {
		detail.PendingHighSurrogate = codeUnit;
		return 0;
	}
	if(codeUnit >= 0xDC00 && codeUnit <= 0xDFFF) {
		const ::llc::u1_t highSurrogate = detail.PendingHighSurrogate;
		detail.PendingHighSurrogate = 0;
		return highSurrogate >= 0xD800 && highSurrogate <= 0xDBFF
			? 0x10000 + (((::llc::u2_t)highSurrogate - 0xD800) << 10) + ((::llc::u2_t)codeUnit - 0xDC00)
			: 0;
	}
	detail.PendingHighSurrogate = 0;
	return codeUnit;
}

sttc	::llc::err_t	win32EnqueueText		(::llc::SWindow & window, ::llc::u2_t codePoint) {
	if(0 == codePoint)
		return 0;
	return ::llc::eventEnqueueTextChar(window.EventQueue, codePoint);
}

sttc	::llc::err_t	win32EnqueueKey			(::llc::SWindow & window, UINT message, WPARAM wParam, LPARAM lParam) {
	const ::llc::b8_t pressed = WM_KEYDOWN == message || WM_SYSKEYDOWN == message;
	const ::llc::u0_t keyCode = ::win32SystemKey(wParam, lParam);
	const ::llc::u2_t time = (::llc::u2_t)::GetMessageTime();
	if_fail_fe(::llc::inputKeyboardStateSet(*window.Input, keyCode, pressed, 0, time * .001f));
	switch(message) {
	default				: return -1;
	case WM_KEYDOWN		: return ::llc::eventEnqueueKeyboardDown	(window.EventQueue, keyCode);
	case WM_KEYUP		: return ::llc::eventEnqueueKeyboardUp		(window.EventQueue, keyCode);
	case WM_SYSKEYDOWN	: return ::llc::eventEnqueueKeyboardSysDown(window.EventQueue, keyCode);
	case WM_SYSKEYUP	: return ::llc::eventEnqueueKeyboardSysUp	(window.EventQueue, keyCode);
	}
}

//extern				::SApplication				* g_ApplicationInstance						;
sttc	LRESULT WINAPI	mainWndProc				(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)							{
	switch(uMsg) {
	default					: break;
	case WM_GETMINMAXINFO	:	// Catch this message so to prevent the window from becoming too small.
		((::MINMAXINFO*)lParam)->ptMinTrackSize	= {minClientRect.right - minClientRect.left, minClientRect.bottom - minClientRect.top};
		return 0;
	case WM_NCCREATE			: {
		const CREATESTRUCTW						& createStruct			= *(const CREATESTRUCTW*)lParam;
		::SetWindowLongPtrA(hWnd, GWLP_USERDATA, (LONG_PTR)createStruct.lpCreateParams);
		return DefWindowProcW(hWnd, uMsg, wParam, lParam);
	}
	}
	//::SApplication						& app						= *g_ApplicationInstance;
	sttc	const int						adjustedMinRect								= ::AdjustWindowRectEx(&minClientRect, WS_OVERLAPPEDWINDOW, FALSE, 0);
	if(0 == ::GetWindowLongPtrA(hWnd, GWLP_USERDATA))
		return DefWindowProcW(hWnd, uMsg, wParam, lParam);

	::llc::SWindow				* pWindow		= (::llc::SWindow*)::GetWindowLongPtrA(hWnd, GWLP_USERDATA);
	if(0 == pWindow)
		return DefWindowProcW(hWnd, uMsg, wParam, lParam);

	::llc::SWindow				& mainDisplay	= *pWindow;

	//if(!mainDisplay.Input)
		//mainDisplay.Input.create();

	::llc::SInput						& input										= *mainDisplay.Input;
	::llc::SWindowPlatformDetail		& displayDetail								= mainDisplay.PlatformDetail;

	::llc::pobj<::llc::SEventSystem>	newSystemEvent;
	switch(uMsg) {
	default: break;
	case WM_CLOSE			: if_true_e(llc::failed(::llc::eventEnqueueScreenClose  (mainDisplay.EventQueue))); ::DestroyWindow(hWnd); return 0;
	case WM_DESTROY			: if_true_e(llc::failed(::llc::eventEnqueueScreenDestroy(mainDisplay.EventQueue))); 
		displayDetail.WindowHandle									= 0;
		mainDisplay.Closed											= true;
		::PostQuitMessage(0);
		return 0;
	case WM_CREATE			: {
		RECT								rect					= {};
		GetClientRect(hWnd, &rect);
		::llc::n2u1_t						newMetrics				= {(uint16_t)(rect.right - rect.left), (uint16_t)(rect.bottom - rect.top)};
		if_true_e(llc::failed(::llc::eventEnqueueScreenCreate(mainDisplay.EventQueue, {newMetrics, *(const CREATESTRUCTA*)lParam})));
		break;
	}
	case WM_SHOWWINDOW		: { 
		if(0 == wParam) {
			if_true_e(llc::failed(::llc::eventEnqueueScreenHide(mainDisplay.EventQueue, (uint8_t)lParam))); 
		} 
		else {
			if_true_e(llc::failed(::llc::eventEnqueueScreenShow(mainDisplay.EventQueue, (uint8_t)lParam)));
			mainDisplay.Repaint = true; 
		}
		break;
	}
	case WM_CHAR			:
	case WM_SYSCHAR		: {
		verbose_printf("WM_CHAR          '%u'.", wParam);
		if_fail_e(::win32EnqueueText(mainDisplay, ::win32TextCodePoint(displayDetail, (::llc::u1_t)wParam)));
		mainDisplay.Repaint = true;
		break;
	}
	case WM_UNICHAR		: {
		if(UNICODE_NOCHAR == wParam)
			return TRUE;
		if_fail_e(::win32EnqueueText(mainDisplay, (::llc::u2_t)wParam));
		mainDisplay.Repaint = true;
		return 0;
	}
	case WM_KEYDOWN			:
	case WM_KEYUP			:
	case WM_SYSKEYDOWN		:
	case WM_SYSKEYUP		: {
		verbose_printf("WM_KEY           '%u'.", wParam);
		if_fail_e(::win32EnqueueKey(mainDisplay, uMsg, wParam, lParam));
		mainDisplay.Repaint = true;
		break;
	}
	case WM_LBUTTONDOWN		: verbose_printf("WM_LBUTTONDOWN   '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseDown			(mainDisplay.EventQueue, 0)); input.MouseCurrent.ButtonState[0] = 1; mainDisplay.Repaint = true; break;
	case WM_RBUTTONDOWN		: verbose_printf("WM_RBUTTONDOWN   '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseDown			(mainDisplay.EventQueue, 1)); input.MouseCurrent.ButtonState[1] = 1; mainDisplay.Repaint = true; break;
	case WM_MBUTTONDOWN		: verbose_printf("WM_MBUTTONDOWN   '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseDown			(mainDisplay.EventQueue, 2)); input.MouseCurrent.ButtonState[2] = 1; mainDisplay.Repaint = true; break;
	case WM_LBUTTONUP		: verbose_printf("WM_LBUTTONUP     '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseUp				(mainDisplay.EventQueue, 0)); input.MouseCurrent.ButtonState[0] = 0; mainDisplay.Repaint = true; break;
	case WM_RBUTTONUP		: verbose_printf("WM_RBUTTONUP     '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseUp				(mainDisplay.EventQueue, 1)); input.MouseCurrent.ButtonState[1] = 0; mainDisplay.Repaint = true; break;
	case WM_MBUTTONUP		: verbose_printf("WM_MBUTTONUP     '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseUp				(mainDisplay.EventQueue, 2)); input.MouseCurrent.ButtonState[2] = 0; mainDisplay.Repaint = true; break;
	case WM_LBUTTONDBLCLK	: verbose_printf("WM_LBUTTONDBLCLK '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseDoubleClick		(mainDisplay.EventQueue, 0)); input.MouseCurrent.ButtonState[0] = 1; mainDisplay.Repaint = true; break;
	case WM_RBUTTONDBLCLK	: verbose_printf("WM_RBUTTONDBLCLK '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseDoubleClick		(mainDisplay.EventQueue, 1)); input.MouseCurrent.ButtonState[1] = 1; mainDisplay.Repaint = true; break;
	case WM_MBUTTONDBLCLK	: verbose_printf("WM_MBUTTONDBLCLK '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseDoubleClick		(mainDisplay.EventQueue, 2)); input.MouseCurrent.ButtonState[2] = 1; mainDisplay.Repaint = true; break;
	case WM_MOUSEWHEEL		: verbose_printf("WM_MOUSEWHEEL    '%u'.", wParam); if_fail_e(llc::eventEnqueueMouseWheel			(mainDisplay.EventQueue, input.MouseCurrent.Deltas.z = GET_WHEEL_DELTA_WPARAM(wParam))); mainDisplay.Repaint = true; break;
	case WM_MOUSEMOVE		: {
		::llc::n2s1_t						mousePos		= {GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
		input.MouseCurrent.Position.x	= (int16_t)::llc::clamped(mousePos.x, (int16_t)0, (int16_t)(mainDisplay.Size.x - 1));
		input.MouseCurrent.Position.y	= (int16_t)::llc::clamped(mousePos.y, (int16_t)0, (int16_t)(mainDisplay.Size.y - 1));
		input.MouseCurrent.Deltas.x		= input.MouseCurrent.Position.x - input.MousePrevious.Position.x;
		input.MouseCurrent.Deltas.y		= input.MouseCurrent.Position.y - input.MousePrevious.Position.y;
		if(input.MouseCurrent.Deltas.x || input.MouseCurrent.Deltas.y)
			mainDisplay.Repaint				= true;

		if_true_e(llc::failed(::llc::eventEnqueueMousePosition(mainDisplay.EventQueue, input.MouseCurrent.Position))); 

		break;
		}
	case WM_ACTIVATE: {
		switch(wParam) {
		case WA_ACTIVE		: if_true_e(llc::failed(::llc::eventEnqueueScreenActivate  (mainDisplay.EventQueue, 0))); /*XInputEnable(1); */break; // Activated by some method other than a mouse click (for example, by a call to the SetActiveWindow function or by use of the keyboard interface to select the window).
		case WA_CLICKACTIVE	: if_true_e(llc::failed(::llc::eventEnqueueScreenActivate  (mainDisplay.EventQueue, 1))); /*XInputEnable(1); */break; // Activated by a mouse click.
		case WA_INACTIVE	: if_true_e(llc::failed(::llc::eventEnqueueScreenDeactivate(mainDisplay.EventQueue, 0))); /*XInputEnable(0); */break; 
		}
		break;
	}
	case WM_SIZE			:
		info_printf("%s", "WM_SIZE");
		switch(wParam) {
		default				: mainDisplay.MinOrMaxed = mainDisplay.NoDraw = false; break;
		case SIZE_MINIMIZED	: mainDisplay.MinOrMaxed = mainDisplay.NoDraw = true ; break;
		case SIZE_MAXIMIZED	:
		case SIZE_RESTORED	:
			mainDisplay.Resized	= mainDisplay.MinOrMaxed	= true;
			mainDisplay.NoDraw								= false;
			break;
		}
		if(lParam) {
			::llc::n2<uint16_t>					newMetrics					= ::llc::n2<WORD>{LOWORD(lParam), HIWORD(lParam)}.u1();
			RECT								windowrect					= {};
			GetClientRect(hWnd, &windowrect);
			newMetrics = {uint16_t(windowrect.right - windowrect.left), uint16_t(windowrect.bottom - windowrect.top)};
			if(newMetrics != mainDisplay.Size.u1()) {
				mainDisplay.PreviousSize		= mainDisplay.Size;
				mainDisplay.Size				= newMetrics;
				mainDisplay.Resized				= true;
				mainDisplay.Repaint				= true;
				sc_t								buffer		[256]							= {};
				//snprintf(buffer, ::llc::size(buffer) - 2, "[%u x %u]. Last frame seconds: %g. ", (uint32_t)newMetrics.x, (uint32_t)newMetrics.y, app.Framework.Timer.LastTimeSeconds);
				snprintf(buffer, ::llc::size(buffer) - 2, "[%u x %u].", (uint32_t)newMetrics.x, (uint32_t)newMetrics.y);
#if defined(UNICODE)
#else
				SetWindowText(mainDisplay.PlatformDetail.WindowHandle, buffer);
#endif
				if_true_e(llc::failed(::llc::eventEnqueueScreenResize(mainDisplay.EventQueue, newMetrics)));
			}
		}
		break;
	case WM_PAINT			:
		info_printf("%s", "WM_PAINT");
		mainDisplay.Repaint		= true;
		break;
	//case MM_JOY1BUTTONDOWN	: if_true_e(failed(::llc::eventEnqueueJoyPadDown		(mainDisplay.EventQueue, 0))); input.MouseCurrent.ButtonState[0] = 1; *(LPARAM*)&newEvent.Data[1] = lParam; mainDisplay.EventQueueOld.push_back(newEvent); mainDisplay.Repaint = true; break;// A button on joystick JOYSTICKID1 has been pressed.
	//case MM_JOY1BUTTONUP		: if_true_e(failed(::llc::eventEnqueueJoyPadUp			(mainDisplay.EventQueue, 0))); input.MouseCurrent.ButtonState[0] = 1; *(LPARAM*)&newEvent.Data[1] = lParam; mainDisplay.EventQueueOld.push_back(newEvent); mainDisplay.Repaint = true; break;// A button on joystick JOYSTICKID1 has been released.
	//case MM_JOY1ZMOVE			: if_true_e(failed(::llc::eventEnqueueJoyPadZMove		(mainDisplay.EventQueue, 0))); input.MouseCurrent.ButtonState[0] = 1; *(LPARAM*)&newEvent.Data[1] = lParam; mainDisplay.EventQueueOld.push_back(newEvent); mainDisplay.Repaint = true; break;// Joystick JOYSTICKID1 changed position in the z-direction.
	//case MM_JOY2BUTTONDOWN	: if_true_e(failed(::llc::eventEnqueueJoyPadDown		(mainDisplay.EventQueue, 0))); input.MouseCurrent.ButtonState[0] = 1; *(LPARAM*)&newEvent.Data[1] = lParam; mainDisplay.EventQueueOld.push_back(newEvent); mainDisplay.Repaint = true; break;// A button on joystick JOYSTICKID2 has been pressed.
	//case MM_JOY2BUTTONUP		: if_true_e(failed(::llc::eventEnqueueJoyPadUp			(mainDisplay.EventQueue, 0))); input.MouseCurrent.ButtonState[0] = 1; *(LPARAM*)&newEvent.Data[1] = lParam; mainDisplay.EventQueueOld.push_back(newEvent); mainDisplay.Repaint = true; break;// A button on joystick JOYSTICKID2 has been released.
	//case MM_JOY2ZMOVE			: if_true_e(failed(::llc::eventEnqueueJoyPadZMove		(mainDisplay.EventQueue, 0))); input.MouseCurrent.ButtonState[0] = 1; *(LPARAM*)&newEvent.Data[1] = lParam; mainDisplay.EventQueueOld.push_back(newEvent); mainDisplay.Repaint = true; break;// Joystick JOYSTICKID2 changed position in the x- or y-direction
	//case MM_JOY1MOVE		: 
	//case MM_JOY2MOVE		: { 
	//	const sc_t							iJoystick					= (MM_JOY2MOVE == uMsg) ? 1 : 0;
	//	newEvent.Type					= ::llc::SYSEVENT_JOY_MOVE; 
	//	newEvent.Data.resize(1 + sizeof(LPARAM)); 
	//	newEvent.Data[0]				= iJoystick;
	//	*(LPARAM*)&newEvent.Data[1]		= lParam; 
	//	mainDisplay.EventQueueOld.push_back(newEvent); 
	//
	//	::llc::n2<uint16_t>										joyPos										= {LOWORD(lParam), HIWORD(lParam)};
	//	if(input.JoystickCurrent.size() < 4) {
	//		input.JoystickCurrent.resize(4, {});
	//		input.JoystickPrevious.resize(4, {});
	//	}
	//	::llc::SInputJoystick											& joystickCurrent							= input.JoystickCurrent	[iJoystick];
	//	::llc::SInputJoystick											& joystickPrevious							= input.JoystickPrevious[iJoystick];
	//	joystickCurrent.Position.x								= ::llc::clamped(joyPos.x, (uint16_t)0, (uint16_t)mainDisplay.Size.x);
	//	joystickCurrent.Position.y								= ::llc::clamped(joyPos.y, (uint16_t)0, (uint16_t)mainDisplay.Size.y);
	//	joystickCurrent.Deltas.x								= joystickCurrent.Position.x - joystickPrevious.Position.x;
	//	joystickCurrent.Deltas.y								= joystickCurrent.Position.y - joystickPrevious.Position.y;
	//	if(joystickCurrent.Deltas.x || joystickCurrent.Deltas.y)
	//		mainDisplay.Repaint = true;
	//
	//	break;// Joystick JOYSTICKID2 changed position in the z-direction.
	//}
	}
	return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

sttc	void					initWndClass								(::HINSTANCE hInstance, LPCWSTR className, WNDPROC wndProc, ::WNDCLASSEXW& wndClassToInit)	{
	wndClassToInit					= {sizeof(::WNDCLASSEXW),};
	wndClassToInit.lpfnWndProc		= wndProc;
	wndClassToInit.hInstance		= hInstance;
	wndClassToInit.hIcon			= LoadIcon	(NULL, IDC_ICON);
	wndClassToInit.hCursor			= LoadCursor(NULL, IDC_ARROW);
	wndClassToInit.hbrBackground	= (::HBRUSH)(COLOR_3DFACE + 1);
	wndClassToInit.lpszClassName	= className;
	wndClassToInit.style			= CS_DBLCLKS;
}
#elif defined(LLC_XCB)
void		xcbInputCleanup								(::llc::SWindowPlatformDetail & detail) {
	if(detail.XKBComposeState) xkb_compose_state_unref(detail.XKBComposeState);
	if(detail.XKBComposeTable) xkb_compose_table_unref(detail.XKBComposeTable);
	if(detail.XKBState) xkb_state_unref(detail.XKBState);
	if(detail.XKBKeymap) xkb_keymap_unref(detail.XKBKeymap);
	if(detail.XKBContext) xkb_context_unref(detail.XKBContext);
	detail.XKBComposeState = {};
	detail.XKBComposeTable = {};
	detail.XKBState = {};
	detail.XKBKeymap = {};
	detail.XKBContext = {};
	detail.XKBDeviceId = -1;
}

::llc::err_t	xcbInputSetup								(::llc::SWindowPlatformDetail & detail) {
	if(detail.XKBState)
		return 0;

	detail.XKBContext = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
	if(0 == detail.XKBContext)
		return -1;

	::llc::u1_t	majorVersion	= {};
	::llc::u1_t	minorVersion	= {};
	::llc::u0_t	eventBase		= {};
	::llc::u0_t	errorBase		= {};
	if(false == xkb_x11_setup_xkb_extension(detail.Connection
		, XKB_X11_MIN_MAJOR_XKB_VERSION, XKB_X11_MIN_MINOR_XKB_VERSION
		, XKB_X11_SETUP_XKB_EXTENSION_NO_FLAGS
		, &majorVersion, &minorVersion, &eventBase, &errorBase
		)) {
		::xcbInputCleanup(detail);
		return -1;
	}

	detail.XKBDeviceId = xkb_x11_get_core_keyboard_device_id(detail.Connection);
	if(0 > detail.XKBDeviceId) {
		::xcbInputCleanup(detail);
		return -1;
	}

	detail.XKBKeymap = xkb_x11_keymap_new_from_device(detail.XKBContext, detail.Connection, detail.XKBDeviceId, XKB_KEYMAP_COMPILE_NO_FLAGS);
	detail.XKBState = detail.XKBKeymap ? xkb_x11_state_new_from_device(detail.XKBKeymap, detail.Connection, detail.XKBDeviceId) : 0;
	if(0 == detail.XKBKeymap || 0 == detail.XKBState) {
		::xcbInputCleanup(detail);
		return -1;
	}

	const char * locale = setlocale(LC_CTYPE, "");
	if(locale) {
		detail.XKBComposeTable = xkb_compose_table_new_from_locale(detail.XKBContext, locale, XKB_COMPOSE_COMPILE_NO_FLAGS);
		if(detail.XKBComposeTable)
			detail.XKBComposeState = xkb_compose_state_new(detail.XKBComposeTable, XKB_COMPOSE_STATE_NO_FLAGS);
	}
	return 0;
}

sttc	::llc::err_t	xcbWindowCreate								(::llc::SWindow & window) {
	if(0 == window.PlatformDetail.Connection) {
		window.PlatformDetail.Connection														= xcb_connect(NULL, NULL);
	}
	if_fail_fe(::xcbInputSetup(window.PlatformDetail));
	xcb_screen_t			* xcbScreen									= xcb_setup_roots_iterator(xcb_get_setup(window.PlatformDetail.Connection)).data;
	window.PlatformDetail.IdDrawableBackPixmap												= xcb_generate_id(window.PlatformDetail.Connection);
	xcb_create_pixmap(window.PlatformDetail.Connection, xcbScreen->root_depth, window.PlatformDetail.IdDrawableBackPixmap, xcbScreen->root, window.Size.x, window.Size.y);
	{	// create graphics context
		window.PlatformDetail.GC																= xcb_generate_id(window.PlatformDetail.Connection);
		const uint32_t			mask		= XCB_GC_FOREGROUND | XCB_GC_BACKGROUND | XCB_GC_GRAPHICS_EXPOSURES;
		const uint32_t			values[3]	= {xcbScreen->black_pixel, xcbScreen->white_pixel, 0};
		xcb_create_gc(window.PlatformDetail.Connection, window.PlatformDetail.GC, xcbScreen->root, mask, values);
	}
	{	// create the window
		window.PlatformDetail.IdDrawable																		= xcb_generate_id(window.PlatformDetail.Connection);
		const uint32_t			mask		= XCB_CW_BACK_PIXMAP | XCB_CW_EVENT_MASK;
		const uint32_t			values[2]	= { window.PlatformDetail.IdDrawableBackPixmap
			, XCB_EVENT_MASK_EXPOSURE | XCB_EVENT_MASK_BUTTON_PRESS | XCB_EVENT_MASK_STRUCTURE_NOTIFY
			| XCB_EVENT_MASK_BUTTON_RELEASE | XCB_EVENT_MASK_KEY_PRESS  | XCB_EVENT_MASK_KEY_RELEASE | XCB_EVENT_MASK_BUTTON_MOTION | XCB_EVENT_MASK_POINTER_MOTION
			| XCB_EVENT_MASK_FOCUS_CHANGE
		};
		xcb_create_window
			( window.PlatformDetail.Connection			// connection
			, xcbScreen->root_depth	// depth
			, window.PlatformDetail.IdDrawable			// window Id
			, xcbScreen->root		// parent window
			, 0, 0										// x, y
			, window.Size.x, window.Size.y				// width, height
			, 0											// border_width
			, XCB_WINDOW_CLASS_INPUT_OUTPUT				// class
			, xcbScreen->root_visual	// visual
			, mask, values								// masks
			);
		xcb_map_window(window.PlatformDetail.Connection, window.PlatformDetail.IdDrawable);
		xcb_intern_atom_reply_t * protocols = xcb_intern_atom_reply(window.PlatformDetail.Connection, xcb_intern_atom(window.PlatformDetail.Connection, 0, 12, "WM_PROTOCOLS"), 0);
		xcb_intern_atom_reply_t * deleteWindow = xcb_intern_atom_reply(window.PlatformDetail.Connection, xcb_intern_atom(window.PlatformDetail.Connection, 0, 16, "WM_DELETE_WINDOW"), 0);
		if(protocols && deleteWindow) {
			window.PlatformDetail.WMDelete = deleteWindow->atom;
			xcb_change_property(window.PlatformDetail.Connection, XCB_PROP_MODE_REPLACE, window.PlatformDetail.IdDrawable, protocols->atom, XCB_ATOM_ATOM, 32, 1, &window.PlatformDetail.WMDelete);
		}
		free(protocols);
		free(deleteWindow);
	}
	xcb_flush(window.PlatformDetail.Connection);
	return 0;
}
#elif defined(LLC_FRAMEBUFFER)
using namespace ::llc;
sttc	void		framebufferCleanup						(SWindowPlatformDetail & detail) {
	cnst u2_t		inputDeviceCount			= ::llc::min(detail.InputDeviceCount, detail.InputDeviceLimit);
	for(u2_t iDevice = 0; iDevice < inputDeviceCount; ++iDevice)
		if(0 <= detail.InputDevices[iDevice])
			::close(detail.InputDevices[iDevice]);
	detail.InputDeviceCount = {};

	for(u2_t iLayout = 0; iLayout < detail.KeyboardLayoutCount; ++iLayout) {
		if(detail.XKBStates [iLayout]) ::xkb_state_unref (detail.XKBStates [iLayout]);
		if(detail.XKBKeymaps[iLayout]) ::xkb_keymap_unref(detail.XKBKeymaps[iLayout]);
		detail.XKBStates [iLayout] = {};
		detail.XKBKeymaps[iLayout] = {};
	}
	if(detail.XKBContext)
		::xkb_context_unref(detail.XKBContext);
	detail.XKBContext = {};

	if(detail.FramebufferMemory && MAP_FAILED != detail.FramebufferMemory)
		::munmap(detail.FramebufferMemory, detail.FramebufferBytes);
	detail.FramebufferMemory = {};
	detail.FramebufferBytes = {};
	if(0 <= detail.Framebuffer)
		::close(detail.Framebuffer);
	detail.Framebuffer = -1;
}

sttc	llc::err_t framebufferInputSetup					(SWindowPlatformDetail & detail) {
	stxp ::llc::vcst_t keymapPaths[detail.KeyboardLayoutCount] =
		{ "/etc/melina-us.xkb"
		, "/etc/melina-es.xkb"
		, "/etc/melina-latam.xkb"
		};

	detail.XKBContext = ::xkb_context_new(XKB_CONTEXT_NO_FLAGS);
	if(0 == detail.XKBContext)
		return -1;
	for(u2_t iLayout = 0; iLayout < detail.KeyboardLayoutCount; ++iLayout) {
		::llc::asc_t keymapText;
		if(0 > ::llc::fileToMemory(keymapPaths[iLayout], keymapText, 1024 * 1024 + 1)
		|| 0 == keymapText.size() || 1024 * 1024 < keymapText.size()
		|| 0 > keymapText.push_back(0)) {
			::framebufferCleanup(detail);
			return -1;
		}
		detail.XKBKeymaps[iLayout] = ::xkb_keymap_new_from_string(detail.XKBContext, keymapText.begin(), XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
		detail.XKBStates[iLayout] = detail.XKBKeymaps[iLayout] ? ::xkb_state_new(detail.XKBKeymaps[iLayout]) : 0;
		if(0 == detail.XKBKeymaps[iLayout] || 0 == detail.XKBStates[iLayout]) {
			::framebufferCleanup(detail);
			return -1;
		}
	}

	for(u2_t iInput = 0; iInput < detail.InputDeviceLimit; ++iInput) {
		::llc::string inputPath;
		if(0 > ::llc::append_strings(inputPath, "/dev/input/event", ::llc::str(iInput))) {
			::framebufferCleanup(detail);
			return -1;
		}
		cnst int			inputDevice				= ::open(inputPath.begin(), O_RDONLY | O_NONBLOCK);
		if(0 <= inputDevice)
			detail.InputDevices[detail.InputDeviceCount++] = inputDevice;
	}
	return 0;
}

sttc	llc::err_t framebufferWindowCreate				(SWindow & window) {
	SWindowPlatformDetail	& detail					= window.PlatformDetail;
	detail.Framebuffer = ::open("/dev/fb0", O_RDWR);
	if(0 > detail.Framebuffer
	|| 0 > ::ioctl(detail.Framebuffer, FBIOGET_FSCREENINFO, &detail.FramebufferFixed)
	|| 0 > ::ioctl(detail.Framebuffer, FBIOGET_VSCREENINFO, &detail.FramebufferVariable)
	) {
		::framebufferCleanup(detail);
		return -1;
	}
	if(0 > ::llc::windowSetFramebufferFormat(window, ::llc::COLOR_TYPE_BGRA)) {
		::framebufferCleanup(detail);
		return -1;
	}
	detail.FramebufferBytes = detail.FramebufferFixed.smem_len;
	detail.FramebufferMemory = (u0_t*)::mmap(0, detail.FramebufferBytes, PROT_READ | PROT_WRITE, MAP_SHARED, detail.Framebuffer, 0);
	if(MAP_FAILED == detail.FramebufferMemory) {
		detail.FramebufferMemory = {};
		::framebufferCleanup(detail);
		return -1;
	}
	::llc::vu0_t{detail.FramebufferMemory, detail.FramebufferFixed.smem_len}.fill(0);
	window.PreviousSize = window.Size;
	window.Size = {(u1_t)detail.FramebufferVariable.xres, (u1_t)detail.FramebufferVariable.yres};
	window.WindowedWindowRect = {0, 0, window.Size.x, window.Size.y};
	window.FullScreen = true;
	detail.PointerX = window.Size.x / 2;
	detail.PointerY = window.Size.y / 2;
	if_fail_fe(::framebufferInputSetup(detail));
	info_printf("Framebuffer %ux%u, %u bpp, stride %u. Input devices: %u."
		, detail.FramebufferVariable.xres
		, detail.FramebufferVariable.yres
		, detail.FramebufferVariable.bits_per_pixel
		, detail.FramebufferFixed.line_length
		, detail.InputDeviceCount
		);
	return 0;
}
#endif

::llc::err_t			llc::mainWindowDestroy						(::llc::SWindow& mainWindow)				{
#if defined(LLC_WINDOWS)
	::DestroyWindow(mainWindow.PlatformDetail.WindowHandle);
	::llc::windowUpdate(mainWindow);
#elif defined(LLC_XCB)
	::llc::SWindowPlatformDetail & detail = mainWindow.PlatformDetail;
	if(detail.Connection) {
		::xcbInputCleanup(detail);
		if(detail.IdDrawable) xcb_destroy_window(detail.Connection, detail.IdDrawable);
		if(detail.IdDrawableBackPixmap) xcb_free_pixmap(detail.Connection, detail.IdDrawableBackPixmap);
		if(detail.GC) xcb_free_gc(detail.Connection, detail.GC);
		xcb_flush(detail.Connection);
		xcb_disconnect(detail.Connection);
		detail.Connection = {};
		detail.IdDrawable = detail.IdDrawableBackPixmap = detail.GC = detail.WMDelete = {};
	}
	mainWindow.Closed = true;
#elif defined(LLC_FRAMEBUFFER)
	::framebufferCleanup(mainWindow.PlatformDetail);
	mainWindow.Closed = true;
#else
	(void)mainWindow;
#endif
	return 0;
}

::llc::err_t			llc::mainWindowCreate	(::llc::SWindow& mainWindow, ::llc::SRuntimeValuesDetail & runtimeValues, ::llc::pobj<SInput>& displayInput)	{
	if(0 == displayInput.get_ref())
		displayInput.create();

#if defined(LLC_WINDOWS)
	::llc::SWindowPlatformDetail	& displayDetail			= mainWindow.PlatformDetail;
	HINSTANCE						hInstance				= runtimeValues.hInstance;
	::initWndClass(hInstance, ::llc::SWindowPlatformDetail::DefaultRootWindowClassName.begin(), ::mainWndProc, displayDetail.WindowClass);
	::RegisterClassExW(&displayDetail.WindowClass);
	::RECT							finalClientRect			= {100, 100, 100 + (LONG)mainWindow.Size.x, 100 + (LONG)mainWindow.Size.y};
	DWORD							windowStyle				= WS_OVERLAPPEDWINDOW; //WS_POPUP;
	::AdjustWindowRectEx(&finalClientRect, windowStyle, FALSE, 0);
	displayDetail.WindowHandle	= ::CreateWindowExW(0, displayDetail.WindowClass.lpszClassName, L"Window", windowStyle | CS_DBLCLKS
		, finalClientRect.left
		, finalClientRect.top
		, finalClientRect.right		- finalClientRect.left
		, finalClientRect.bottom	- finalClientRect.top
		, 0, 0, displayDetail.WindowClass.hInstance, &mainWindow
		);

	::SetWindowTextA(displayDetail.WindowHandle, runtimeValues.lpCmdLine);
	::ShowWindow	(displayDetail.WindowHandle, SW_SHOW);
	//::UpdateWindow	(displayDetail.WindowHandle);
#elif defined(LLC_XCB)
	//if(0 == mainWindow.PlatformDetail.Connection) {
	//	if(0 == framework.PlatformDetail.XCBConnection)
	//		framework.PlatformDetail.XCBConnection													= xcb_connect(0, 0);
	//	mainWindow.PlatformDetail.Connection													= framework.PlatformDetail.XCBConnection;
	//}
	if(0 == mainWindow.PlatformDetail.Connection) {
		mainWindow.PlatformDetail.Connection = xcb_connect(0, 0);
	}
	if_fail_fef(xcbWindowCreate(mainWindow), "%s", "Failed to create main window.");
	if_fail_fe(::llc::eventEnqueueScreenCreate(mainWindow.EventQueue, {mainWindow.Size}));
	(void)runtimeValues;
#elif defined(LLC_FRAMEBUFFER)
	if_fail_fef(framebufferWindowCreate(mainWindow), "%s", "Failed to open the framebuffer or input devices.");
	if_fail_fe(::llc::eventEnqueueScreenCreate(mainWindow.EventQueue, {mainWindow.Size}));
	(void)runtimeValues;
#else
	(void)runtimeValues;
#endif
	mainWindow.Resized		= true;
	return 0;
}

#endif

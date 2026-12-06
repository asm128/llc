#include "llc_gui_slider.h"

#include "llc_system_key.h"

sttc ::llc::s3_t sliderValueOffset(cnst ::llc::SSlider & slider, bool increase, ::llc::s3_t amount) nxpt {
	if(increase) {
		cnst ::llc::u3_t available = (::llc::u3_t)slider.ValueLimits.Max - (::llc::u3_t)slider.ValueCurrent;
		rtrn (::llc::u3_t)amount < available ? slider.ValueCurrent + amount : slider.ValueLimits.Max;
	}
	cnst ::llc::u3_t available = (::llc::u3_t)slider.ValueCurrent - (::llc::u3_t)slider.ValueLimits.Min;
	rtrn (::llc::u3_t)amount < available ? slider.ValueCurrent - amount : slider.ValueLimits.Min;
}

sttc ::llc::err_t sliderTextUpdate(::llc::SSlider & slider, ::llc::SGUI & gui) {
	cnst ::llc::err_t length = ::llc::sprintf_s(slider.ValueText.Storage, "%" LLC_FMT_S3, slider.ValueCurrent);
	if_fail_fe(length);
	if_true_fe((::llc::u2_t)length >= slider.ValueText.size());
	rtrn ::llc::controlTextSet(gui.Controls, slider.IdThumb, {slider.ValueText.Storage, (::llc::u2_t)length});
}

::llc::err_t llc::sliderSetValue(::llc::SSlider & slider, ::llc::SGUI & gui, ::llc::s3_t value) {
	if_true_fe(::llc::controlInvalid(gui.Controls,  slider.IdRoot));
	if_true_fe(::llc::controlInvalid(gui.Controls,  slider.IdThumb));
	cnst ::llc::s3_t valueNext = ::llc::max(slider.ValueLimits.Min, ::llc::min(slider.ValueLimits.Max, value));
	slider.ValueCurrent = valueNext;

	cnst ::llc::SControlPlacement & rootPlacement = gui.Controls.Placement[slider.IdRoot];
	::llc::SControlPlacement & thumbPlacement = gui.Controls.Placement[slider.IdThumb];
	cnst ::llc::n2u1_t ncSpacing = ::llc::controlNCSpacing(rootPlacement);
	cnst ::llc::s2_t rootLength = slider.Vertical ? rootPlacement.Area.Size.y : rootPlacement.Area.Size.x;
	cnst ::llc::s2_t nonClientLength = slider.Vertical ? ncSpacing.y : ncSpacing.x;
	cnst ::llc::s2_t thumbLength = slider.Vertical ? thumbPlacement.Area.Size.y : thumbPlacement.Area.Size.x;
	cnst ::llc::s2_t trackLength = ::llc::max((::llc::s2_t)0, rootLength - nonClientLength - thumbLength);
	cnst long double range = (long double)slider.ValueLimits.Max - (long double)slider.ValueLimits.Min;
	cnst long double proportion = range ? ((long double)slider.ValueCurrent - (long double)slider.ValueLimits.Min) / range : 0;
	cnst ::llc::s1_t offsetNext = (::llc::s1_t)(trackLength * (slider.Vertical ? 1.0L - proportion : proportion));
	if(slider.Vertical)
		thumbPlacement.Area.Offset.y = offsetNext;
	else
		thumbPlacement.Area.Offset.x = offsetNext;
	if_fail_fe(::sliderTextUpdate(slider, gui));
	rtrn ::llc::controlMetricsInvalidate(gui.Controls,  slider.IdRoot);
}

::llc::err_t llc::sliderCreate(::llc::SSlider & slider, ::llc::SGUI & gui, ::llc::cid_t idParent, cnst ::llc::rect2s1_t & area, bool vertical, ::llc::s3_t value) {
	if_true_fe(slider.IdRoot != ::llc::CID_INVALID || slider.IdThumb != ::llc::CID_INVALID);
	slider.IdRoot = ::llc::controlCreateChild(gui, idParent);
	if_true_fe(slider.IdRoot < 0);
	slider.IdThumb = ::llc::controlCreateChild(gui, slider.IdRoot);
	if_true_fe(slider.IdThumb < 0);
	slider.Vertical = vertical;
	::llc::SControlPlacement & rootPlacement = gui.Controls.Placement[slider.IdRoot];
	rootPlacement.Area = area;
	rootPlacement.Margin = {1, 1, 1, 1};
	rootPlacement.Border = {2, 2, 2, 2};
	gui.Controls.Text[slider.IdRoot].Align = ::llc::ALIGN_CENTER;
	::llc::SControlPlacement & thumbPlacement = gui.Controls.Placement[slider.IdThumb];
	thumbPlacement.Margin = {};
	thumbPlacement.Border = {1, 1, 1, 1};
	thumbPlacement.Area.Size = {16, 16};
	::llc::SControlConstraints & thumbConstraints = gui.Controls.Constraints[slider.IdThumb];
	if(vertical)
		thumbConstraints.AttachSizeToControl.x = slider.IdThumb;
	else
		thumbConstraints.AttachSizeToControl.y = slider.IdThumb;
	rtrn ::llc::sliderSetValue(slider, gui, value);
}

::llc::err_t llc::sliderUpdate(::llc::SSlider & slider, ::llc::SGUI & gui, cnst ::llc::SInput & input, bool useWheel) {
	::llc::s3_t valueNext = slider.ValueCurrent;
	cnst bool focused = gui.Controls.IsFocused(slider.IdRoot) || gui.Controls.IsFocused(slider.IdThumb);
	cnst bool hovered = gui.Controls.IsHovered(slider.IdRoot) || gui.Controls.IsHovered(slider.IdThumb);
	if(focused) {
		if(input.KeyDown(::llc::SYSTEM_KEY_Home))
			valueNext = slider.ValueLimits.Min;
		else if(input.KeyDown(::llc::SYSTEM_KEY_End))
			valueNext = slider.ValueLimits.Max;
		else if(input.KeyDown(::llc::SYSTEM_KEY_Prior))
			valueNext = ::sliderValueOffset(slider, true, slider.ValuePage);
		else if(input.KeyDown(::llc::SYSTEM_KEY_Next))
			valueNext = ::sliderValueOffset(slider, false, slider.ValuePage);
		else if(input.KeyDown(slider.Vertical ? ::llc::SYSTEM_KEY_Up : ::llc::SYSTEM_KEY_Right))
			valueNext = ::sliderValueOffset(slider, true, slider.ValueStep);
		else if(input.KeyDown(slider.Vertical ? ::llc::SYSTEM_KEY_Down : ::llc::SYSTEM_KEY_Left))
			valueNext = ::sliderValueOffset(slider, false, slider.ValueStep);
	}
	if(useWheel && (focused || hovered) && input.MouseCurrent.Deltas.z)
		valueNext = ::sliderValueOffset(slider, 0 < input.MouseCurrent.Deltas.z, slider.ValueStep);

	cnst ::llc::SControlState & thumbState = gui.Controls.States[slider.IdThumb];
	if(thumbState.IsPressed() && input.MouseCurrent.Position != input.MousePrevious.Position) {
		cnst ::llc::SControlArea & rootArea = gui.Controls.Area[slider.IdRoot];
		cnst ::llc::SControlArea & thumbArea = gui.Controls.Area[slider.IdThumb];
		cnst ::llc::s2_t rootLength = slider.Vertical ? rootArea.Client.Global.Size.y : rootArea.Client.Global.Size.x;
		cnst ::llc::s2_t thumbSize = slider.Vertical ? thumbArea.Total.Global.Size.y : thumbArea.Total.Global.Size.x;
		cnst ::llc::s2_t trackLength = ::llc::max((::llc::s2_t)0, rootLength - thumbSize);
		if(trackLength) {
			cnst ::llc::s2_t cursorPosition = slider.Vertical ? input.MouseCurrent.Position.y : input.MouseCurrent.Position.x;
			cnst ::llc::s2_t rootOffset = slider.Vertical ? rootArea.Client.Global.Offset.y : rootArea.Client.Global.Offset.x;
			cnst ::llc::s2_t cursor = cursorPosition - rootOffset - thumbSize / 2;
			long double proportion = (long double)::llc::max<::llc::s2_t>(0, ::llc::min(trackLength, cursor)) / trackLength;
			if(slider.Vertical)
				proportion = 1.0L - proportion;
			cnst long double range = (long double)slider.ValueLimits.Max - (long double)slider.ValueLimits.Min;
			valueNext = (::llc::s3_t)((long double)slider.ValueLimits.Min + range * proportion);
		}
	}
	else if(input.ButtonDown(0) && gui.Controls.IsPressed(slider.IdRoot)) {
		cnst ::llc::SControlArea & thumbArea = gui.Controls.Area[slider.IdThumb];
		cnst ::llc::s2_t thumbOffset = slider.Vertical ? thumbArea.Total.Global.Offset.y : thumbArea.Total.Global.Offset.x;
		cnst ::llc::s2_t thumbSize = slider.Vertical ? thumbArea.Total.Global.Size.y : thumbArea.Total.Global.Size.x;
		cnst ::llc::s2_t cursorPosition = slider.Vertical ? input.MouseCurrent.Position.y : input.MouseCurrent.Position.x;
		cnst bool increase = slider.Vertical ? cursorPosition < thumbOffset + thumbSize / 2 : cursorPosition > thumbOffset + thumbSize / 2;
		valueNext = ::sliderValueOffset(slider, increase, slider.ValuePage);
	}
	rtrn valueNext != slider.ValueCurrent ? ::llc::sliderSetValue(slider, gui, valueNext) : 0;
}

#include "llc_gui_widgets.h"

llc::cid_t llc::checkBoxCreate(SGUI & gui, SCheckBox & checkbox) {
	if_fail_fe(checkbox.IdControl = controlCreate(gui));
	gui.Controls.Draw[checkbox.IdControl].UseNewPalettes = false;
	return checkbox.IdControl;
}

llc::err_t llc::checkBoxUpdate(SGUI & gui, SCheckBox & checkbox) {
	SControlTable & controlTable = gui.Controls;
	img<bgra> & imageCross = checkbox.ImageCrossBGRA;
	if(controlTable.IsAction(checkbox.IdControl)) {
		if(checkbox.ImageCross.Texels.size() < 4) {
#if !(defined(LLC_ESP32) || defined(LLC_ARDUINO))
			if_fail_e(pngFileLoad("../llc_data/images/cross.png", imageCross));
#endif
			checkbox.ImageCross.resize(imageCross.metrics());
			for(::llc::u2_t iTexel = 0; iTexel < imageCross.Texels.size(); ++iTexel) {
				if(imageCross.Texels[iTexel] == (bgra)BLACK)
					checkbox.ImageCross.View[iTexel] = true;
				else {
					imageCross.Texels[iTexel].a = 0;
					checkbox.ImageCross.View[iTexel] = false;
				}
			}
		}
		checkbox.Checked = !checkbox.Checked;
		controlTable.Views[checkbox.IdControl] = (false == checkbox.Checked) ? g8bgra{} : imageCross.View;
	}
	return 0;
}

llc::cid_t llc::sliderCreate(SGUI & gui, SSlider & slider) {
	if_fail_fe(slider.IdControl = controlCreate(gui));
	gui.Controls.Draw[slider.IdControl].UseNewPalettes = false;
	if_fail_fe(slider.IdThumb = controlCreateChild(gui, slider.IdControl));
	SControlTable & controlTable = gui.Controls;
	controlTable.Placement[slider.IdControl].Margin = {};
	controlTable.Placement[slider.IdThumb].Area.Size = {16, 16};
	controlTable.Text[slider.IdThumb].Text = "-";
	controlTable.Constraints[slider.IdThumb].AttachSizeToControl.y = slider.IdThumb;
	controlTable.Draw[slider.IdThumb].UseNewPalettes = true;
	controlTable.Draw[slider.IdThumb].ColorMode = GUI_COLOR_MODE_3D;
	SControlText & tunerText = controlTable.Text[slider.IdControl];
	tunerText.Text = {slider.ValueString, (::llc::u2_t)snprintf(slider.ValueString, size(slider.ValueString) - 2, "%lli", (long long int)slider.ValueCurrent)};
	return slider.IdControl;
}

llc::err_t llc::sliderSetValue(SGUI & gui, SSlider & slider, ::llc::s3_t value) {
	SControlTable & controlTable = gui.Controls;
	cnst ::llc::s3_t newValue = max(min(value, slider.ValueLimits.Max), slider.ValueLimits.Min);
	bool updateMetrics = slider.ValueCurrent != newValue;
	slider.ValueCurrent = newValue;
	cnst double proportion = (slider.ValueCurrent - slider.ValueLimits.Min) * (1.0 / (slider.ValueLimits.Max - slider.ValueLimits.Min));
	SControlPlacement & controlButton = controlTable.Placement[slider.IdThumb];
	SControlPlacement & controlSlider = controlTable.Placement[slider.IdControl];
	n2f3_t ncSpacing = controlNCSpacing(controlSlider).f3();
	if(slider.Vertical)
		controlButton.Area.Offset.y = ::llc::s1_t((controlSlider.Area.Size.y - controlButton.Area.Size.y - ncSpacing.y) * proportion);
	else
		controlButton.Area.Offset.x = ::llc::s1_t((controlSlider.Area.Size.x - controlButton.Area.Size.x - ncSpacing.x) * proportion);
	SControlConstraints & buttonConstraints = controlTable.Constraints[slider.IdThumb];
	if(slider.Vertical) {
		buttonConstraints.AttachSizeToControl.y = -1;
		buttonConstraints.AttachSizeToControl.x = slider.IdThumb;
	}
	else {
		buttonConstraints.AttachSizeToControl.x = -1;
		buttonConstraints.AttachSizeToControl.y = slider.IdThumb;
	}
	vcst_t valueString;
	if_fail_fe(slider.FuncValueFormat(valueString, slider.ValueCurrent, slider.ValueLimits));
	if_fail_fe(slider.FuncGetString(valueString, slider.ValueCurrent, slider.ValueLimits));
	if_fail_fe(controlTextSet(controlTable, slider.IdControl, valueString));
	if(updateMetrics)
		if_fail_fe(controlMetricsInvalidate(controlTable, slider.IdControl));
	return 0;
}

llc::err_t llc::sliderUpdate(SGUI & gui, SInput & input, SSlider & slider) {
	SControlTable & controlTable = gui.Controls;
	cnst ::llc::s3_t valueRange = slider.ValueLimits.Max - slider.ValueLimits.Min;
	if(controlTable.States[slider.IdThumb].IsPressed()) {
		if(input.MouseCurrent.Position != input.MousePrevious.Position) {
			cnst n2f3_t controlSliderPos = controlTable.Area[slider.IdControl].Client.Global.Offset.f3();
			cnst n2f3_t controlSliderSize = controlTable.Area[slider.IdControl].Client.Global.Size.f3();
			n2f3_t effectiveSize = controlSliderSize - (controlTable.Placement[slider.IdThumb].Area.Size).f3();
			n2f3_t currentValue = input.MouseCurrent.Position.f3();
			cnst n2f3_t valueUnit = {1.0 / effectiveSize.x, 1.0 / effectiveSize.y};
			currentValue -= controlSliderPos + controlTable.Placement[slider.IdThumb].Area.Size.f3() / 2.0;
			currentValue.x *= valueUnit.x;
			currentValue.y *= valueUnit.y;
			if_fail_fe(sliderSetValue(gui, slider, (::llc::s3_t)((slider.Vertical ? currentValue.y : currentValue.x) * valueRange + slider.ValueLimits.Min)));
		}
	}
	else if(input.ButtonDown(0) && controlTable.States[slider.IdControl].IsPressed()) {
		cnst ::llc::s3_t valuePage = max((::llc::s3_t)1LL, (valueRange > 10) ? (::llc::s3_t)(valueRange * .1) : valueRange / 2);
		cnst n2<::llc::s1_t> & controlButtonPosition = controlTable.Area[slider.IdThumb].Total.Global.Offset;
		if(slider.Vertical) {
			cnst ::llc::s3_t finalValue = slider.ValueCurrent + ((input.MouseCurrent.Position.y > controlButtonPosition.y) ? valuePage : -valuePage);
			if_fail_fe(sliderSetValue(gui, slider, finalValue));
		}
		else {
			cnst ::llc::s3_t finalValue = slider.ValueCurrent + ((input.MouseCurrent.Position.x > controlButtonPosition.x) ? valuePage : -valuePage);
			if_fail_fe(sliderSetValue(gui, slider, finalValue));
		}
	}
	return 0;
}

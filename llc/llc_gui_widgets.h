#include "llc_gui.h"
#include "llc_png.h"

#ifndef LLC_GUI_WIDGETS_H_23627
#define LLC_GUI_WIDGETS_H_23627

namespace llc {
	stct SCheckBox {
		cid_t IdControl = -1;
		bool Checked = false;
		img<bgra> ImageCrossBGRA = {};
		imgmonou3_t ImageCross = {};
	};

	stct SSlider {
		typedef function<err_t(vcsc_t & format, ::llc::s3_t value, cnst minmax<::llc::s3_t> & limits)> TCallback;
		cid_t IdControl = -1;
		cid_t IdThumb = -1;
		bool Vertical = false;
		minmax<::llc::s3_t> ValueLimits = {0, 100};
		::llc::s3_t ValueCurrent = -1;
		sc_t ValueString[64] = {};
		TCallback FuncValueFormat = [](vcsc_t & format, ::llc::s3_t, cnst minmax<::llc::s3_t> &) mutable { format = vcst_t("%lli"); return 0; };
		TCallback FuncGetString = [this](vcsc_t & inouts, ::llc::s3_t value, cnst minmax<::llc::s3_t> &) {
			inouts = {ValueString, (::llc::u2_t)snprintf(ValueString, size(ValueString) - 2, inouts.begin(), value)};
			return 0;
		};
	};

	tplt<tpnm _tValue>
	stct STuner {
		typedef function<err_t(vcsc_t & format, _tValue value, cnst minmax<_tValue> & limits)> TCallback;
		cid_t IdControl = -1;
		cid_t IdDecrease = -1;
		cid_t IdIncrease = -1;
		minmax<_tValue> ValueLimits = {0, 0x7F};
		_tValue ValueCurrent = 0;
		sc_t ValueString[64] = {};
		TCallback FuncValueFormat = [this](vcsc_t & format, _tValue, cnst minmax<_tValue> &) mutable { format = vcst_t("%lli"); return 0; };
		TCallback FuncGetString = [this](vcsc_t & inouts, _tValue value, cnst minmax<_tValue> &) {
			inouts = {ValueString, (::llc::u2_t)snprintf(ValueString, size(ValueString) - 2, inouts.begin(), value)};
			return 0;
		};

		err_t SetValue(SGUI & gui, _tValue value) {
			if(value < ValueLimits.Min)
				value = ValueLimits.Min;
			else if(value > ValueLimits.Max)
				value = ValueLimits.Max;
			ValueCurrent = value;
			vcsc_t valueString;
			FuncValueFormat(valueString, value, ValueLimits);
			FuncGetString(valueString, ValueCurrent, ValueLimits);
			if_fail_fe(controlTextSet(gui.Controls, IdControl, valueString));
			if_fail_fe(controlMetricsInvalidate(gui.Controls,  IdControl));
			return 0;
		}

		err_t Update(SGUI & gui, view<cnst pobj<SEventSystem>> eventsIn) {
			SControlTable & controlTable = gui.Controls;
			for(::llc::u2_t iEvent = 0; iEvent < eventsIn.size(); ++iEvent) {
				if(eventsIn[iEvent]->Type == SYSTEM_EVENT_GUI) {
					eventExtractAndHandle<EVENT_GUI_CONTROL>(*eventsIn[iEvent], [this, &gui, &controlTable](cnst SEventView<EVENT_GUI_CONTROL> & eventGui) {
						switch(eventGui.Type) {
						default: break;
						case EVENT_GUI_CONTROL_StateChange: {
							cnst SChangeControlState stateChange = *(cnst SChangeControlState*)eventGui.Data.begin();
							if((stateChange.Set & GUI_CONTROL_FLAG_Action) && stateChange.Id == IdDecrease)
								return SetValue(gui, ValueCurrent - 1);
							else if((stateChange.Set & GUI_CONTROL_FLAG_Action) && stateChange.Id == IdIncrease)
								return SetValue(gui, ValueCurrent + 1);
							break;
						}
						}
						return 0;
					});
				}
			}
			return 0;
		}
	};

	tplt<tpnm _tValue>
	cid_t tunerCreate(SGUI & gui, STuner<_tValue> & tuner) {
		if_fail_fe(tuner.IdControl = controlCreate(gui));
		gui.Controls.Draw[tuner.IdControl].UseNewPalettes = false;
		if_fail_fe(tuner.IdDecrease = controlCreateChild(gui, tuner.IdControl));
		if_fail_fe(tuner.IdIncrease = controlCreateChild(gui, tuner.IdControl));
		SControlTable & controlTable = gui.Controls;
		controlTable.Placement[tuner.IdControl].Margin = {};
		for(::llc::s2_t iControl = tuner.IdDecrease; iControl < tuner.IdIncrease + 1; ++iControl) {
			SControlPlacement & controlButton = controlTable.Placement[iControl];
			controlButton.Align = (iControl == tuner.IdDecrease) ? ALIGN_CENTER_LEFT : ALIGN_CENTER_RIGHT;
			controlTable.Text[iControl].Text = (iControl == tuner.IdDecrease) ? "-" : "+";
			controlTable.Draw[iControl].UseNewPalettes = true;
			controlTable.Draw[iControl].ColorMode = GUI_COLOR_MODE_3D;
			controlTable.Constraints[iControl].AttachSizeToControl.y = (cid_t)iControl;
		}
		if_fail_fe(tuner.SetValue(gui, tuner.ValueCurrent));
		controlTable.Text[tuner.IdControl].Align = ALIGN_CENTER;
		return tuner.IdControl;
	}

	cid_t sliderCreate(SGUI & gui, SSlider & slider);
	err_t sliderSetValue(SGUI & gui, SSlider & slider, ::llc::s3_t value);
	err_t sliderUpdate(SGUI & gui, SInput & input, SSlider & slider);
	cid_t checkBoxCreate(SGUI & gui, SCheckBox & checkbox);
	err_t checkBoxUpdate(SGUI & gui, SCheckBox & checkbox);
}

#endif

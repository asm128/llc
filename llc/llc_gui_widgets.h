#include "llc_gui.h"
#include "llc_png.h"

#ifndef LLC_GUI_WIDGETS_H_23627
#define LLC_GUI_WIDGETS_H_23627

namespace llc {
	struct SCheckBox {
		cid_t IdControl = -1;
		bool Checked = false;
		::llc::img<::llc::bgra> ImageCrossBGRA = {};
		::llc::imgmonou3_t ImageCross = {};
	};

	struct SSlider {
		typedef ::llc::function<llc::err_t(::llc::vcsc_t & format, int64_t value, const ::llc::minmax<int64_t> & limits)> TCallback;
		cid_t IdControl = -1;
		cid_t IdButton = -1;
		bool Vertical = false;
		::llc::minmax<int64_t> ValueLimits = {0, 100};
		int64_t ValueCurrent = -1;
		sc_t ValueString[64] = {};
		TCallback FuncValueFormat = [](::llc::vcsc_t & format, int64_t, const ::llc::minmax<int64_t> &) mutable { format = ::llc::vcst_t("%lli"); return 0; };
		TCallback FuncGetString = [this](::llc::vcsc_t & inouts, int64_t value, const ::llc::minmax<int64_t> &) {
			inouts = {ValueString, (uint32_t)snprintf(ValueString, ::llc::size(ValueString) - 2, inouts.begin(), value)};
			return 0;
		};
	};

	tplt<tpnm _tValue>
	struct STuner {
		typedef ::llc::function<llc::err_t(::llc::vcsc_t & format, _tValue value, const ::llc::minmax<_tValue> & limits)> TCallback;
		cid_t IdControl = -1;
		cid_t IdDecrease = -1;
		cid_t IdIncrease = -1;
		::llc::minmax<_tValue> ValueLimits = {0, 0x7F};
		_tValue ValueCurrent = 0;
		sc_t ValueString[64] = {};
		TCallback FuncValueFormat = [this](::llc::vcsc_t & format, _tValue, const ::llc::minmax<_tValue> &) mutable { format = ::llc::vcst_t("%lli"); return 0; };
		TCallback FuncGetString = [this](::llc::vcsc_t & inouts, _tValue value, const ::llc::minmax<_tValue> &) {
			inouts = {ValueString, (uint32_t)snprintf(ValueString, ::llc::size(ValueString) - 2, inouts.begin(), value)};
			return 0;
		};

		llc::err_t SetValue(::llc::SGUI & gui, _tValue value) {
			if(value < ValueLimits.Min)
				value = ValueLimits.Min;
			else if(value > ValueLimits.Max)
				value = ValueLimits.Max;
			ValueCurrent = value;
			::llc::vcsc_t valueString;
			FuncValueFormat(valueString, value, ValueLimits);
			FuncGetString(valueString, ValueCurrent, ValueLimits);
			if_fail_fe(llc::controlTextSet(gui.Controls, IdControl, valueString));
			if_fail_fe(llc::controlMetricsInvalidate(gui.Controls,  IdControl));
			return 0;
		}

		llc::err_t Update(::llc::SGUI & gui, ::llc::view<const ::llc::pobj<::llc::SEventSystem>> eventsIn) {
			::llc::SControlTable & controlTable = gui.Controls;
			for(uint32_t iEvent = 0; iEvent < eventsIn.size(); ++iEvent) {
				if(eventsIn[iEvent]->Type == ::llc::SYSTEM_EVENT_GUI) {
					::llc::eventExtractAndHandle<::llc::EVENT_GUI_CONTROL>(*eventsIn[iEvent], [this, &gui, &controlTable](const ::llc::SEventView<::llc::EVENT_GUI_CONTROL> & eventGui) {
						switch(eventGui.Type) {
						default: break;
						case ::llc::EVENT_GUI_CONTROL_StateChange: {
							const ::llc::SChangeControlState stateChange = *(const ::llc::SChangeControlState*)eventGui.Data.begin();
							if((stateChange.Set & ::llc::GUI_CONTROL_FLAG_Action) && stateChange.Id == IdDecrease)
								return SetValue(gui, ValueCurrent - 1);
							else if((stateChange.Set & ::llc::GUI_CONTROL_FLAG_Action) && stateChange.Id == IdIncrease)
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
	::llc::cid_t tunerCreate(::llc::SGUI & gui, ::llc::STuner<_tValue> & tuner) {
		if_fail_fe(tuner.IdControl = ::llc::controlCreate(gui));
		gui.Controls.Draw[tuner.IdControl].UseNewPalettes = false;
		if_fail_fe(tuner.IdDecrease = ::llc::controlCreateChild(gui, tuner.IdControl));
		if_fail_fe(tuner.IdIncrease = ::llc::controlCreateChild(gui, tuner.IdControl));
		::llc::SControlTable & controlTable = gui.Controls;
		controlTable.Placement[tuner.IdControl].Margin = {};
		for(int32_t iControl = tuner.IdDecrease; iControl < tuner.IdIncrease + 1; ++iControl) {
			::llc::SControlPlacement & controlButton = controlTable.Placement[iControl];
			controlButton.Align = (iControl == tuner.IdDecrease) ? ::llc::ALIGN_CENTER_LEFT : ::llc::ALIGN_CENTER_RIGHT;
			controlTable.Text[iControl].Text = (iControl == tuner.IdDecrease) ? "-" : "+";
			controlTable.Draw[iControl].UseNewPalettes = true;
			controlTable.Draw[iControl].ColorMode = ::llc::GUI_COLOR_MODE_3D;
			controlTable.Constraints[iControl].AttachSizeToControl.y = (::llc::cid_t)iControl;
		}
		if_fail_fe(tuner.SetValue(gui, tuner.ValueCurrent));
		controlTable.Text[tuner.IdControl].Align = ::llc::ALIGN_CENTER;
		return tuner.IdControl;
	}

	::llc::cid_t sliderCreate(::llc::SGUI & gui, ::llc::SSlider & slider);
	llc::err_t sliderSetValue(::llc::SGUI & gui, ::llc::SSlider & slider, int64_t value);
	llc::err_t sliderUpdate(::llc::SGUI & gui, ::llc::SInput & input, ::llc::SSlider & slider);
	::llc::cid_t checkBoxCreate(::llc::SGUI & gui, ::llc::SCheckBox & checkbox);
	llc::err_t checkBoxUpdate(::llc::SGUI & gui, ::llc::SCheckBox & checkbox);
}

#endif

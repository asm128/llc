#include "llc_gui_json_control.h"
#include "llc_enum.h"
#include "llc_stdstring.h"
#include "llc_string_compose.h"

llc::err_t llc::json(cnst SControlState & input, asc_t & output) {
	cnst u2_t offset = output.size();
	if_fail_fe(output.push_back('{'));
	b8_t separator = false;
	if(input.Parent != CID_INVALID) {
		if_fail_fe(append_strings(output, "\"Parent\":", input.Parent));
		separator = true;
	}
	if(input.Flag) {
		if(separator)
			if_fail_fe(output.push_back(','));
		if_fail_fe(append_strings(output, "\"Flag\":["));
		cnst auto & registered = get_enum<GUI_CONTROL_FLAG>();
		cnst view<cnst GUI_CONTROL_FLAG> values = {registered.Values.begin(), registered.Values.size()};
		b8_t nameSeparator = false;
		if_fail_fe(values.for_each([&](cnst GUI_CONTROL_FLAG & value) -> err_t {
			if(0 == value || GUI_CONTROL_FLAG_Unused == value || false == bit_any(input.Flag, value))
				rtrn 0;
			if(nameSeparator)
				if_fail_fe(output.push_back(','));
			cnst vcst_t name = get_value_namev(value);
			cnst u2_t nameOffset = output.size() + 1;
			if_fail_fe(appendQuoted(output, name));
			vsc_t text = {output.begin() + nameOffset, name.size()};
			if_fail_fe(text.for_each([](sc_t & letter) -> err_t { rtrn toupper(letter); }));
			nameSeparator = true;
			rtrn 0;
		}));
		if_fail_fe(output.push_back(']'));
		separator = true;
	}
	if(input.Mask != GUI_CONTROL_FLAG_All) {
		if(separator)
			if_fail_fe(output.push_back(','));
		if_fail_fe(append_strings(output, "\"Mask\":", (u1_t)input.Mask));
	}
	if_fail_fe(output.push_back('}'));
	rtrn output.size() - offset;
}

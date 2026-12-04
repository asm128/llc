#include "llc_gui_json_control.h"
#include "llc_enum.h"
#include "llc_json.h"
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

llc::err_t llc::json(SControlState & output, vcst_c & input) {
	SJSONReader reader = {};
	if_fail_fe(jsonParse(reader, input, JSON_PARSE_STRICT));
	if_true_fe(0 == reader.Reader.Tree.size() || reader.Reader.Token[0].Type != JSON_TYPE_OBJECT);
	SControlState loaded = {};
	cnst err_t iParent = jsonObjectValueGet(reader, 0, "Parent");
	if(0 <= iParent) {
		if_true_fe(reader.Reader.Token[iParent].Type != JSON_TYPE_INTEGER);
		if_fail_fe(jsonObjectGetInteger(reader, iParent, loaded.Parent));
	}
	cnst err_t iFlag = jsonObjectValueGet(reader, 0, "Flag");
	if(0 <= iFlag) {
		if_true_fe(reader.Reader.Token[iFlag].Type != JSON_TYPE_ARRAY);
		cnst auto & registered = get_enum<GUI_CONTROL_FLAG>();
		cnst view<cnst vcst_t> names = {registered.Names.begin(), registered.Names.size()};
		if_fail_fe(reader.Reader.Tree[iFlag]->Children.for_each([&](cnst pobj<SJSONNode> & node) -> err_t {
			if_true_fe(node->Token->Type != JSON_TYPE_STRING);
			string name;
			if_fail_fe(jsonObjectGetString(reader, node->ObjectIndex, name));
			cnst err_t iName = names.find([&](cnst vcst_t & registeredName) -> b8_t {
				if(registeredName.size() != name.size())
					rtrn false;
				u2_t iLetter = 0;
				rtrn -1 == registeredName.find([&](sc_c & letter) -> b8_t {
					sc_t uppercase = letter;
					toupper(uppercase);
					rtrn uppercase != name[iLetter++];
				});
			});
			if_true_fe(iName < 0 || registered.Values[iName] == GUI_CONTROL_FLAG_Unused);
			loaded.Flag = (GUI_CONTROL_FLAG)(loaded.Flag | registered.Values[iName]);
			rtrn 0;
		}));
	}
	cnst err_t iMask = jsonObjectValueGet(reader, 0, "Mask");
	if(0 <= iMask) {
		if_true_fe(reader.Reader.Token[iMask].Type != JSON_TYPE_INTEGER);
		u1_t mask = {};
		if_fail_fe(jsonObjectGetInteger(reader, iMask, mask));
		loaded.Mask = (GUI_CONTROL_FLAG)mask;
	}
	output = loaded;
	rtrn input.size();
}

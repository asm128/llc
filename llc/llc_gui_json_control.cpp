#include "llc_gui_json_control.h"
#include "llc_json.h"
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

llc::err_t llc::json(SControlState & output, cnst SJSONReader & reader, u2_t iNode) {
	if_true_fe(iNode >= reader.Reader.Tree.size() || reader.Reader.Token[iNode].Type != JSON_TYPE_OBJECT);
	SControlState loaded = {};
	cnst err_t iParent = jsonObjectValueGet(reader, iNode, "Parent");
	if(0 <= iParent) {
		if_true_fe(reader.Reader.Token[iParent].Type != JSON_TYPE_INTEGER);
		if_fail_fe(jsonObjectGetInteger(reader, iParent, loaded.Parent));
	}
	cnst err_t iFlag = jsonObjectValueGet(reader, iNode, "Flag");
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
	cnst err_t iMask = jsonObjectValueGet(reader, iNode, "Mask");
	if(0 <= iMask) {
		if_true_fe(reader.Reader.Token[iMask].Type != JSON_TYPE_INTEGER);
		u1_t mask = {};
		if_fail_fe(jsonObjectGetInteger(reader, iMask, mask));
		loaded.Mask = (GUI_CONTROL_FLAG)mask;
	}
	output = loaded;
	rtrn iNode;
}

namespace {
	using namespace llc;

	static err_t jsonWriteString(asc_t & output, vcst_t text) {
		if_fail_fe(output.push_back('"'));
		stxp sc_t hex[] = "0123456789abcdef";
		if_fail_fe(text.for_each([&](sc_c & letter) -> err_t {
			cnst u0_t value = (u0_t)letter;
			if(value == '"' || value == '\\')
				rtrn append_strings(output, '\\', letter);
			if(value < 32)
				rtrn append_strings(output, "\\u00", hex[value >> 4], hex[value & 15]);
			rtrn output.push_back(letter);
		}));
		rtrn output.push_back('"');
	}
	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, view<cnst T> values);
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, view<T> values);
	tplt<tpnm T, u2_t N> static err_t jsonWriteValue(asc_t & output, cnst array_static<T, N> & values);
	tplt<tpnm T, u2_t N> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, array_static<T, N> & values);
	tplt<tpnm T, size_t N> static err_t jsonWriteValue(asc_t & output, cnst T (&values)[N]);
	tplt<tpnm T, size_t N> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, T (&values)[N]);

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, cnst T & value) {
		if constexpr(requires { append_string(output, value); })
			rtrn append_string(output, value);
		else
			rtrn llc::json(value, output);
	}
	static err_t jsonWriteValue(asc_t & output, vcst_t value) { rtrn jsonWriteString(output, value); }

	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, T & value) {
		if_true_fe(iNode >= reader.Reader.Tree.size());
		if constexpr(requires { jsonObjectGetBoolean(reader, iNode, value); }) {
			if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_BOOLEAN);
			rtrn jsonObjectGetBoolean(reader, iNode, value);
		}
		else if constexpr(requires { jsonObjectGetInteger(reader, iNode, value); }) {
			if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_INTEGER);
			rtrn jsonObjectGetInteger(reader, iNode, value);
		}
		else if constexpr(requires { jsonObjectGetDecimal(reader, iNode, value); }) {
			if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_DECIMAL && reader.Reader.Token[iNode].Type != JSON_TYPE_INTEGER);
			rtrn jsonObjectGetDecimal(reader, iNode, value);
		}
		else
			rtrn llc::json(value, reader, iNode);
	}
	static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, vcst_t & value) {
		if_true_fe(iNode >= reader.Reader.Tree.size() || reader.Reader.Token[iNode].Type != JSON_TYPE_STRING);
		value = reader.Reader.View[iNode];
		rtrn iNode;
	}

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, cnst n2<T> & value) {
		if_fail_fe(output.push_back('['));
		if_fail_fe(jsonWriteValue(output, value.x));
		if_fail_fe(output.push_back(','));
		if_fail_fe(jsonWriteValue(output, value.y));
		rtrn output.push_back(']');
	}
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, n2<T> & value) {
		if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_ARRAY || jsonArraySize(reader, iNode) != 2);
		T x = {}, y = {};
		err_t child = jsonArrayValueGet(reader, iNode, 0);
		if_fail_fe(child);
		if_fail_fe(jsonReadValue(reader, child, x));
		if_fail_fe(child = jsonArrayValueGet(reader, iNode, 1));
		if_fail_fe(jsonReadValue(reader, child, y));
		value = {x, y};
		rtrn iNode;
	}

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, cnst rect<T> & value) {
		if_fail_fe(output.push_back('['));
		if_fail_fe(append_strings(output, value.Left, ',', value.Top, ',', value.Right, ',', value.Bottom));
		rtrn output.push_back(']');
	}
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, rect<T> & value) {
		if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_ARRAY || jsonArraySize(reader, iNode) != 4);
		T values[4] = {};
		view<T> target = values;
		u2_t index = 0;
		if_fail_fe(target.for_each([&](T & item) -> err_t {
			err_t child = jsonArrayValueGet(reader, iNode, index++);
			if_fail_fe(child);
			rtrn jsonReadValue(reader, child, item);
		}));
		value = {values[0], values[1], values[2], values[3]};
		rtrn iNode;
	}

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, cnst rect2<T> & value) {
		if_fail_fe(output.push_back('['));
		if_fail_fe(jsonWriteValue(output, value.Offset));
		if_fail_fe(output.push_back(','));
		if_fail_fe(jsonWriteValue(output, value.Size));
		rtrn output.push_back(']');
	}
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, rect2<T> & value) {
		if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_ARRAY || jsonArraySize(reader, iNode) != 2);
		err_t child = jsonArrayValueGet(reader, iNode, 0);
		if_fail_fe(child);
		if_fail_fe(jsonReadValue(reader, child, value.Offset));
		if_fail_fe(child = jsonArrayValueGet(reader, iNode, 1));
		if_fail_fe(jsonReadValue(reader, child, value.Size));
		rtrn iNode;
	}

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, cnst minmax<n2<T>> & value) {
		if_fail_fe(output.push_back('['));
		if_fail_fe(jsonWriteValue(output, value.Min));
		if_fail_fe(output.push_back(','));
		if_fail_fe(jsonWriteValue(output, value.Max));
		rtrn output.push_back(']');
	}
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, minmax<n2<T>> & value) {
		if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_ARRAY || jsonArraySize(reader, iNode) != 2);
		err_t child = jsonArrayValueGet(reader, iNode, 0);
		if_fail_fe(child);
		if_fail_fe(jsonReadValue(reader, child, value.Min));
		if_fail_fe(child = jsonArrayValueGet(reader, iNode, 1));
		if_fail_fe(jsonReadValue(reader, child, value.Max));
		rtrn iNode;
	}

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, cnst tri2<T> & value) {
		if_fail_fe(output.push_back('['));
		if_fail_fe(jsonWriteValue(output, value.A));
		if_fail_fe(output.push_back(','));
		if_fail_fe(jsonWriteValue(output, value.B));
		if_fail_fe(output.push_back(','));
		if_fail_fe(jsonWriteValue(output, value.C));
		rtrn output.push_back(']');
	}
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, tri2<T> & value) {
		if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_ARRAY || jsonArraySize(reader, iNode) != 3);
		err_t child = jsonArrayValueGet(reader, iNode, 0);
		if_fail_fe(child);
		if_fail_fe(jsonReadValue(reader, child, value.A));
		if_fail_fe(child = jsonArrayValueGet(reader, iNode, 1));
		if_fail_fe(jsonReadValue(reader, child, value.B));
		if_fail_fe(child = jsonArrayValueGet(reader, iNode, 2));
		if_fail_fe(jsonReadValue(reader, child, value.C));
		rtrn iNode;
	}

	tplt<tpnm T> static err_t jsonWriteValue(asc_t & output, view<cnst T> values) {
		if_fail_fe(output.push_back('['));
		b8_t separator = false;
		if_fail_fe(values.for_each([&](cnst T & value) -> err_t {
			if(separator)
				if_fail_fe(output.push_back(','));
			if_fail_fe(jsonWriteValue(output, value));
			separator = true;
			rtrn 0;
		}));
		rtrn output.push_back(']');
	}
	tplt<tpnm T> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, view<T> values) {
		if_true_fe(reader.Reader.Token[iNode].Type != JSON_TYPE_ARRAY || jsonArraySize(reader, iNode) != (err_t)values.size());
		u2_t index = 0;
		if_fail_fe(values.for_each([&](T & value) -> err_t {
			err_t child = jsonArrayValueGet(reader, iNode, index++);
			if_fail_fe(child);
			rtrn jsonReadValue(reader, child, value);
		}));
		rtrn iNode;
	}
	tplt<tpnm T, u2_t N> static err_t jsonWriteValue(asc_t & output, cnst array_static<T, N> & values) { rtrn jsonWriteValue(output, view<cnst T>{values.begin(), N}); }
	tplt<tpnm T, u2_t N> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, array_static<T, N> & values) { rtrn jsonReadValue(reader, iNode, view<T>{values.begin(), N}); }
	tplt<tpnm T, size_t N> static err_t jsonWriteValue(asc_t & output, cnst T (&values)[N]) { rtrn jsonWriteValue(output, view<cnst T>{values, (u2_t)N}); }
	tplt<tpnm T, size_t N> static err_t jsonReadValue(cnst SJSONReader & reader, u2_t iNode, T (&values)[N]) { rtrn jsonReadValue(reader, iNode, view<T>{values, (u2_t)N}); }

	tplt<tpnm T> static err_t jsonWriteField(asc_t & output, vcst_t name, cnst T & value, cnst T & defaults, b8_t & separator) {
		asc_t encoded = {}, defaultEncoded = {};
		if_fail_fe(jsonWriteValue(encoded, value));
		if_fail_fe(jsonWriteValue(defaultEncoded, defaults));
		if(vcst_t{encoded.begin(), encoded.size()} == vcst_t{defaultEncoded.begin(), defaultEncoded.size()})
			rtrn 0;
		if(separator)
			if_fail_fe(output.push_back(','));
		if_fail_fe(append_strings(output, '"', name, "\":"));
		if_fail_fe(output.append(vcst_t{encoded.begin(), encoded.size()}));
		separator = true;
		rtrn 1;
	}
	tplt<tpnm T> static err_t jsonReadField(cnst SJSONReader & reader, u2_t iNode, vcst_t name, T & value) {
		cnst err_t child = jsonObjectValueGet(reader, iNode, name);
		if(child < 0)
			rtrn 0;
		if_fail_fe(jsonReadValue(reader, child, value));
		rtrn 1;
	}
	static err_t jsonBeginObject(cnst SJSONReader & reader, u2_t iNode) {
		if_true_fe(iNode >= reader.Reader.Tree.size() || reader.Reader.Token[iNode].Type != JSON_TYPE_OBJECT);
		rtrn 0;
	}
}

#define LLC_GUI_JSON_SAVE_BEGIN(TYPE) cnst u2_t offset = output.size(); cnst TYPE defaults = {}; b8_t separator = false; if_fail_fe(output.push_back('{'))
#define LLC_GUI_JSON_SAVE_FIELD(FIELD) if_fail_fe(jsonWriteField(output, #FIELD, input.FIELD, defaults.FIELD, separator))
#define LLC_GUI_JSON_SAVE_END() if_fail_fe(output.push_back('}')); rtrn output.size() - offset
#define LLC_GUI_JSON_LOAD_BEGIN(TYPE) if_fail_fe(jsonBeginObject(reader, iNode)); TYPE loaded = {}
#define LLC_GUI_JSON_LOAD_FIELD(FIELD) if_fail_fe(jsonReadField(reader, iNode, #FIELD, loaded.FIELD))
#define LLC_GUI_JSON_LOAD_END() output = loaded; rtrn iNode

llc::err_t llc::json(cnst SControlPlacement & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlPlacement);
	LLC_GUI_JSON_SAVE_FIELD(Area);
	LLC_GUI_JSON_SAVE_FIELD(Margin);
	LLC_GUI_JSON_SAVE_FIELD(Border);
	cnst u1_t align = (u1_t)input.Align, defaultAlign = (u1_t)defaults.Align;
	if_fail_fe(jsonWriteField(output, "Align", align, defaultAlign, separator));
	cnst u0_t relativeBorder = (u0_t)input.RelativeBorderSize, defaultRelativeBorder = (u0_t)defaults.RelativeBorderSize;
	cnst u0_t relativeMargin = (u0_t)input.RelativeMarginSize, defaultRelativeMargin = (u0_t)defaults.RelativeMarginSize;
	if_fail_fe(jsonWriteField(output, "RelativeBorderSize", relativeBorder, defaultRelativeBorder, separator));
	if_fail_fe(jsonWriteField(output, "RelativeMarginSize", relativeMargin, defaultRelativeMargin, separator));
	cnst u1_t relativeMetrics = (u1_t)input.RelativeMetrics, defaultRelativeMetrics = (u1_t)defaults.RelativeMetrics;
	if_fail_fe(jsonWriteField(output, "RelativeMetrics", relativeMetrics, defaultRelativeMetrics, separator));
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlPlacement & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlPlacement);
	LLC_GUI_JSON_LOAD_FIELD(Area);
	LLC_GUI_JSON_LOAD_FIELD(Margin);
	LLC_GUI_JSON_LOAD_FIELD(Border);
	u1_t align = (u1_t)loaded.Align, relativeMetrics = (u1_t)loaded.RelativeMetrics;
	u0_t relativeBorder = {}, relativeMargin = {};
	if_fail_fe(jsonReadField(reader, iNode, "Align", align));
	if_fail_fe(jsonReadField(reader, iNode, "RelativeBorderSize", relativeBorder));
	if_fail_fe(jsonReadField(reader, iNode, "RelativeMarginSize", relativeMargin));
	if_fail_fe(jsonReadField(reader, iNode, "RelativeMetrics", relativeMetrics));
	loaded.Align = (ALIGN)align;
	loaded.RelativeBorderSize = (GUI_CONTROL_LIMIT)relativeBorder;
	loaded.RelativeMarginSize = (GUI_CONTROL_LIMIT)relativeMargin;
	loaded.RelativeMetrics = (GUI_CONTROL_METRICS_FLAG)relativeMetrics;
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlDraw & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlDraw);
	cnst u0_t colorMode = input.ColorMode, frameOut = input.FrameOut, noBorder = input.NoBorder, noClient = input.NoClient;
	cnst u0_t zero = 0;
	if_fail_fe(jsonWriteField(output, "ColorMode", colorMode, zero, separator));
	if_fail_fe(jsonWriteField(output, "FrameOut", frameOut, zero, separator));
	if_fail_fe(jsonWriteField(output, "NoBorder", noBorder, zero, separator));
	if_fail_fe(jsonWriteField(output, "NoClient", noClient, zero, separator));
	LLC_GUI_JSON_SAVE_FIELD(UseNewPalettes);
	LLC_GUI_JSON_SAVE_FIELD(ColorTheme);
	LLC_GUI_JSON_SAVE_FIELD(Palettes);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlDraw & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlDraw);
	u0_t colorMode = {}, frameOut = {}, noBorder = {}, noClient = {};
	if_fail_fe(jsonReadField(reader, iNode, "ColorMode", colorMode));
	if_fail_fe(jsonReadField(reader, iNode, "FrameOut", frameOut));
	if_fail_fe(jsonReadField(reader, iNode, "NoBorder", noBorder));
	if_fail_fe(jsonReadField(reader, iNode, "NoClient", noClient));
	if_true_fe(colorMode > 3 || frameOut > 1 || noBorder > 1 || noClient > 1);
	loaded.ColorMode = colorMode;
	loaded.FrameOut = frameOut;
	loaded.NoBorder = noBorder;
	loaded.NoClient = noClient;
	b8_t useNewPalettes = {};
	if_fail_fe(jsonReadField(reader, iNode, "UseNewPalettes", useNewPalettes));
	loaded.UseNewPalettes = useNewPalettes;
	LLC_GUI_JSON_LOAD_FIELD(ColorTheme);
	LLC_GUI_JSON_LOAD_FIELD(Palettes);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlRectangle & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlRectangle);
	LLC_GUI_JSON_SAVE_FIELD(Local);
	LLC_GUI_JSON_SAVE_FIELD(Global);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlRectangle & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlRectangle);
	LLC_GUI_JSON_LOAD_FIELD(Local);
	LLC_GUI_JSON_LOAD_FIELD(Global);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlArea & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlArea);
	LLC_GUI_JSON_SAVE_FIELD(Total);
	LLC_GUI_JSON_SAVE_FIELD(Client);
	LLC_GUI_JSON_SAVE_FIELD(Text);
	LLC_GUI_JSON_SAVE_FIELD(Rectangles);
	LLC_GUI_JSON_SAVE_FIELD(Triangles);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlArea & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlArea);
	LLC_GUI_JSON_LOAD_FIELD(Total);
	LLC_GUI_JSON_LOAD_FIELD(Client);
	LLC_GUI_JSON_LOAD_FIELD(Text);
	LLC_GUI_JSON_LOAD_FIELD(Rectangles);
	LLC_GUI_JSON_LOAD_FIELD(Triangles);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlRectangleGPU & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlRectangleGPU);
	LLC_GUI_JSON_SAVE_FIELD(Local);
	LLC_GUI_JSON_SAVE_FIELD(Global);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlRectangleGPU & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlRectangleGPU);
	LLC_GUI_JSON_LOAD_FIELD(Local);
	LLC_GUI_JSON_LOAD_FIELD(Global);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlAreaGPU & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlAreaGPU);
	LLC_GUI_JSON_SAVE_FIELD(Total);
	LLC_GUI_JSON_SAVE_FIELD(Client);
	LLC_GUI_JSON_SAVE_FIELD(Text);
	LLC_GUI_JSON_SAVE_FIELD(Rectangles);
	LLC_GUI_JSON_SAVE_FIELD(Triangles);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlAreaGPU & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlAreaGPU);
	LLC_GUI_JSON_LOAD_FIELD(Total);
	LLC_GUI_JSON_LOAD_FIELD(Client);
	LLC_GUI_JSON_LOAD_FIELD(Text);
	LLC_GUI_JSON_LOAD_FIELD(Rectangles);
	LLC_GUI_JSON_LOAD_FIELD(Triangles);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlAttachId & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlAttachId);
	cnst s1_t idControl = input.IdControl, defaultIdControl = defaults.IdControl;
	cnst s1_t total = input.Total, defaultTotal = defaults.Total;
	if_fail_fe(jsonWriteField(output, "IdControl", idControl, defaultIdControl, separator));
	if_fail_fe(jsonWriteField(output, "Total", total, defaultTotal, separator));
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlAttachId & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlAttachId);
	s1_t idControl = {};
	s1_t total = {};
	if_fail_fe(jsonReadField(reader, iNode, "IdControl", idControl));
	if_fail_fe(jsonReadField(reader, iNode, "Total", total));
	if_true_fe(idControl < -16384 || idControl > 16383 || (total != 0 && total != -1));
	loaded.IdControl = idControl;
	loaded.Total = total;
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlConstraints & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlConstraints);
	LLC_GUI_JSON_SAVE_FIELD(AttachSizeToControl);
	LLC_GUI_JSON_SAVE_FIELD(AttachSizeToText);
	LLC_GUI_JSON_SAVE_FIELD(DockToControl);
	LLC_GUI_JSON_SAVE_FIELD(LockToControl);
	LLC_GUI_JSON_SAVE_FIELD(SizeMinMax);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlConstraints & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlConstraints);
	LLC_GUI_JSON_LOAD_FIELD(AttachSizeToControl);
	LLC_GUI_JSON_LOAD_FIELD(AttachSizeToText);
	LLC_GUI_JSON_LOAD_FIELD(DockToControl);
	LLC_GUI_JSON_LOAD_FIELD(LockToControl);
	LLC_GUI_JSON_LOAD_FIELD(SizeMinMax);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlText & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlText);
	LLC_GUI_JSON_SAVE_FIELD(Text);
	cnst u1_t align = (u1_t)input.Align, defaultAlign = (u1_t)defaults.Align;
	if_fail_fe(jsonWriteField(output, "Align", align, defaultAlign, separator));
	LLC_GUI_JSON_SAVE_FIELD(FontSelected);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlText & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlText);
	LLC_GUI_JSON_LOAD_FIELD(Text);
	u1_t align = (u1_t)loaded.Align;
	if_fail_fe(jsonReadField(reader, iNode, "Align", align));
	loaded.Align = (ALIGN)align;
	LLC_GUI_JSON_LOAD_FIELD(FontSelected);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlTheme & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlTheme);
	LLC_GUI_JSON_SAVE_FIELD(ColorCombos);
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlTheme & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlTheme);
	LLC_GUI_JSON_LOAD_FIELD(ColorCombos);
	LLC_GUI_JSON_LOAD_END();
}

llc::err_t llc::json(cnst SControlImage & input, asc_t & output) {
	LLC_GUI_JSON_SAVE_BEGIN(SControlImage);
	cnst n2u2_t imageSize = input.Image.metrics(), defaultImageSize = {};
	if_fail_fe(jsonWriteField(output, "ImageSize", imageSize, defaultImageSize, separator));
	LLC_GUI_JSON_SAVE_FIELD(ImageOffset);
	LLC_GUI_JSON_SAVE_FIELD(ImageAlign);
	cnst u0_t invertX = input.ImageInvertX, invertY = input.ImageInvertY, rotation = input.Rotation, zero = 0;
	if_fail_fe(jsonWriteField(output, "ImageInvertX", invertX, zero, separator));
	if_fail_fe(jsonWriteField(output, "ImageInvertY", invertY, zero, separator));
	if_fail_fe(jsonWriteField(output, "Rotation", rotation, zero, separator));
	LLC_GUI_JSON_SAVE_END();
}
llc::err_t llc::json(SControlImage & output, cnst SJSONReader & reader, u2_t iNode) {
	LLC_GUI_JSON_LOAD_BEGIN(SControlImage);
	n2u2_t imageSize = {};
	if_fail_fe(jsonReadField(reader, iNode, "ImageSize", imageSize));
	LLC_GUI_JSON_LOAD_FIELD(ImageOffset);
	LLC_GUI_JSON_LOAD_FIELD(ImageAlign);
	u0_t invertX = {}, invertY = {}, rotation = {};
	if_fail_fe(jsonReadField(reader, iNode, "ImageInvertX", invertX));
	if_fail_fe(jsonReadField(reader, iNode, "ImageInvertY", invertY));
	if_fail_fe(jsonReadField(reader, iNode, "Rotation", rotation));
	if_true_fe(invertX > 1 || invertY > 1 || rotation > 3);
	loaded.ImageInvertX = invertX;
	loaded.ImageInvertY = invertY;
	loaded.Rotation = rotation;
	output = loaded;
	if_fail_fe(output.Temp.resize(imageSize));
	output.Image = output.Temp.Color.View;
	rtrn iNode;
}

#undef LLC_GUI_JSON_SAVE_BEGIN
#undef LLC_GUI_JSON_SAVE_FIELD
#undef LLC_GUI_JSON_SAVE_END
#undef LLC_GUI_JSON_LOAD_BEGIN
#undef LLC_GUI_JSON_LOAD_FIELD
#undef LLC_GUI_JSON_LOAD_END

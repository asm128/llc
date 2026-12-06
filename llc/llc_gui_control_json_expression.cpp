#include "llc_gui_control_json_expression.h"
#include "llc_append_json.h"
#include "llc_ctti_stct_json.h"
#include "llc_json_expression.h"

sttc ::llc::err_t controlTableScriptResolveNode(cnst ::llc::SJSONReader & source, ::llc::u2_t iSource, cnst ::llc::SJSONReader & values, ::llc::u2_t iValues, ::llc::string & output);

sttc ::llc::err_t controlTableFrameworkEventPost(::llc::SControlTable & controls, cnst ::llc::SJSONReader & source) {
	cnst ::llc::err_t iFramework = ::llc::jsonObjectValueGet(source, 0, "framework");
	if(0 > iFramework)
		rtrn 0;
	cnst ::llc::err_t iEvent = ::llc::jsonObjectValueGet(source, (::llc::u2_t)iFramework, "event");
	if(0 > iEvent)
		rtrn 0;
	cnst ::llc::err_t iType = ::llc::jsonObjectValueGet(source, (::llc::u2_t)iEvent, "Type");
	if_fail_fe(iType);
	::llc::u0_t eventType = {};
	if_fail_fe(::llc::cttiValueLoad(source, (::llc::u2_t)iType, eventType));
	::llc::au0_t eventData = {};
	cnst ::llc::err_t iData = ::llc::jsonObjectValueGet(source, (::llc::u2_t)iEvent, "Data");
	if(0 <= iData)
		if_fail_fe(::llc::cttiValueLoad(source, (::llc::u2_t)iData, eventData));
	rtrn ::llc::eventEnqueueChild(controls.EventQueue, ::llc::EVENT_SYSTEM_Framework, eventType, ::llc::vcu0_t{eventData});
}

llc::err_t llc::controlTableScriptUpdate(SControlTable & controls) {
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl) {
		if(false == controls.States[iControl].IsAction())
			continue;
		cnst vcst_t identifier = controls.Identifier[iControl];
		cnst vcst_t script = controls.Script[iControl];
		if(script.size())
			if_fail_fef(controlTableScriptRun(controls, (cid_t)iControl), "iControl:%u, Identifier:%.*s, Script:%.*s", iControl, LLC_VIEW_ARGS(identifier), LLC_VIEW_ARGS(script));
	}
	rtrn 0;
}

llc::err_t llc::controlTableScriptRun(SControlTable & controls, vcst_t jsonExpression) {
	SJSONReader source = {};
	if_fail_fef(jsonParse(source, jsonExpression), "Script:%.*s", LLC_VIEW_ARGS(jsonExpression));
	string valuesJSON = {};
	if_fail_fe(controlTableJSONSave(controls, valuesJSON));
	SJSONReader values = {};
	if_fail_fef(jsonParse(values, valuesJSON), "ValuesSize:%u", valuesJSON.size());
	string patchJSON = {};
	if_fail_fef(::controlTableScriptResolveNode(source, 0, values, 0, patchJSON), "Script:%.*s", LLC_VIEW_ARGS(jsonExpression));
	SJSONReader patch = {};
	if_fail_fef(jsonParse(patch, patchJSON), "Patch:%.*s", LLC_VIEW_ARGS(patchJSON));
	if_fail_fef(controlTableJSONLoad(controls, patch), "Patch:%.*s", LLC_VIEW_ARGS(patchJSON));
	if_fail_fef(::controlTableFrameworkEventPost(controls, patch), "Patch:%.*s", LLC_VIEW_ARGS(patchJSON));
	rtrn 0;
}

llc::err_t llc::controlTableScriptRun(SControlTable & controls, cid_t iControl) {
	if_true_fef(controlInvalid(controls, iControl), "iControl:%i", iControl);
	cnst vcst_t script = controls.Script[iControl];
	if(0 == script.size())
		rtrn 0;
	rtrn controlTableScriptRun(controls, script);
}

sttc ::llc::err_t controlTableScriptResolveNode(cnst ::llc::SJSONReader & source, ::llc::u2_t iSource, cnst ::llc::SJSONReader & values, ::llc::u2_t iValues, ::llc::string & output) {
	if_true_fe(iSource >= source.Token.size());
	cnst ::llc::JSON_TYPE type = source.Token[iSource].Type;
	if(::llc::JSON_TYPE_OBJECT == type) {
		if_fail_fe(output.push_back('{'));
		cnst ::llc::SJSONNode & node = *source.Tree[iSource];
		for(::llc::u2_t iChild = 0; iChild < node.Children.size(); iChild += 2) {
			::llc::vcst_t key = {};
			if_fail_fe(::llc::jsonObjectGetString(source, (::llc::u2_t)node.Children[iChild]->ObjectIndex, key));
			if_fail_fe(::llc::appendOpenKey(output, key, 0 != iChild));
			if_fail_fe(::controlTableScriptResolveNode(source, (::llc::u2_t)node.Children[iChild + 1]->ObjectIndex, values, iValues, output));
		}
		rtrn output.push_back('}');
	}
	if(::llc::JSON_TYPE_ARRAY == type) {
		if_fail_fe(output.push_back('['));
		cnst ::llc::SJSONNode & node = *source.Tree[iSource];
		for(::llc::u2_t iChild = 0; iChild < node.Children.size(); ++iChild) {
			if(iChild) if_fail_fe(output.push_back(','));
			if_fail_fe(::controlTableScriptResolveNode(source, (::llc::u2_t)node.Children[iChild]->ObjectIndex, values, iValues, output));
		}
		rtrn output.push_back(']');
	}
	if(::llc::JSON_TYPE_STRING == type) {
		::llc::vcst_t format = {};
		if_fail_fe(::llc::jsonObjectGetString(source, iSource, format));
		if(format.size() >= 2 && '{' == format[0] && '}' == format[format.size() - 1]) {
			::llc::vcst_t expression = {format.begin() + 1, format.size() - 2};
			::llc::vcst_t resolved = {};
			cnst ::llc::err_t iResolved = ::llc::jsonExpressionResolve(expression, values, iValues, resolved);
			if_true_fe(-1 == iResolved);
			if((::llc::u2_t)iResolved < values.Token.size() && ::llc::JSON_TYPE_STRING == values.Token[iResolved].Type)
				rtrn ::llc::appendJSONString(output, resolved);
			rtrn output.append(resolved);
		}
		::llc::string formatted = {};
		if_fail_fe(::llc::jsonStringFormat(format, values, iValues, formatted));
		rtrn ::llc::appendJSONString(output, formatted);
	}
	rtrn ::llc::jsonWrite(source.Tree[iSource], source.View, output);
}

#include "llc_gui_control_json.h"
#include "llc_ctti_stct_json.h"

#include "llc_array.h"
#include "llc_append_json.h"

LLC_USING_TYPEINT();
LLC_USING_ARRAY();

usns llc;

sttc ::llc::err_t controlJSONSave(::llc::string & output, cnst ::llc::SControlTable & controls, ::llc::cid_t iControl);

sttc ::llc::err_t controlEventQueueJSONSave(::llc::string & output, cnst ::llc::apobj<::llc::SEventSystem> & events, ::llc::b8_t & separator) {
	if_fail_fe(::llc::appendOpenKey(output, "EventQueue", separator));
	if_fail_fe(output.push_back('['));
	for(::llc::u2_t iEvent = 0; iEvent < events.size(); ++iEvent) {
		if(iEvent)
			if_fail_fe(output.push_back(','));
		cnst ::llc::SEventSystem empty = {};
		if_fail_fe(::llc::cttiValueSave(output, events[iEvent] ? *events[iEvent] : empty));
	}
	if_fail_fe(output.push_back(']'));
	separator = true;
	rtrn 0;
}

sttc ::llc::err_t controlChildrenJSONSave(::llc::string & output, cnst ::llc::SControlTable & controls, ::llc::cid_t iControl, b8_t & separator) {
	cnst ::llc::acid & children = controls.Children[iControl];
	for(::llc::u2_t iChild = 0; iChild < children.size(); ++iChild) {
		cnst ::llc::cid_t idChild = children[iChild];
		if(controls.States.size() <= (::llc::u2_t)idChild)
			continue;
		cnst ::llc::vcst_t identifier = controls.Identifier[idChild];
		if(identifier.size()) {
			if_fail_fe(::llc::appendOpenKey(output, identifier, separator));
			if_fail_fe(::controlJSONSave(output, controls, idChild));
			separator = true;
		}
		else
			if_fail_fe(::controlChildrenJSONSave(output, controls, idChild, separator));
	}
	rtrn 0;
}

tplt<tpnm T>
sttc llc::err_t guiComponentJSONSave(::llc::string & output, ::llc::vcst_t name, cnst T & component, b8_t & separator) {
	if_fail_fe(::llc::appendOpenKey(output, name, separator));
	if_fail_fe(::llc::cttiValueSave(output, component));
	separator = true;
	rtrn 0;
}

tplt<tpnm T>
sttc llc::err_t guiComponentJSONSaveDelta(::llc::string & output, ::llc::vcst_t name, cnst T & component, cnst T & defaults, b8_t & separator) {
	::llc::string valueJSON = {};
	cnst ::llc::err_t delta = ::llc::cttiValueSaveDelta(valueJSON, component, defaults);
	if_fail_fe(delta);
	if(0 == delta)
		rtrn 0;
	if_fail_fe(::llc::appendOpenKey(output, name, separator));
	if_fail_fe(output.append(valueJSON));
	separator = true;
	rtrn 1;
}

sttc ::llc::err_t controlJSONSave(::llc::string & output, cnst ::llc::SControlTable & controls, ::llc::cid_t iControl) {
	if_fail_fe(output.push_back('{'));
	b8_t separator = false;
	if_fail_fe(::llc::appendOpenKey(output, "Id"));
	if_fail_fe(::llc::cttiValueSave(output, iControl));
	separator = true;
	if_fail_fe(::guiComponentJSONSave(output, "State", controls.States[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "TextState", controls.TextState[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "Constraints", controls.Constraints[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "Placement", controls.Placement[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "Area", controls.Area[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "Draw", controls.Draw[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "Text", controls.Text[iControl], separator));
	if_fail_fe(::guiComponentJSONSave(output, "Script", controls.Script[iControl], separator));
	if_fail_fe(::controlChildrenJSONSave(output, controls, iControl, separator));
	rtrn output.push_back('}');
}

sttc ::llc::err_t controlTreeJSONSave(::llc::string & output, cnst ::llc::SControlTable & controls, ::llc::cid_t iControl, ::llc::b8_t & separator) {
	if_true_fef(controls.States.size() <= (::llc::u2_t)iControl, "iControl:%i", iControl);
	cnst ::llc::vcst_t identifier = controls.Identifier[iControl];
	if_true_fef(0 == identifier.size(), "iControl:%i", iControl);
	::llc::u2_c offset = output.size();
	if_fail_fe(::llc::appendOpenKey(output, identifier, separator));
	if_fail_fe(::controlJSONSave(output, controls, iControl));
	separator = true;
	rtrn output.size() - offset;
}

sttc b8_t controlHasIdentifiedAncestor(cnst ::llc::SControlTable & controls, ::llc::cid_t iControl) {
	for(::llc::cid_t iParent = controls.States[iControl].Parent; (::llc::u2_t)iParent < controls.States.size(); iParent = controls.States[iParent].Parent)
		if(controls.Identifier[iParent].size())
			rtrn true;
	rtrn false;
}

llc::err_t	llc::controlTableJSONSave	(cnst SControlTable & controls, string & outputJsonString) {
	u2_c offset = outputJsonString.size();
	if_fail_fe(outputJsonString.push_back('{'));
	b8_t separator = false;
	if_fail_fe(::controlEventQueueJSONSave(outputJsonString, controls.EventQueue, separator));
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl) {
		if(0 == controls.Identifier[iControl].size() || ::controlHasIdentifiedAncestor(controls, (cid_t)iControl))
			continue;
		if_fail_fe(::controlTreeJSONSave(outputJsonString, controls, (cid_t)iControl, separator));
	}
	if_fail_fe(outputJsonString.push_back('}'));
	rtrn outputJsonString.size() - offset;
}

tplt<tpnm T>
sttc ::llc::err_t guiComponentJSONLoad(cnst ::llc::SJSONReader & input, ::llc::u2_t iNode, ::llc::vcst_t name, T & component) {
	cnst ::llc::err_t iComponent = ::llc::jsonObjectValueGet(input, iNode, name);
	if(0 > iComponent)
		rtrn 0;
	if_fail_fe(::llc::cttiValueLoad(input, (::llc::u2_t)iComponent, component));
	rtrn 1;
}

sttc ::llc::err_t controlEventQueueJSONLoad(cnst ::llc::SJSONReader & input, ::llc::u2_t iNode, ::llc::apobj<::llc::SEventSystem> & events) {
	cnst ::llc::err_t iEvents = ::llc::jsonObjectValueGet(input, iNode, "EventQueue");
	if(0 > iEvents)
		rtrn 0;
	if_true_fe(input.Token[iEvents].Type != ::llc::JSON_TYPE_ARRAY);
	cnst ::llc::SJSONNode & node = *input.Tree[iEvents];
	events.clear();
	if_fail_fe(events.resize(node.Children.size()));
	for(::llc::u2_t iEvent = 0; iEvent < events.size(); ++iEvent) {
		cnst ::llc::u2_t iEventNode = (::llc::u2_t)node.Children[iEvent]->ObjectIndex;
		if_fail_fe(::llc::cttiValueLoad(input, iEventNode, *events[iEvent]));
	}
	rtrn 1;
}

sttc ::llc::err_t controlJSONLoad(::llc::SControlTable & controls, ::llc::cid_t iControl, cnst ::llc::SJSONReader & input, ::llc::u2_t iNode);

sttc ::llc::err_t controlChildrenJSONLoad(::llc::SControlTable & controls, ::llc::cid_t iControl, cnst ::llc::SJSONReader & input, ::llc::u2_t iNode) {
	cnst ::llc::acid & children = controls.Children[iControl];
	for(::llc::u2_t iChild = 0; iChild < children.size(); ++iChild) {
		cnst ::llc::cid_t idChild = children[iChild];
		if(controls.States.size() <= (::llc::u2_t)idChild)
			continue;
		cnst ::llc::vcst_t identifier = controls.Identifier[idChild];
		if(identifier.size()) {
			cnst ::llc::err_t iChildNode = ::llc::jsonObjectValueGet(input, iNode, identifier);
			if(0 <= iChildNode)
				if_fail_fe(::controlJSONLoad(controls, idChild, input, (::llc::u2_t)iChildNode));
		}
		else
			if_fail_fe(::controlChildrenJSONLoad(controls, idChild, input, iNode));
	}
	rtrn 0;
}

sttc ::llc::err_t controlJSONLoad(::llc::SControlTable & controls, ::llc::cid_t iControl, cnst ::llc::SJSONReader & input, ::llc::u2_t iNode) {
	::llc::err_t loaded = 0;
	::llc::SControlState state = controls.States[iControl];
	::llc::err_t loadedState = ::guiComponentJSONLoad(input, iNode, "State", state);
	if_fail_fe(loadedState);
	if(loadedState) {
		cnst ::llc::cid_t oldParent = controls.States[iControl].Parent;
		if(state.Parent != oldParent)
			if_fail_fe(::llc::controlSetParent(controls, iControl, state.Parent));
		controls.States[iControl] = state;
		++loaded;
	}
	::llc::err_t result = ::guiComponentJSONLoad(input, iNode, "TextState", controls.TextState[iControl]);
	if_fail_fe(result); loaded += result;
	result = ::guiComponentJSONLoad(input, iNode, "Constraints", controls.Constraints[iControl]);
	if_fail_fe(result); loaded += result;
	result = ::guiComponentJSONLoad(input, iNode, "Placement", controls.Placement[iControl]);
	if_fail_fe(result); loaded += result;
	result = ::guiComponentJSONLoad(input, iNode, "Area", controls.Area[iControl]);
	if_fail_fe(result); loaded += result;
	result = ::guiComponentJSONLoad(input, iNode, "Draw", controls.Draw[iControl]);
	if_fail_fe(result); loaded += result;
	result = ::guiComponentJSONLoad(input, iNode, "Script", controls.Script[iControl]);
	if_fail_fe(result); loaded += result;
	::llc::SControlText text = controls.Text[iControl];
	result = ::guiComponentJSONLoad(input, iNode, "Text", text);
	if_fail_fe(result);
	if(result) {
		controls.Text[iControl] = text;
		loaded += result;
	}
	if(loaded)
		if_fail_fe(::llc::controlMetricsInvalidate(controls, iControl));
	if(loadedState)
		controls.States[iControl] = state;
	if_fail_fe(::controlChildrenJSONLoad(controls, iControl, input, iNode));
	rtrn loaded;
}

sttc ::llc::err_t controlCTTJSONSave(::llc::string & output, cnst ::llc::SControlTable & controls, ::llc::cid_t iControl, cnst ::llc::SControlTable & defaults, ::llc::cid_t iDefault) {
	if_fail_fe(output.push_back('{'));
	::llc::b8_t separator = false;
	cnst ::llc::vcst_t identifier = controls.Identifier[iControl];
	if(identifier.size()) {
		if_fail_fe(::llc::appendOpenKey(output, "Identifier", separator));
		if_fail_fe(::llc::appendJSONString(output, identifier));
		separator = true;
	}
	::llc::SControlState state = controls.States[iControl];
	state.Parent = ::llc::CID_INVALID;
	if_fail_fe(::guiComponentJSONSaveDelta(output, "State", state, defaults.States[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "TextState", controls.TextState[iControl], defaults.TextState[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "Constraints", controls.Constraints[iControl], defaults.Constraints[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "Placement", controls.Placement[iControl], defaults.Placement[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "Area", controls.Area[iControl], defaults.Area[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "Draw", controls.Draw[iControl], defaults.Draw[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "Text", controls.Text[iControl], defaults.Text[iDefault], separator));
	if_fail_fe(::guiComponentJSONSaveDelta(output, "Script", controls.Script[iControl], defaults.Script[iDefault], separator));
	cnst ::llc::acid & children = controls.Children[iControl];
	::llc::b8_t childSeparator = false;
	for(::llc::u2_t iChild = 0; iChild < children.size(); ++iChild) {
		cnst ::llc::cid_t idChild = children[iChild];
		if(::llc::controlInvalid(controls, idChild))
			continue;
		if(false == childSeparator) {
			if_fail_fe(::llc::appendOpenKey(output, "Children", separator));
			if_fail_fe(output.push_back('['));
		}
		else
			if_fail_fe(output.push_back(','));
		if_fail_fe(::controlCTTJSONSave(output, controls, idChild, defaults, iDefault));
		childSeparator = true;
	}
	if(childSeparator)
		if_fail_fe(output.push_back(']'));
	rtrn output.push_back('}');
}

llc::err_t llc::controlTableJSONSave(string & output, cnst SControlTable & controls, vs1_t defaultColors) {
	SControlTable defaults = {};
	cnst cid_t iDefault = controlCreate(defaults, defaultColors);
	if_fail_fe(iDefault);
	if_fail_fe(output.push_back('['));
	b8_t separator = false;
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl) {
		if(controlInvalid(controls, (cid_t)iControl) || false == controlInvalid(controls, controls.States[iControl].Parent))
			continue;
		if(separator)
			if_fail_fe(output.push_back(','));
		if_fail_fe(::controlCTTJSONSave(output, controls, (cid_t)iControl, defaults, iDefault));
		separator = true;
	}
	rtrn output.push_back(']');
}

sttc ::llc::b8_t controlCTTComponent(::llc::vcst_t name) {
	rtrn name == "Identifier" || name == "Children" || name == "State" || name == "TextState" || name == "Constraints" || name == "Placement" || name == "Area" || name == "Draw" || name == "Text" || name == "Script";
}

sttc ::llc::err_t controlCTTJSONLoad(::llc::SControlTable & controls, ::llc::vs1_t defaultColors, cnst ::llc::SJSONReader & input, ::llc::u2_t iNode, ::llc::vcst_t identifier, ::llc::cid_t iParent) {
	::llc::cid_t iControl;
	if_fail_fe(iControl = ::llc::controlCreate(controls, defaultColors));
	cnst ::llc::err_t iIdentifier = ::llc::jsonObjectValueGet(input, iNode, "Identifier");
	if(0 <= iIdentifier)
		if_fail_fe(::llc::jsonObjectGetString(input, (::llc::u2_t)iIdentifier, identifier));
	controls.Identifier[iControl] = identifier;
	if_fail_fe(::llc::controlSetParent(controls, iControl, iParent));
	::llc::SControlState state = controls.States[iControl];
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "State", state));
	state.Parent = iParent;
	controls.States[iControl] = state;
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "TextState", controls.TextState[iControl]));
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "Constraints", controls.Constraints[iControl]));
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "Placement", controls.Placement[iControl]));
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "Area", controls.Area[iControl]));
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "Draw", controls.Draw[iControl]));
	::llc::SControlText text = controls.Text[iControl];
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "Text", text));
	controls.Text[iControl] = text;
	if_fail_fe(::guiComponentJSONLoad(input, iNode, "Script", controls.Script[iControl]));
	cnst ::llc::err_t iChildren = ::llc::jsonObjectValueGet(input, iNode, "Children");
	if(0 <= iChildren) {
		if_true_fef(input.Token[iChildren].Type != ::llc::JSON_TYPE_ARRAY, "Control '%.*s' Children is not an array.", LLC_VIEW_ARGS(identifier));
		cnst ::llc::err_t result = ::llc::jsonArrayForEach(input.Token, (::llc::u2_t)iChildren, [&](::llc::u2_t iChildNode) -> ::llc::err_t {
			if_true_fef(input.Token[iChildNode].Type != ::llc::JSON_TYPE_OBJECT, "Control '%.*s' child is not an object.", LLC_VIEW_ARGS(identifier));
			if_fail_fe(::controlCTTJSONLoad(controls, defaultColors, input, iChildNode, {}, iControl));
			rtrn 0;
		});
		if_fail_fe(result);
	}
	cnst ::llc::err_t result = ::llc::jsonObjectForEach(input.Token, iNode, [&](::llc::u2_t iKey, ::llc::u2_t iChildNode) -> ::llc::err_t {
		if_true_fe(iKey >= input.View.size());
		cnst ::llc::vcst_t key = input.View[iKey];
		if(::controlCTTComponent(key))
			rtrn 0;
		if_true_fef(input.Token[iChildNode].Type != ::llc::JSON_TYPE_OBJECT, "Control '%.*s' child '%.*s' is not an object.", LLC_VIEW_ARGS(identifier), LLC_VIEW_ARGS(key));
		if_fail_fe(::controlCTTJSONLoad(controls, defaultColors, input, iChildNode, key, iControl));
		rtrn 0;
	});
	if_fail_fe(result);
	rtrn iControl;
}

llc::err_t llc::controlTableJSONLoad(SControlTable & controls, vs1_t defaultColors, cnst SJSONReader & input, u2_t iNode) {
	if_true_fe(iNode >= input.Token.size());
	cnst JSON_TYPE rootType = input.Token[iNode].Type;
	if_true_fe(rootType != JSON_TYPE_ARRAY && rootType != JSON_TYPE_OBJECT);
	SControlTable loaded = {};
	loaded.EventQueue = controls.EventQueue;
	if(JSON_TYPE_ARRAY == rootType) {
		cnst err_t result = jsonArrayForEach(input.Token, iNode, [&](u2_t iControlNode) -> err_t {
			if_true_fe(input.Token[iControlNode].Type != JSON_TYPE_OBJECT);
			if_fail_fe(::controlCTTJSONLoad(loaded, defaultColors, input, iControlNode, {}, CID_INVALID));
			rtrn 0;
		});
		if_fail_fe(result);
		controls = loaded;
		rtrn controls.States.size();
	}
	cnst err_t result = jsonObjectForEach(input.Token, iNode, [&](u2_t iKey, u2_t iControlNode) -> err_t {
		if_true_fe(iKey >= input.View.size());
		cnst vcst_t identifier = input.View[iKey];
		if(identifier == "EventQueue")
			rtrn 0;
		if_true_fef(input.Token[iControlNode].Type != JSON_TYPE_OBJECT, "Root control '%.*s' is not an object.", LLC_VIEW_ARGS(identifier));
		if_fail_fe(::controlCTTJSONLoad(loaded, defaultColors, input, iControlNode, identifier, CID_INVALID));
		rtrn 0;
	});
	if_fail_fe(result);
	if_fail_fe(::controlEventQueueJSONLoad(input, iNode, loaded.EventQueue));
	controls = loaded;
	rtrn controls.States.size();
}
llc::err_t llc::controlTableJSONLoad(SControlTable & controls, vcst_t & inputJsonDocumentAndCursor) {
	SJSONReader input = {};
	if_fail_fe(jsonParse(input, inputJsonDocumentAndCursor));
	cnst err_t result = controlTableJSONLoad(controls, input);
	rtrn result;
}

llc::err_t llc::controlTableJSONLoad(SControlTable & controls, cnst SJSONReader & input, u2_t iNode) {
	if_true_fe(iNode >= input.Token.size() || input.Token[iNode].Type != JSON_TYPE_OBJECT);
	for(u2_t iControl = 0; iControl < controls.States.size(); ++iControl) {
		if(0 == controls.Identifier[iControl].size() || ::controlHasIdentifiedAncestor(controls, (cid_t)iControl))
			continue;
		cnst err_t iControlNode = jsonObjectValueGet(input, iNode, controls.Identifier[iControl]);
		if(0 <= iControlNode)
			if_fail_fe(::controlJSONLoad(controls, (cid_t)iControl, input, (u2_t)iControlNode));
	}
	if_fail_fe(::controlEventQueueJSONLoad(input, iNode, controls.EventQueue));
	rtrn 0;
}

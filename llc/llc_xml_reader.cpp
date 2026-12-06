#define LLC_DISABLE_DEBUG_BREAK_ON_ERROR_LOG

#include "llc_xml_reader.h"
#include "llc_file.h"
#include "llc_parse.h"

LLC_USING_TYPEINT();

#define xml_info_printf(...) // info_printf

llc::err_t llc::xmlFileRead(SXMLFile & file, vcst_c & filename) {
	xml_info_printf("Loading xml file: %.*s.", LLC_VIEW_ARGS(filename));
	if_fail_fef(fileToMemory(filename, file.Bytes), "Failed to load XML file:'%.*s'.", LLC_VIEW_ARGS(filename));
	rtrn xmlParse(file.Reader, file.Bytes);
}

llc::err_t llc::xmlNodeText(cnst SXMLReader & reader, vcst_c & xmlDoc, u2_t iNode, vcst_t & output) {
	if_true_fef(iNode >= reader.Token.size(), "Invalid XML parent index:%u.", iNode);
	for(u2_t iToken = iNode + 1; iToken < reader.Token.size(); ++iToken)
		if(reader.Token[iToken].ParentIndex == (s2_t)iNode && reader.Token[iToken].Type == XML_TOKEN_TAG_TEXT)
			rtrn tokenView(xmlDoc, reader.Token[iToken], output) < 0 ? -1 : (err_t)iToken;
	rtrn -1;
}

sttc bool xmlStartsWith(::llc::vcst_t xmlDoc, ::llc::u2_t offset, ::llc::vcst_t text) {
	rtrn offset <= xmlDoc.size() && text.size() <= xmlDoc.size() - offset && 0 == memcmp(&xmlDoc[offset], text.begin(), text.size());
}

sttc ::llc::err_t xmlTokenAdd(::llc::SXMLReader & reader, ::llc::XML_TOKEN type, ::llc::u2_t offset, ::llc::u2_t count, ::llc::s2_t parent) {
	rtrn reader.Token.push_back({parent, type, false, {offset, offset + count}});
}

sttc ::llc::err_t xmlOpeningName(cnst ::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc, ::llc::u2_t iNode, ::llc::vcst_t & output) {
	for(::llc::u2_t iToken = iNode + 1; iToken < reader.Token.size(); ++iToken) {
		cnst ::llc::SXMLToken & token	= reader.Token[iToken];
		if(token.ParentIndex == (::llc::s2_t)iNode && (token.Type == ::llc::XML_TOKEN_TAG_OPEN || token.Type == ::llc::XML_TOKEN_TAG_OPENCLOSE)) {
			for(::llc::u2_t iName = iToken + 1; iName < reader.Token.size(); ++iName)
				if(reader.Token[iName].ParentIndex == (::llc::s2_t)iToken && reader.Token[iName].Type == ::llc::XML_TOKEN_TAG_NAME)
					rtrn ::llc::tokenView(xmlDoc, reader.Token[iName], output) < 0 ? -1 : (::llc::err_t)iName;
		}
	}
	rtrn -1;
}

sttc ::llc::err_t xmlSpecialParse(::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc, ::llc::u2_t iParent, ::llc::u2_t & offset) {
	cnst ::llc::u2_t iBegin		= offset;
	::llc::XML_TOKEN type			= ::llc::XML_TOKEN_DOCTYPE;
	::llc::vcst_t terminator		= ">";
	if(::xmlStartsWith(xmlDoc, offset, "<!--")) {
		type						= ::llc::XML_TOKEN_COMMENT;
		terminator					= "-->";
		offset						+= 4;
	}
	else if(::xmlStartsWith(xmlDoc, offset, "<![CDATA[")) {
		type						= ::llc::XML_TOKEN_CDATA;
		terminator					= "]]>";
		offset						+= 9;
	}
	else if(::xmlStartsWith(xmlDoc, offset, "<!DOCTYPE"))
		offset						+= 9;
	else
		rtrn -1;
	cnst ::llc::err_t iEnd			= xmlDoc.find(terminator, offset);
	if_fail_fef(iEnd, "Unclosed XML special token at offset:%u.", iBegin);
	offset						= (::llc::u2_t)iEnd + terminator.size();
	rtrn ::xmlTokenAdd(reader, type, iBegin, offset - iBegin, (::llc::s2_t)iParent) < 0 ? -1 : 0;
}

sttc ::llc::err_t xmlOpenElement(::llc::SXMLReader & reader, ::llc::XML_TOKEN type, ::llc::s2_t iStartCharacter = -1) {
	cnst ::llc::u2_t offset = iStartCharacter < 0 ? reader.State.IndexCurrentChar : (::llc::u2_t)iStartCharacter;
	rtrn ::llc::readerOpenLevel(reader.State, reader.Token, false, type, offset);
}

sttc llc::err_t xmlCloseElement(::llc::SXMLReader & reader, ::llc::s2_t iStopCharacter = -1) {
	if_null_fef(reader.State.CurrentElement, "%s", "No XML element is open.");
	cnst ::llc::u2_t stop = iStopCharacter < 0 ? reader.State.IndexCurrentChar : (::llc::u2_t)iStopCharacter;
	rtrn ::llc::readerCloseType(reader.State, reader.Token, reader.State.CurrentElement->Type, stop);
}
sttc llc::err_t xmlRulesSet(::llc::SXMLReader & reader) {
	stxp ::llc::SReaderRule<::llc::XML_TOKEN> rules[] =
		{ {::llc::XML_TOKEN_ATTR_VALUE  , "\"", ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_ATTR_VALUE}
		, {::llc::XML_TOKEN_ATTR_VALUE  , "\"", ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_ATTR, true}
		, {::llc::XML_TOKEN_ATTR_VALUE  , "'" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_ATTR_VALUE}
		, {::llc::XML_TOKEN_ATTR_VALUE  , "'" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_ATTR, true}
		, {::llc::XML_TOKEN_TAG_OPEN    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_OPEN, true}
		, {::llc::XML_TOKEN_TAG_OPENCLOSE, ">", ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_OPENCLOSE, true}
		, {::llc::XML_TOKEN_TAG_OPENCLOSE, ">", ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_NODE, true}
		, {::llc::XML_TOKEN_TAG_CLOSE   , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_CLOSE, true}
		, {::llc::XML_TOKEN_TAG_CLOSE   , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_NODE, true}
		, {::llc::XML_TOKEN_PI          , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_PI, true}
		, {::llc::XML_TOKEN_ATTR        , "\"", ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_ATTR_VALUE, true}
		, {::llc::XML_TOKEN_ATTR        , "'" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_ATTR_VALUE, true}
		, {::llc::XML_TOKEN_ATTR_NAME   , "=" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_ATTR_NAME}
		, {::llc::XML_TOKEN_PI_NAME     , "?" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_PI_NAME}
		, {::llc::XML_TOKEN_TAG_NAME    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_NAME, false, ::llc::XML_TOKEN_TAG_OPEN, true}
		, {::llc::XML_TOKEN_TAG_NAME    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_OPEN, true, ::llc::XML_TOKEN_TAG_OPEN, true}
		, {::llc::XML_TOKEN_TAG_NAME    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_NAME, false, ::llc::XML_TOKEN_TAG_CLOSE, true}
		, {::llc::XML_TOKEN_TAG_NAME    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_CLOSE, true, ::llc::XML_TOKEN_TAG_CLOSE, true}
		, {::llc::XML_TOKEN_TAG_NAME    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_NAME, false, ::llc::XML_TOKEN_TAG_OPENCLOSE, true}
		, {::llc::XML_TOKEN_TAG_NAME    , ">" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_OPENCLOSE, true, ::llc::XML_TOKEN_TAG_OPENCLOSE, true}
		, {::llc::XML_TOKEN_DOCUMENT    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_NODE}
		, {::llc::XML_TOKEN_DOCUMENT    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_OPEN}
		, {::llc::XML_TOKEN_DOCUMENT    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_NAME, true}
		, {::llc::XML_TOKEN_TAG_NODE    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_NODE}
		, {::llc::XML_TOKEN_TAG_NODE    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_OPEN}
		, {::llc::XML_TOKEN_TAG_NODE    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_NAME, true}
		, {::llc::XML_TOKEN_TAG_TEXT    , "<" , ::llc::READER_COMMAND_CLOSE_CURRENT, ::llc::XML_TOKEN_TAG_TEXT}
		, {::llc::XML_TOKEN_TAG_TEXT    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_NODE}
		, {::llc::XML_TOKEN_TAG_TEXT    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_OPEN}
		, {::llc::XML_TOKEN_TAG_TEXT    , "<" , ::llc::READER_COMMAND_OPEN_TERM, ::llc::XML_TOKEN_TAG_NAME, true}
		};
	reader.Rule = rules; rtrn ::llc::size(rules);
}
llc::err_t	llc::xmlNodeName			(cnst SXMLReader & reader, vcst_c & xmlDoc, u2_t iNode, vcst_t & output) {
	if_true_fef(iNode >= reader.size() || reader[iNode].Type != XML_TOKEN_TAG_NODE, "Invalid XML node index:%u. Type: %s.", iNode, get_value_namep(reader[iNode].Type));
	rtrn ::xmlOpeningName(reader, xmlDoc, iNode, output);
}
sttc llc::err_t xmlClosingNameValidate(cnst ::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc, ::llc::u2_t iClose) {
	if_true_fef(iClose >= reader.Token.size() || reader.Token[iClose].Type != ::llc::XML_TOKEN_TAG_CLOSE, "Invalid XML closing token:%u.", iClose);
	::llc::vcst_t openingName;
	if_fail_fef(::xmlOpeningName(reader, xmlDoc, reader.Token[iClose].ParentIndex, openingName), "Open XML node has no name at token:%i.", reader.Token[iClose].ParentIndex);
	for(::llc::u2_t iName = iClose + 1; iName < reader.Token.size(); ++iName) {
		cnst ::llc::SXMLToken & token = reader.Token[iName];
		if(token.ParentIndex != (::llc::s2_t)iClose || token.Type != ::llc::XML_TOKEN_TAG_NAME)
			continue;
		::llc::vcst_t closingName;
		if_fail_fe(::llc::tokenView(xmlDoc, token, closingName));
		if_true_fef(openingName != closingName, "Mismatched XML closing tag:'%.*s'; expected:'%.*s'.", (int)closingName.size(), closingName.begin(), (int)openingName.size(), openingName.begin());
		rtrn 0;
	}
	rtrn -1;
}

sttc ::llc::err_t xmlParseStringCharacter(::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc) {
	::llc::SXMLReaderState & state = reader.State;
	cnst ::llc::sc_t quote = state.Flags.ExpectingSeparator ? '\'' : '\"';
	if(state.CharCurrent != quote)
		rtrn 0;
	if_fail_fef(::llc::readerRulesExecute(reader, xmlDoc), "Invalid XML nesting level:%i.", state.NestLevel);
	if_true_fef(0 == state.CurrentElement || state.CurrentElement->Type != ::llc::XML_TOKEN_TAG_OPEN && state.CurrentElement->Type != ::llc::XML_TOKEN_PI, "%s", "XML attribute value has no tag owner.");
	state.Flags.InsideString				= false;
	state.Flags.ExpectingSeparator		= false;
	rtrn 0;
}

sttc ::llc::err_t xmlParseTagCharacter(::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc) {
	::llc::SXMLReaderState & state = reader.State;
	cnst ::llc::XML_TOKEN type = state.CurrentElement->Type;
	if(::llc::is_space(state.CharCurrent))
		rtrn 0;
	if(::llc::XML_TOKEN_TAG_OPEN == type) {
		if(state.CharCurrent == '/') {
			if_true_fef(state.IndexCurrentChar + 1 >= xmlDoc.size() || xmlDoc[state.IndexCurrentChar + 1] != '>', "Invalid '/' in XML opening tag at offset:%u.", state.IndexCurrentChar);
			state.CurrentElement->Type = ::llc::XML_TOKEN_TAG_OPENCLOSE;
			rtrn 0;
		}
		if(state.CharCurrent == '>')
			rtrn ::llc::readerRulesExecute(reader, xmlDoc);
		if_fail_fe(::xmlOpenElement(reader, ::llc::XML_TOKEN_ATTR));
		if_fail_fe(::xmlOpenElement(reader, ::llc::XML_TOKEN_ATTR_NAME));
		rtrn 0;
	}
	if(::llc::XML_TOKEN_TAG_OPENCLOSE == type) {
		if_true_fef(state.CharCurrent != '>', "Invalid character '%c' after '/' in XML opening tag.", state.CharCurrent);
		rtrn ::llc::readerRulesExecute(reader, xmlDoc);
	}
	if(::llc::XML_TOKEN_TAG_CLOSE == type) {
		if_true_fef(state.CharCurrent != '>', "Invalid character '%c' after XML closing name.", state.CharCurrent);
		if_fail_fe(::xmlClosingNameValidate(reader, xmlDoc, state.IndexCurrentElement));
		rtrn ::llc::readerRulesExecute(reader, xmlDoc);
	}
	if(::llc::XML_TOKEN_PI == type) {
		if(state.CharCurrent == '?') {
			state.Flags.ExpectingSeparator = true;
			rtrn 0;
		}
		if(state.CharCurrent == '>') {
			if_true_fef(false == state.Flags.ExpectingSeparator, "Missing '?' before XML processing-instruction close at offset:%u.", state.IndexCurrentChar);
			state.Flags.ExpectingSeparator = false;
			rtrn ::llc::readerRulesExecute(reader, xmlDoc);
		}
		if_fail_fe(::xmlOpenElement(reader, ::llc::XML_TOKEN_ATTR));
		if_fail_fe(::xmlOpenElement(reader, ::llc::XML_TOKEN_ATTR_NAME));
		rtrn 0;
	}
	if(::llc::XML_TOKEN_ATTR == type) {
		if(state.CharCurrent == '=') {
			if_true_fef(false == state.Flags.ExpectingSeparator, "Unexpected '=' in XML attribute at offset:%u.", state.IndexCurrentChar);
			state.Flags.ExpectingSeparator = false;
			rtrn 0;
		}
		if_true_fef(state.Flags.ExpectingSeparator, "Missing '=' after XML attribute name at offset:%u.", state.IndexCurrentChar);
		if_true_fef(state.CharCurrent != '\"' && state.CharCurrent != '\'', "Missing quote for XML attribute at offset:%u.", state.IndexCurrentChar);
		state.Flags.ExpectingSeparator = state.CharCurrent == '\'';
		state.Flags.InsideString = true;
		rtrn ::llc::readerRulesExecute(reader, xmlDoc);
	}
	rtrn -1;
}

sttc ::llc::err_t xmlParseNameCharacter(::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc) {
	::llc::SXMLReaderState & state = reader.State;
	cnst ::llc::XML_TOKEN type = state.CurrentElement->Type;
	if(::llc::is_space(state.CharCurrent)) {
		if_fail_fe(::xmlCloseElement(reader));
		state.Flags.ExpectingSeparator = state.CurrentElement && state.CurrentElement->Type == ::llc::XML_TOKEN_ATTR;
		rtrn 0;
	}
	if('/' == state.CharCurrent) {
		if_true_fef(type != ::llc::XML_TOKEN_TAG_NAME, "Invalid '/' in XML name at offset:%u.", state.IndexCurrentChar);
		if(state.CurrentElement->Span.Begin == state.IndexCurrentChar) {
			if_fail_fe(::llc::readerDiscardLevel(state, reader.Token));
			if_fail_fe(::llc::readerDiscardLevel(state, reader.Token));
			state.CurrentElement->Type = ::llc::XML_TOKEN_TAG_CLOSE;
			rtrn ::xmlOpenElement(reader, ::llc::XML_TOKEN_TAG_NAME, state.IndexCurrentChar + 1);
		}
		if_true_fef(state.IndexCurrentChar + 1 >= xmlDoc.size() || xmlDoc[state.IndexCurrentChar + 1] != '>', "Invalid '/' in XML tag name at offset:%u.", state.IndexCurrentChar);
		reader.Token[state.CurrentElement->ParentIndex].Type = ::llc::XML_TOKEN_TAG_OPENCLOSE;
		rtrn 0;
	}
	if('?' == state.CharCurrent) {
		if(type == ::llc::XML_TOKEN_PI_NAME) {
			if_fail_fe(::llc::readerRulesExecute(reader, xmlDoc));
			state.Flags.ExpectingSeparator = true;
			rtrn 0;
		}
		if_true_fef(type != ::llc::XML_TOKEN_TAG_NAME || state.CurrentElement->Span.Begin != state.IndexCurrentChar, "Invalid '?' in XML name at offset:%u.", state.IndexCurrentChar);
		if_fail_fe(::llc::readerDiscardLevel(state, reader.Token));
		if_fail_fe(::llc::readerDiscardLevel(state, reader.Token));
		state.CurrentElement->Type = ::llc::XML_TOKEN_PI;
		rtrn ::xmlOpenElement(reader, ::llc::XML_TOKEN_PI_NAME, state.IndexCurrentChar + 1);
	}
	if('=' == state.CharCurrent) {
		if_true_fef(type != ::llc::XML_TOKEN_ATTR_NAME, "Invalid '=' in XML name at offset:%u.", state.IndexCurrentChar);
		if_fail_fe(::llc::readerRulesExecute(reader, xmlDoc));
		state.Flags.ExpectingSeparator = false;
		rtrn 0;
	}
	if('>' == state.CharCurrent) {
		if_true_fef(type == ::llc::XML_TOKEN_PI_NAME || type == ::llc::XML_TOKEN_ATTR_NAME, "Invalid '>' in XML name at offset:%u.", state.IndexCurrentChar);
		cnst ::llc::s2_t iOwner = state.CurrentElement->ParentIndex; cnst ::llc::XML_TOKEN ownerType = reader.Token[iOwner].Type;
		if_fail_fe(::llc::readerRulesExecute(reader, xmlDoc));
		if(ownerType == ::llc::XML_TOKEN_TAG_CLOSE)
			if_fail_fe(::xmlClosingNameValidate(reader, xmlDoc, iOwner));
		if(ownerType == ::llc::XML_TOKEN_TAG_CLOSE || ownerType == ::llc::XML_TOKEN_TAG_OPENCLOSE)
			if_fail_fe(::xmlCloseElement(reader, state.IndexCurrentChar + 1));
		rtrn 0;
	}
	rtrn 0;
}

sttc ::llc::err_t xmlParseDocumentCharacter(::llc::SXMLReader & reader, ::llc::vcst_c & xmlDoc) {
	::llc::SXMLReaderState & state = reader.State;
	if(state.CharCurrent != '<') {
		if(state.CurrentElement->Type == ::llc::XML_TOKEN_DOCUMENT || state.CurrentElement->Type == ::llc::XML_TOKEN_TAG_NODE)
			rtrn ::xmlOpenElement(reader, ::llc::XML_TOKEN_TAG_TEXT);
		if_true_fef(state.CurrentElement->Type != ::llc::XML_TOKEN_TAG_TEXT, "Invalid character '%c' in XML token type:%i.", state.CharCurrent, state.CurrentElement->Type);
		rtrn 0;
	}
	if(state.CurrentElement->Type == ::llc::XML_TOKEN_TAG_TEXT)
		if_fail_fe(::xmlCloseElement(reader));
	if_true_fef(state.CurrentElement->Type != ::llc::XML_TOKEN_DOCUMENT && state.CurrentElement->Type != ::llc::XML_TOKEN_TAG_NODE, "Invalid '<' in XML token type:%i.", state.CurrentElement->Type);
	if(::xmlStartsWith(xmlDoc, state.IndexCurrentChar, "<!")) {
		::llc::u2_t offset = state.IndexCurrentChar;
		if_fail_fef(::xmlSpecialParse(reader, xmlDoc, state.IndexCurrentElement, offset), "Invalid XML special token at offset:%u.", state.IndexCurrentChar);
		state.IndexCurrentChar = offset - 1;
		state.CurrentElement = &reader.Token[state.IndexCurrentElement];
		rtrn 0;
	}
	rtrn ::llc::readerRulesExecute(reader, xmlDoc);
}

llc::err_t llc::xmlNodeAttribute(cnst SXMLReader & reader, vcst_c & xmlDoc, u2_t iNode, vcst_c & name, vcst_t & output) {
	if_true_fef(iNode >= reader.Token.size() || reader.Token[iNode].Type != XML_TOKEN_TAG_NODE, "Invalid XML node index:%u.", iNode);
	for(u2_t iToken = iNode + 1; iToken < reader.Token.size(); ++iToken) {
		cnst SXMLToken & owner	= reader.Token[iToken];
		if(owner.ParentIndex != (s2_t)iNode || (owner.Type != XML_TOKEN_TAG_OPEN && owner.Type != XML_TOKEN_TAG_OPENCLOSE))
			continue;
		for(u2_t iAttribute = iToken + 1; iAttribute < reader.Token.size(); ++iAttribute) {
			cnst SXMLToken & attribute = reader.Token[iAttribute];
			if(attribute.ParentIndex != (s2_t)iToken || attribute.Type != XML_TOKEN_ATTR)
				continue;
			vcst_t attributeName;
			vcst_t attributeValue;
			err_t iValue			= -1;
			for(u2_t iPart = iAttribute + 1; iPart < reader.Token.size(); ++iPart) {
				cnst SXMLToken & part = reader.Token[iPart];
				if(part.ParentIndex != (s2_t)iAttribute)
					continue;
				if(part.Type == XML_TOKEN_ATTR_NAME ) if_fail_fe(tokenView(xmlDoc, part, attributeName));
				if(part.Type == XML_TOKEN_ATTR_VALUE) { if_fail_fe(tokenView(xmlDoc, part, attributeValue)); iValue = iPart; }
			}
			if(attributeName == name) {
				output					= attributeValue;
				rtrn iValue;
			}
		}
	}
	rtrn -1;
}

llc::err_t llc::xmlNodeChild(cnst SXMLReader & reader, vcst_c & xmlDoc, u2_t iNode, vcst_c & name) {
	if_true_fef(iNode >= reader.Token.size(), "Invalid XML parent index:%u.", iNode);
	for(u2_t iToken = iNode + 1; iToken < reader.Token.size(); ++iToken) {
		cnst SXMLToken & token	= reader.Token[iToken];
		if(token.ParentIndex != (s2_t)iNode || token.Type != XML_TOKEN_TAG_NODE)
			continue;
		vcst_t nodeName;
		if(0 <= xmlNodeName(reader, xmlDoc, iToken, nodeName) && nodeName == name)
			rtrn iToken;
	}
	rtrn -1;
}

llc::err_t llc::xmlParseStep(SXMLReader & reader, vcst_c & xmlDoc) {
	SXMLReaderState & state = reader.State;
	if_true_fef(state.Flags.DoneReading, "%s", "XML reader already completed the document.");
	if(0 == reader.Rule.size()) if_fail_fe(::xmlRulesSet(reader));
	if(0 == reader.Token.size())
		if_fail_fe(::xmlOpenElement(reader, XML_TOKEN_DOCUMENT));
	rtrn readerParseStep<XML_TOKEN>(reader, xmlDoc, [&reader](SReader<XML_TOKEN> & tokenReader, vcst_t text) {
		SXMLReaderState & stateReader = tokenReader.State;
		stxp XML_TOKEN tagTypes[] = {XML_TOKEN_TAG_OPEN, XML_TOKEN_TAG_CLOSE, XML_TOKEN_TAG_OPENCLOSE, XML_TOKEN_PI, XML_TOKEN_ATTR};
		stxp XML_TOKEN nameTypes[] = {XML_TOKEN_TAG_NAME, XML_TOKEN_PI_NAME, XML_TOKEN_ATTR_NAME};
		if(XML_TOKEN_ATTR_VALUE == stateReader.CurrentElement->Type) {
			if_fail_fe(::xmlParseStringCharacter(reader, text));
		}
		else if(0 <= ::llc::view<cnst XML_TOKEN>{tagTypes}.find(stateReader.CurrentElement->Type)) {
			if_fail_fe(::xmlParseTagCharacter(reader, text));
		}
		else if(0 <= ::llc::view<cnst XML_TOKEN>{nameTypes}.find(stateReader.CurrentElement->Type)) {
			if_fail_fe(::xmlParseNameCharacter(reader, text));
		}
		else {
			if_fail_fe(::xmlParseDocumentCharacter(reader, text));
		}
		if(stateReader.IndexCurrentChar + 1 == text.size()) {
			if(stateReader.CurrentElement && stateReader.CurrentElement->Type == XML_TOKEN_TAG_TEXT)
				if_fail_fe(::xmlCloseElement(reader, stateReader.IndexCurrentChar + 1));
			if(stateReader.CurrentElement && stateReader.CurrentElement->Type == XML_TOKEN_DOCUMENT)
				if_fail_fe(::xmlCloseElement(reader, stateReader.IndexCurrentChar + 1));
		}
		rtn0;
	});
}

llc::err_t llc::xmlParse(SXMLReader & reader, vcst_c & xmlDoc) {
	if_fail_fe(reader.Reset());
	if(0 == xmlDoc.size()) {
		if_fail_fe(::xmlOpenElement(reader, XML_TOKEN_DOCUMENT, 0));
		if_fail_fe(::xmlCloseElement(reader, 0));
	}
	for(reader.State.IndexCurrentChar = 0; reader.State.IndexCurrentChar < xmlDoc.size(); ++reader.State.IndexCurrentChar)
		if_fail_fe(xmlParseStep(reader, xmlDoc));
	if_true_fef(reader.State.NestLevel, "Invalid XML nesting level:%i.", reader.State.NestLevel);
	if_true_fef(false == reader.State.Flags.DoneReading, "%s", "XML document did not reach a closed state.");
	reader.State.IndexCurrentChar = xmlDoc.size();
	reader.State.CharCurrent = 0;
	rtrn reader.Token.size();
}

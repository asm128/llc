#include "llc_json.h"

#include "llc_file.h"
#include "llc_parse.h"
#include "llc_math.h"
#include "llc_cstring.h"

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();

#define json_info_printf(...) // info_printf
#define json_error_printf error_printf

llc::err_t			llc::jsonCompareObject		(cnst llc::SJSONNode & node, view<cnst vcst_t> views, cnst llc::SJSONNode & other, view<cnst vcst_t> otherViews) { if(node.Children.size() != other.Children.size()) rtrn 0; if(node.Children.size() == 0) rtrn 1; for(u2_t iChild = 0; iChild < node.Children.size(); iChild += 2)	if(node.Token->Type != other.Token->Type) rtrn 0; rtrn (views[node.ObjectIndex] == otherViews[other.ObjectIndex]) ? 1 : 0; }
llc::err_t			llc::jsonCompareNumber		(cnst llc::SJSONNode & node, view<cnst vcst_t> views, cnst llc::SJSONNode & other, view<cnst vcst_t> otherViews) { if(node.Children.size() != other.Children.size()) rtrn 0; if(node.Children.size() == 0) rtrn 1; if(node.Token->Type != other.Token->Type) rtrn 0; rtrn (views[node.ObjectIndex] == otherViews[other.ObjectIndex]) ? 1 : 0; }

llc::err_t			llc::jsonMapToFields
(	llc::as2_t											& indicesOfFields
,	view<cnst llc::SJSONFieldBinding>	fields
,	view<cnst llc::keyval<vcst_t>>	fieldMaps
) {
    for(u2_t iMap = 0; iMap < fieldMaps.size(); ++iMap)
    for(u2_t iField = 0; iField < fields.size(); ++iField) {
        cnst llc::SJSONFieldBinding	& fieldToAdd			= fields[iField];
        if(fieldToAdd.Field.size() && fieldToAdd.Field == fieldMaps[iMap].Key) {
            if_fail_fe(indicesOfFields.push_back(iField));
            break;
        }
    }
    rtrn indicesOfFields.size();
}

llc::err_t			llc::jsonFieldsToMap
(	llc::as2_t											& indicesOfMaps
,	view<cnst llc::SJSONFieldBinding>	fields
,	view<cnst llc::keyval<vcst_t>>	fieldMaps
) {
    u2_t					countFields					= fields.size();
    for(u2_t iField = 0; iField < countFields; ++iField) {
        b8_t						bNotAdded					= true;
        for(u2_t iMap = 0; iMap < fieldMaps.size(); ++iMap) {
            cnst llc::SJSONFieldBinding	& fieldToAdd			= fields[iField];
            if(fieldToAdd.Field.size() && fieldToAdd.Field == fieldMaps[iMap].Key) {
                if_fail_fe(indicesOfMaps.push_back(iMap));
                bNotAdded				= false;
                break;
            }
        }
        if(bNotAdded) {
            if_fail_fe(indicesOfMaps.push_back(-1));
        }
    }
    rtrn indicesOfMaps.size();
}

llc::err_t			llc::jsonFileRead			(llc::SJSONFile & file, llc::vcst_t filename) {
    json_info_printf("Loading json file: %.*s.", (int)filename.size(), filename.begin());
    if_fail_fef(llc::fileToMemory(filename, file.Bytes), "Failed to load file: '%.*s'", (int)filename.size(), filename.begin());
    rtrn llc::jsonParse(file.Reader, file.Bytes);
}

llc::err_t			llc::jsonArraySplit			(cnst llc::SJSONNode & jsonArrayToSplit, view<cnst vcst_t> jsonViews, u2_c blockSize, llc::aobj<llc::string> & outputJsons)		{
    u2_c				remainder					= jsonArrayToSplit.Children.size() % blockSize;
    u2_c				countParts					= jsonArrayToSplit.Children.size() / blockSize + one_if(remainder);
    if_fail_fe(outputJsons.resize(countParts));
    u2_t					iSourceRecord						= 0;
    for(u2_t iPart = 0; iPart < outputJsons.size(); ++iPart) {
        llc::string			& outputJson				= outputJsons[iPart];
        if_fail_fe(outputJson.push_back('['));
        for(u2_t iPartRecord = 0, countPartRecords = (remainder && iPart == countParts - 1) ? remainder : blockSize
            ; iPartRecord < countPartRecords
            ; ++iPartRecord) {
            if_fail_fe(llc::jsonWrite(jsonArrayToSplit.Children[iSourceRecord++], jsonViews, outputJson));;
            if(iPartRecord < countPartRecords - 1) {
                if_fail_fe(outputJson.push_back(','));
            }
        }
        if_fail_fe(outputJson.push_back(']'));
    }
    rtrn 0;
}

llc::err_t			llc::jsonWrite				(cnst SJSONNode* node, cnst view<vcst_c> & jsonViews, asc_t & output)			{
    if(node->Token->Type == llc::JSON_TYPE_VALUE && node->Children.size())
        node				= node->Children[0];
    switch(node->Token->Type) {
    case llc::JSON_TYPE_INTEGER		:
    case llc::JSON_TYPE_DECIMAL		:
    case llc::JSON_TYPE_BOOLEAN		:
    case llc::JSON_TYPE_NULL			:
        if_fail_fe(output.append(jsonViews[node->ObjectIndex]));
        break;
    case llc::JSON_TYPE_STRING		:
        if_fail_fe(output.push_back('"'));
        if_fail_fe(output.append(jsonViews[node->ObjectIndex]));
        if_fail_fe(output.push_back('"'));
        break;
    case llc::JSON_TYPE_OBJECT		:
        if_fail_fe(output.push_back('{'));
        for(u2_t iChildren = 0; iChildren < node->Children.size(); iChildren += 2) {
            if_fail_fe(llc::jsonWrite(node->Children[iChildren + 0], jsonViews, output));;
            if_fail_fe(output.push_back(':'));
            if_fail_fe(llc::jsonWrite(node->Children[iChildren + 1], jsonViews, output));;
            if(iChildren < node->Children.size() - 2) {
                if_fail_fe(output.push_back(','));
            }
        }
        if_fail_fe(output.push_back('}'));
        break;
    case llc::JSON_TYPE_ARRAY			:
        if_fail_fe(output.push_back('['));
        for(u2_t iChildren = 0; iChildren < node->Children.size(); ++iChildren) {
            if_fail_fe(llc::jsonWrite(node->Children[iChildren], jsonViews, output));;
            if(iChildren < node->Children.size() - 1) {
                if_fail_fe(output.push_back(','));
            }
        }
        if_fail_fe(output.push_back(']'));
    }
    rtrn 0;
}
#define json_bi_if(condition, format, ...) if(condition) break; //

llc::err_t			llc::jsonParse				(SJSONReader & reader, vcst_c & jsonText, cnst SJSONParseOptions & options)	{
    SJSONReaderState		& stateReader			= reader.Reader.State;
    for(stateReader.IndexCurrentChar = 0; stateReader.IndexCurrentChar < jsonText.size(); ++stateReader.IndexCurrentChar) {
        if_fail_fe(jsonParseStep(reader, jsonText, options));
        json_bi_if(reader.Reader.State.Flags.DoneReading, "%" LLC_FMT_S2 " json characters read.", stateReader.IndexCurrentChar + 1);
    }
    if_true_fef(stateReader.NestLevel, "Nest level: %" LLC_FMT_S2 " (Needs to be zero).", stateReader.NestLevel);
    if(false == options.All(llc::JSON_PARSE_OPTION_BUILD_VIEWS)) {
        if_fail_fe(reader.Reader.View.resize(1));
        reader.Reader.View[0] = jsonText;
    }
    else {
        if_fail_fe(reader.Reader.View.resize(reader.Reader.Token.size()));
        for(u2_t iView = 0; iView < reader.Reader.View.size(); ++iView) {
            cnst llc::SJSONToken		& currentElement									= reader.Reader.Token[iView];
            if_fail_fe(jsonText.slice(reader.Reader.View[iView], currentElement.Span.Begin, currentElement.Span.End - currentElement.Span.Begin));
        }
    }	
    rtrn options.All(llc::JSON_PARSE_OPTION_BUILD_TREE) ? llc::readerTreeRebuild<llc::JSON_TYPE>(reader.Reader.Token, reader.Reader.Tree) : 0;
}

llc::err_t			llc::jsonObjectKeyList		(cnst llc::SJSONNode & node_object, view<cnst vcst_t> views, llc::as2_t & indices, llc::aobj<vcst_t> & keys)	{
    cnst llc::vcst_t		objectTypeName			= llc::get_value_label(node_object.Token->Type);
    if_true_fef(llc::JSON_TYPE_OBJECT != node_object.Token->Type, "Invalid node type: %" LLC_FMT_S2 " (%.*s). Only objects are allowed to be accessed by key.", node_object.Token->Type, (int)objectTypeName.size(), objectTypeName.begin());
    for(u2_t iNode = 0, countNodes = node_object.Children.size(); iNode < countNodes; iNode += 2) {
        cnst llc::SJSONNode		* node					= node_object.Children[iNode];
        cnst llc::vcst_t		nodeTypeName				= llc::get_value_label(node->Token->Type);
        if_true_fef(llc::JSON_TYPE_STRING != node->Token->Type, "Invalid node type: %" LLC_FMT_U2 " (%.*s). Only string types (%" LLC_FMT_U2 ") can be keys of JSON objects.", node->Token->Type, (int)nodeTypeName.size(), nodeTypeName.begin(), llc::JSON_TYPE_STRING);
        llc::vcst_c			& view					= views[node->ObjectIndex];
        if_fail_fe(indices.push_back(node->ObjectIndex));
        if_fail_fe(keys	.push_back(view));
    }
    rtrn indices.size();
}

llc::err_t			llc::jsonObjectKeyList		(cnst llc::SJSONNode & node_object, llc::as2_t & indices)	{
    cnst llc::vcst_t		objectTypeName			= llc::get_value_label(node_object.Token->Type);
    if_true_fef(llc::JSON_TYPE_OBJECT != node_object.Token->Type, "Invalid node type: %" LLC_FMT_S2 " (%.*s). Only objects are allowed to be accessed by key.", node_object.Token->Type, (int)objectTypeName.size(), objectTypeName.begin());
    for(u2_t iNode = 0, countNodes = node_object.Children.size(); iNode < countNodes; iNode += 2) {
        cnst llc::SJSONNode		* node						= node_object.Children[iNode];
        cnst llc::vcst_t		nodeTypeName				= llc::get_value_label(node->Token->Type);
        if_true_fef(llc::JSON_TYPE_STRING != node->Token->Type, "Invalid node type: %" LLC_FMT_U2 " (%.*s). Only string types (%" LLC_FMT_U2 ") can be keys of JSON objects.", node->Token->Type, (int)nodeTypeName.size(), nodeTypeName.begin(), llc::JSON_TYPE_STRING);
        if_fail_fe(indices.push_back(node->ObjectIndex));
    }
    rtrn indices.size();
}

llc::err_t			llc::jsonObjectKeyList		(cnst llc::SJSONNode & node_object, view<cnst vcst_t> views, llc::aobj<vcst_t> & keys)	{
    cnst llc::vcst_t		objectTypeName			= llc::get_value_label(node_object.Token->Type);
    if_true_fef(llc::JSON_TYPE_OBJECT != node_object.Token->Type, "Invalid node type: %" LLC_FMT_S2 " (%.*s). Only objects are allowed to be accessed by key.", node_object.Token->Type, (int)objectTypeName.size(), objectTypeName.begin());
    for(u2_t iNode = 0, countNodes = node_object.Children.size(); iNode < countNodes; iNode += 2) {
        cnst llc::SJSONNode		* node						= node_object.Children[iNode];
        cnst llc::vcst_t		nodeTypeName				= llc::get_value_label(node->Token->Type);
        if_true_fef(llc::JSON_TYPE_STRING != node->Token->Type, "Invalid node type: %" LLC_FMT_U2 " (%.*s). Only string types (%" LLC_FMT_U2 ") can be keys of JSON objects.", node->Token->Type, (int)nodeTypeName.size(), nodeTypeName.begin(), llc::JSON_TYPE_STRING);
        llc::vcst_c			& view						= views[node->ObjectIndex];
        if_fail_fe(keys.push_back(view));
    }
    rtrn keys.size();
}

llc::err_t			llc::jsonObjectValueGet		(cnst llc::SJSONNode & node_object, view<cnst vcst_t> views, llc::vcst_t key)	{
    cnst llc::vcst_t		objectTypeName			= llc::get_value_label(node_object.Token->Type);
    if_true_fef(llc::JSON_TYPE_OBJECT != node_object.Token->Type, "Invalid node type: %" LLC_FMT_S2 " (%.*s). Only objects are allowed to be accessed by key (\"%.*s\").", node_object.Token->Type, (int)objectTypeName.size(), objectTypeName.begin(), (int)key.size(), key.begin());
    for(u2_t iNode = 0, countNodes = node_object.Children.size(); iNode < countNodes; iNode += 2) {
        cnst llc::SJSONNode		* node						= node_object.Children[iNode];
        cnst llc::vcst_t		nodeTypeName				= llc::get_value_label(node->Token->Type);
        if_true_fef(llc::JSON_TYPE_STRING != node->Token->Type, "Invalid node type: %" LLC_FMT_U2 " (%.*s). Only string types (%" LLC_FMT_U2 ") can be keys of JSON objects.", node->Token->Type, (int)nodeTypeName.size(), nodeTypeName.begin(), llc::JSON_TYPE_STRING);

        llc::vcst_c			& view						= views[node->ObjectIndex];
        if(key == view)
            rtrn (llc::err_t)node->ObjectIndex + 2; // one for value and other for the actual element
    }
    rtrn -1;
}

llc::err_t			llc::jsonArrayValueGet		(cnst llc::SJSONNode & tree, u2_t index)				{
    cnst llc::vcst_t		treeTypeName				= llc::get_value_label(tree.Token->Type);
    if_true_fef(llc::JSON_TYPE_ARRAY != tree.Token->Type, "Invalid node type: %" LLC_FMT_S2 " (%.*s). Only arrays are allowed to be accessed by index.", tree.Token->Type, (int)treeTypeName.size(), treeTypeName.begin());
    if_true_fef(index >= tree.Children.size(), "Index out of range: %" LLC_FMT_S2 ". Max index: %" LLC_FMT_S2 ".", index, tree.Children.size() - 1);
    cnst llc::SJSONNode		* node;;	// Get the
    if_null_fe(node = tree.Children[index]); // Nodes cannot be null, so check for it and log the error and propagate it.
    rtrn node->ObjectIndex;
}


// Get the codepoint from characters of an unicode escape sequence
//	For input "\u c1 c2 c3 c4" the codepoint is:
//		(c1 * 0x1000)	+ (c2 * 0x0100)	+ (c3 * 0x0010) + c4
// aka:	(c1 << 12)		+ (c2 << 8)		+ (c3 << 4)		+ (c4 << 0)
//
//	Furthermore, the possible characters '0'..'9', 'A'..'F', and 'a'..'f' must be converted to the integers 0x0..0x9, 0xA..0xF, 0xA..0xF, resp.
//	The conversion is done by subtracting the offset (0x30, 0x37, and 0x57) between the ASCII value of the character and the desired integer value.
//	Decodes exactly four hexadecimal digits into ret_unicode. Returns 0 on success or -1 on error.
sttc	llc::err_t	decodeUnicodeEscapeSequence	(llc::vcst_t  input, u2_t & ret_unicode)		{
    if_true_fef(input.size() < 4, "Invalid escape sequence: %.*s.", int(input.size()), input.begin());
    cnst llc::err_t			digitsDecoded				= llc::parseIntegerHexadecimal({input.begin(), 4U}, ret_unicode);
    if_true_fef(4 != digitsDecoded, "Invalid escape sequence: %.*s.", 4, input.begin());
    rtrn 0;
}
// this function only makes sense after reading the first `\u`
llc::err_t			llc::jsonToCodePoint		(llc::vcst_t  input, u2_t & unicode)			{
    if_fail_fef(::decodeUnicodeEscapeSequence(input, unicode), "Invalid escape sequence: %.*s.", int(input.size()), input.begin());
    if(unicode < 0xD800 || unicode > 0xDFFF)
        rtrn 0;
    if_true_fef(unicode > 0xDBFF, "Unexpected low surrogate: 0x%04X.", unicode);
    // surrogate pairs
    if_true_fef(input.size() < 10, "expecting a \\u token for the second half of the surrogate pair. input.size(): %u", input.size());
    if_true_fef(input[4] != '\\' || input[5] != 'u', "expecting a \\u token for the second half of the surrogate pair. input[4]: %c, input[5]: %c", input[4], input[5]);
    u2_t						surrogatePair;
    if_fail_fef(::decodeUnicodeEscapeSequence({&input[6], 4U}, surrogatePair), "Invalid escape sequence: %.*s.", int(input.size()), input.begin());
    if_true_fef(surrogatePair < 0xDC00 || surrogatePair > 0xDFFF, "Invalid low surrogate: 0x%04X.", surrogatePair);
    unicode														= 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
    rtrn 0;
}
llc::err_t			llc::jsonStringDecode		(vcst_t encoded, string & decoded) {
    decoded.clear();
    if(0 == encoded.size())
        rtrn 0;
    if_fail_fe(decoded.resize(encoded.size()));
    cnst err_t count = jsonStringDecode(encoded, {decoded.begin(), decoded.size()});
    if(0 > count) {
        decoded.clear();
        rtrn count;
    }
    if_fail_fe(decoded.resize((u2_t)count));
    rtrn count;
}
llc::err_t			llc::jsonCompareArray		(cnst SJSONNode & node, view<cnst vcst_t> views, cnst SJSONNode & other, view<cnst vcst_t> otherViews) {
    if_true_vif(0, node.Children.size() != other.Children.size(), LLC_FMT_NE_U2, node.Children.size(), other.Children.size())
    if_zero_vi(1, node.Children.size());
    for(u2_t iChild = 0; iChild < node.Children.size(); ++iChild) {
        cnst SJSONNode		& childNode					= *node	.Children[iChild];
        cnst SJSONNode		& childOther				= *other.Children[iChild];
        cnst JSON_TYPE		typeNode					= childNode	.Token->Type;
        cnst JSON_TYPE		typeOther					= childOther.Token->Type;
        if_true_vif(0, typeNode != typeOther, "%s != %s", get_value_namep(typeNode), get_value_namep(typeOther));
        llc::err_t				result						= -1;
        switch(typeNode) {
        case JSON_TYPE_ARRAY	: result = jsonCompareArray	    (childNode, views, childOther, otherViews); break;
        case JSON_TYPE_OBJECT	: result = jsonCompareObject	(childNode, views, childOther, otherViews); break;
        case JSON_TYPE_DECIMAL	:
        case JSON_TYPE_INTEGER	: result = jsonCompareNumber	(childNode, views, childOther, otherViews); break;
        default:
            result			= views[node.ObjectIndex] == otherViews[other.ObjectIndex];
        }
        if_zero_vi(0, result);
    }
    if_true_vi(1, views[node.ObjectIndex] == otherViews[other.ObjectIndex]);
    rtrn 1;
}

tplTstin    llc::err_t	jsonObjectGetInteger	(cnst ::llc::SJSONReader & reader, u2_t iNode, T & value)	{
    vcst_t          number          = reader.Reader.View[iNode];
    b8_t            isNegative      = false, isFloat = false;
    llc::err_t      signLength     ;
    if_fail_fe(signLength = ::llc::parseSign(number, isNegative, isFloat));
    if_fail_fe(number.slice(number, signLength));
    u3_t            absolute        = 0;
    if_fail_fe(llc::parseIntegerDecimal(number, absolute));
    value       = (T)(isNegative ? 0ULL - absolute : absolute);
    rtrn iNode;
}
tplTstin    llc::err_t  jsonObjectGetDecimal	(cnst ::llc::SJSONReader & reader, u2_t iNode, T & value)	{
    vcst_t          number          = reader.Reader.View[iNode];
    b8_t            isNegative      = false, leadingPoint = false;
    ::llc::err_t      signLength     ;
    if_fail_fe(signLength = ::llc::parseSign(number, isNegative, leadingPoint));
    if_fail_fe(number.slice(number, signLength));
    u3_t            absolute        = 0;
    ::llc::err_t      integerDigits  ;
    if_fail_fe(integerDigits = ::llc::parseIntegerDecimal(number, absolute));
    f3_t            result          = (f3_t)absolute;
    if(leadingPoint)
        result      /= ::llc::powui(10, number.size());
    else if((u2_t)integerDigits + 1 < number.size()) {
        vcst_t          decimal;
        if_fail_fe(number.slice(decimal, integerDigits + 1));
        u3_t            fraction        = 0;
        ::llc::err_t      decimalDigits  ;
        if_fail_fe(decimalDigits = ::llc::parseIntegerDecimal(decimal, fraction));
        result += fraction / f3_t(::llc::powui(10, decimalDigits));
    }
    value = (T)(isNegative ? -result : result);
    rtrn iNode;
}
llc::err_t	llc::jsonObjectGetCString	(cnst SJSONReader & reader, u2_t iNode, vcst_t 	& value)	{ value = reader.Reader.View[iNode]; rtrn iNode; }
llc::err_t	llc::jsonObjectGetString	(cnst SJSONReader & reader, u2_t iNode, vcst_t 	& value)	{ rtrn jsonObjectGetCString(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetString	(cnst SJSONReader & reader, u2_t iNode, string 	& value)	{ vcst_t encoded = {}; if_fail_fe(jsonObjectGetCString(reader, iNode, encoded)); if_fail_fe(jsonStringDecode(encoded, value)); rtrn iNode; }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, u0_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, u1_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, u2_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, u3_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, s0_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, s1_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, s2_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetInteger	(cnst SJSONReader & reader, u2_t iNode, s3_t	& value)	{ rtrn ::jsonObjectGetInteger(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetBoolean	(cnst SJSONReader & reader, u2_t iNode, b8_t	& value)	{ value = st2b8(reader.Reader.View[iNode]); rtrn iNode; }
llc::err_t	llc::jsonObjectGetDecimal	(cnst SJSONReader & reader, u2_t iNode, f3_t	& value)	{ rtrn ::jsonObjectGetDecimal(reader, iNode, value); }
llc::err_t	llc::jsonObjectGetDecimal	(cnst SJSONReader & reader, u2_t iNode, f2_t	& value)	{ rtrn ::jsonObjectGetDecimal(reader, iNode, value); }

// TODO: Finish
llc::err_t	llc::jsonObjectGetIntegerAsBoolean(cnst SJSONReader & reader, u2_t iNode, b8_t & value)	{ s3_t	integer; jsonObjectGetInteger(reader, iNode, integer); value = 0 != integer; rtrn iNode; }
llc::err_t	llc::jsonObjectGetIntegerAsDecimal(cnst SJSONReader & reader, u2_t iNode, f3_t & value)	{ s3_t	integer; jsonObjectGetInteger(reader, iNode, integer); value = f3_t(integer); rtrn iNode; }
llc::err_t	llc::jsonObjectGetDecimalAsInteger(cnst SJSONReader & reader, u2_t iNode, s3_t & value)	{ f3_t	decimal; jsonObjectGetDecimal(reader, iNode, decimal); value = s3_t (decimal); rtrn iNode; }
llc::err_t	llc::jsonObjectGetDecimalAsBoolean(cnst SJSONReader & reader, u2_t iNode, b8_t & value)	{ f3_t	decimal; jsonObjectGetDecimal(reader, iNode, decimal); value = 0 != decimal; rtrn iNode; }
llc::err_t	llc::jsonObjectGetBooleanAsInteger(cnst SJSONReader & reader, u2_t iNode, s3_t & value)	{ b8_t	boolean; jsonObjectGetBoolean(reader, iNode, boolean); value = one_if(boolean); rtrn iNode; }
llc::err_t	llc::jsonObjectGetBooleanAsDecimal(cnst SJSONReader & reader, u2_t iNode, f3_t & value)	{ b8_t	boolean; jsonObjectGetBoolean(reader, iNode, boolean); value = one_if(boolean); rtrn iNode; }
//llc::err_t	llc::jsonObjectGetIntegerAsString (cnst SJSONReader & reader, u2_t iNode, vcst_t 	& value)	{ s3_t	integer; jsonObjectGetInteger(reader, iNode, integer); sc_t tmp[64]; sprintf_s(tmp, "%lli", integer); value = llc::label(tmp); rtrn iNode; }
//llc::err_t	llc::jsonObjectGetDecimalAsString (cnst SJSONReader & reader, u2_t iNode, vcst_t 	& value)	{ f3_t	decimal; jsonObjectGetDecimal(reader, iNode, decimal); value = decimal; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetBooleanAsString (cnst SJSONReader & reader, u2_t iNode, vcst_t 	& value)	{ b8_t		boolean; jsonObjectGetBoolean(reader, iNode, boolean); value = boolean; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetStringAsInteger (cnst SJSONReader & reader, u2_t iNode, i3_t		& value)	{ vcst_t 	string ; jsonObjectGetString (reader, iNode, string ); ::parseJsonNumber(string, value); rtrn iNode; }
//llc::err_t	llc::jsonObjectGetStringAsBoolean (cnst SJSONReader & reader, u2_t iNode, b8_t		& value)	{ vcst_t 	string ; jsonObjectGetString (reader, iNode, string ); value = string.size() ? vcs2b8(string) : false; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetStringAsDecimal (cnst SJSONReader & reader, u2_t iNode, f3_t		& value)	{ vcst_t 	string ; jsonObjectGetString (reader, iNode, string ); ::parseJsonNumber(value = string ; rtrn iNode; }
// 
//llc::err_t	llc::jsonObjectGetAsString	(cnst llc::SJSONReader & reader, u2_t iNode, vcst_t 		& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_STRING ) rtrn jsonObjectGetString (reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_BOOLEAN) { b8_t boolean = false; if_fail_fe(jsonObjectGetBoolean(reader, iNode, boolean)); llc::b82sc(boolean, value); } rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsBoolean	(cnst llc::SJSONReader & reader, u2_t iNode, b8_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_BOOLEAN) rtrn jsonObjectGetBoolean(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_STRING ) { vcst_t  boolean = {}; if_fail_fe(jsonObjectGetString(reader, iNode, boolean)); value = llc::vcs2b8(boolean); }; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, s3_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, i32_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, i16_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, i8_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, u64_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, u32_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, u16_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsInteger	(cnst llc::SJSONReader & reader, u2_t iNode, u8_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) rtrn jsonObjectGetInteger(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsDecimal	(cnst llc::SJSONReader & reader, u2_t iNode, f3_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) rtrn jsonObjectGetDecimal(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) {}; rtrn iNode; }
//llc::err_t	llc::jsonObjectGetAsDecimal	(cnst llc::SJSONReader & reader, u2_t iNode, f2_t	& value)	{ if(reader.Token[iNode].Type == llc::JSON_TYPE_DECIMAL) rtrn jsonObjectGetDecimal(reader, iNode, value); else if(reader.Token[iNode].Type == llc::JSON_TYPE_INTEGER) {}; rtrn iNode; }

#define json_if_fail_fwf if_fail_fwf // rews_if_failed(condition) /// rew_if_failed

llc::err_t	llc::jsonObjectGetAsString	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, vcst_t 	& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetString (reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsBoolean	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, b8_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetBoolean(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u0_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u1_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u2_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u3_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s0_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s1_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s2_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s3_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetInteger(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsDecimal	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, f2_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetDecimal(reader, index, value); } 
llc::err_t	llc::jsonObjectGetAsDecimal	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, f3_t		& value) { s2_t index; json_if_fail_fwf(index = jsonObjectValueGet(reader, iNode, key), "iNode: %" LLC_FMT_S2 ", key: '%.*s', node: '%.*s'.", iNode, (int)key.size(), key.begin(), (int)reader.Reader.View[iNode].size(), reader.Reader.View[iNode].begin()); rtrn jsonObjectGetDecimal(reader, index, value); } 


sttc	llc::err_t	jsonTestAndCloseValue		(llc::SJSONReaderState & stateReader, llc::apod<llc::SJSONToken> & tokens) {
    if_null_fe(stateReader.CurrentElement);
    if_true_vv(1, llc::JSON_TYPE_VALUE != stateReader.CurrentElement->Type);
    llc::err_c			result			= llc::readerCloseType(stateReader, tokens, llc::JSON_TYPE_VALUE, stateReader.IndexCurrentChar + 1);
    stateReader.Flags.ExpectingSeparator	= true;
    rtrn result;
}

sttc	llc::err_t	jsonTestAndCloseKey			(llc::SJSONReaderState & stateReader, llc::apod<llc::SJSONToken> & tokens) {
    if_null_fe(stateReader.CurrentElement);
    if_true_vv(1, llc::JSON_TYPE_KEY != stateReader.CurrentElement->Type);
    stateReader.Flags.ExpectingSeparator	= true;	// actually we expect the separator AFTER calling jsonCloseElement(). However, such function doesn't care about this value, so we can simplify the code by reversing the operations.
    rtrn llc::readerCloseType(stateReader, tokens, llc::JSON_TYPE_KEY, stateReader.IndexCurrentChar + 1);
}

sttc	llc::err_t	jsonCloseOrDiscardEmptyKOrV	(llc::SJSONReaderState & stateReader, llc::apod<llc::SJSONToken> & tokens, llc::JSON_TYPE containerType) {
    llc::err_t				errVal						= 0;
    cnst llc::vcst_t			labelType				= llc::get_value_label(containerType);
    if(tokens[tokens.size() - 1].Type == containerType) {
        json_info_printf("Discarding empty container element at index %" LLC_FMT_S2 " (%.*s). Level: %" LLC_FMT_S2 "", tokens.size() - 1, (int)labelType.size(), labelType.begin(), stateReader.NestLevel);
        if_fail_fe(llc::readerDiscardLevel(stateReader, tokens));
    }
    else {
        json_info_printf("Closing container at index %" LLC_FMT_S2 " (%.*s).", tokens.size() - 1, (int)labelType.size(), labelType.begin());
             if(llc::JSON_TYPE_VALUE	== containerType) errVal = ::jsonTestAndCloseValue	(stateReader, tokens);
        else if(llc::JSON_TYPE_KEY		== containerType) errVal = ::jsonTestAndCloseKey	(stateReader, tokens);
    }
    rtrn errVal;
}

sttc	llc::err_t	jsonParseStringCharacter	(llc::SReader<llc::JSON_TYPE> & reader, llc::vcst_c & jsonText, cnst llc::SJSONParseOptions & )	{
    llc::SJSONReaderState & stateReader = reader.State; llc::apod<llc::SJSONToken> & tokens = reader.Token;
    if(::llc::is_space(stateReader.CharCurrent)) {
        llc::skipToNextCharacter(stateReader.IndexCurrentChar, jsonText);
        --stateReader.IndexCurrentChar;
        stateReader.Flags.Escaping = false;
        rtrn 0;
    }
    if(stateReader.Flags.Escaping && 'u' == stateReader.CharCurrent) {
        stateReader.IndexCurrentChar	+= 1;	// skip the u to get the next 4 digits.
        if_true_fef(jsonText.size() - stateReader.IndexCurrentChar < 4, "End of stream during unicode code point parsing. JSON length: %.*s. Current index: %" LLC_FMT_U2 ".", (int)(jsonText.size() - stateReader.IndexCurrentChar), &jsonText[stateReader.IndexCurrentChar], stateReader.IndexCurrentChar);
        json_info_printf("Unicode code point found: %4.4s", &jsonText[stateReader.IndexCurrentChar]);
        if_fail_fef(tokens.push_back({stateReader.IndexCurrentElement, llc::JSON_TYPE_CODEPOINT, false, {stateReader.IndexCurrentChar, stateReader.IndexCurrentChar + 4}}), "token count: %" LLC_FMT_S2 "", tokens.size());
        stateReader.CurrentElement		= &tokens[stateReader.IndexCurrentElement];
        stateReader.IndexCurrentChar	+= 3;	// Parse unicode code point
    }
    else if(false == stateReader.Flags.Escaping && '\\' == stateReader.CharCurrent) {
        stateReader.Flags.Escaping = true;
        rtrn 0;
    }
    else if(false == stateReader.Flags.Escaping && '"' == stateReader.CharCurrent) {
        if_fail_fef(llc::readerRulesExecute(reader, jsonText), "Failed to close string elment at character %" LLC_FMT_S2 "", stateReader.IndexCurrentChar - 1);
        stateReader.Flags.InsideString = false;
        if_fail_fe(::jsonTestAndCloseValue(stateReader, tokens));
        stateReader.Flags.ExpectingSeparator = true;
    }
    else {
        if_true_fef(((llc::uc_t)stateReader.CharCurrent) < 0x20 || ((llc::uc_t)stateReader.CharCurrent) > 0xFE, "Invalid character: %" LLC_FMT_S2 " (%" LLC_FMT_U2 ") '%c'.", stateReader.CharCurrent, (llc::uc_t)stateReader.CharCurrent, stateReader.CharCurrent);
        if_true_fef(stateReader.Flags.Escaping && 0 > llc::vcst_t{"\\\"bfnrt"}.find(stateReader.CharCurrent), "Cannot escape character: %" LLC_FMT_S2 " (%" LLC_FMT_U2 ") '%c'.", stateReader.CharCurrent, (llc::uc_t)stateReader.CharCurrent, stateReader.CharCurrent);
    }
    stateReader.Flags.Escaping = false;
    rtrn 0;
}

sttc	llc::err_t	jsonParseKeyword			(llc::vcst_t token, llc::JSON_TYPE jsonType, llc::SJSONReaderState & stateReader, llc::apod<llc::SJSONToken> & object, llc::vcst_t jsonAsString)	{
    if_true_fef(token.size() > jsonAsString.size() - stateReader.IndexCurrentChar, "End of stream while parsing token: %.*s.", int(token.size()), token.begin());
    if_true_fef(0 != strncmp(token.begin(), &jsonAsString[stateReader.IndexCurrentChar], token.size()), "Unrecognized token found while looking for '%.*s'.", int(token.size()),	 token.begin());
    json_info_printf("JSON token found: %.*s.", int(token.size()), token.begin());

    llc::SJSONToken			boolElement					= {stateReader.IndexCurrentElement, jsonType, false, {stateReader.IndexCurrentChar, stateReader.IndexCurrentChar + token.size()}};
    if_fail_fef(object.push_back(boolElement), "Failed to push! Out of memory? object count: %" LLC_FMT_U2 ".", object.size());
    stateReader.CurrentElement = &object[stateReader.IndexCurrentElement];
    stateReader.IndexCurrentChar	+= token.size() - 1;
    rtrn 0;
}

sttc	llc::err_t	lengthJsonNumber			(u2_t indexCurrentChar, llc::vcst_t jsonAsString)	{
    u2_c					offset						= indexCurrentChar;
    sc_t					charCurrent					= jsonAsString[indexCurrentChar];
    while(indexCurrentChar < jsonAsString.size() && ('.' == charCurrent || llc::in_range(charCurrent, '0', sc_t('9' + 1)))) {
        ++indexCurrentChar;
        if(indexCurrentChar >= jsonAsString.size())
            break;
        charCurrent			= jsonAsString[indexCurrentChar];
    }
    rtrn indexCurrentChar - offset;
}
sttc	llc::err_t	parseJsonNumber				(llc::SJSONReaderState & stateReader, llc::apod<llc::SJSONToken> & tokens, llc::vcst_t jsonAsString)	{
    u2_c					offset						= stateReader.IndexCurrentChar;
    sc_t					charCurrent					= jsonAsString[offset];
    b8_t					isNegative					= false;
    b8_t					isFloat						= false;
    s2_t					signLength					= ::llc::parseSign({&jsonAsString[offset], jsonAsString.size() - offset}, isNegative, isFloat);
    u2_t					index						= offset + signLength;
    charCurrent			= jsonAsString[index];
    if_true_fef(index < jsonAsString.size() && (charCurrent != '0' && (charCurrent < '1' || charCurrent > '9')), "Character '%c' at index %" LLC_FMT_S2 " is not a number.", charCurrent, index);

    u2_c					sizeNum						= lengthJsonNumber(index, jsonAsString);
    llc::SJSONToken			currentElement				= {stateReader.IndexCurrentElement, isFloat ? llc::JSON_TYPE_DECIMAL : llc::JSON_TYPE_INTEGER, false, {stateReader.IndexCurrentChar, stateReader.IndexCurrentChar + signLength + sizeNum}};
    llc::vcst_t 				numString					= {};
    if_fail_fe(jsonAsString.slice(numString, index, sizeNum));
    if(-1 != llc::find('.', numString))
        currentElement.Type	= llc::JSON_TYPE_DECIMAL;
    if_fail_fe(tokens.push_back(currentElement));
    stateReader.CurrentElement = &tokens[stateReader.IndexCurrentElement];
    json_info_printf("Number found: %.*s. Length: %" LLC_FMT_U2 ". Negative: %s. Float: %s."
        , sizeNum, &jsonAsString[index]
        , sizeNum
        , isNegative	? "true" : "false"
        , isFloat		? "true" : "false"
    );
    stateReader.IndexCurrentChar					+= sizeNum + (index - offset) - 1;
    if(stateReader.IndexCurrentChar + 1 < jsonAsString.size() - 1) {
        charCurrent										= jsonAsString[stateReader.IndexCurrentChar+1];
        if_true_fef(charCurrent != ' '
            && charCurrent != '\t'
            && charCurrent != '\n'
            && charCurrent != '\r'
            && charCurrent != '\n'
            && charCurrent != ']'
            && charCurrent != '}'
            && charCurrent != ','
            , "Invalid number termination: '%c'.", charCurrent);
    }
    rtrn 0;
}

sttc	llc::err_t	jsonCloseContainer			(llc::SReader<llc::JSON_TYPE> & reader, llc::vcst_t jsonText, llc::JSON_TYPE containerType) {
    llc::SJSONReaderState & stateReader = reader.State; llc::apod<llc::SJSONToken> & tokens = reader.Token;
    cnst llc::vcst_t			labelType				= llc::get_value_label(containerType);
    if_fail_fef(::jsonCloseOrDiscardEmptyKOrV(stateReader, tokens, (llc::JSON_TYPE_ARRAY == containerType) ? llc::JSON_TYPE_VALUE : llc::JSON_TYPE_KEY), "Failed to close container at index %" LLC_FMT_S2 " (%.*s).", stateReader.IndexCurrentElement, (int)labelType.size(), labelType.begin());
    if_fail_fe(::llc::readerRulesExecute(reader, jsonText));
    stateReader.Flags.ExpectingSeparator	= false;
    if(stateReader.NestLevel > 0) // Root container isn't inside a value. Every other container is.
        rtrn ::jsonTestAndCloseValue(stateReader, tokens);
    rtrn 0;
}

sinx	llc::err_t	jsonElementIsContainer		(llc::JSON_TYPE jsonType)	{ rtrn llc::JSON_TYPE_OBJECT == jsonType || llc::JSON_TYPE_ARRAY == jsonType; }

sttc llc::err_t jsonRulesSet(llc::SJSONReader & reader) {
    stxp llc::SReaderRule<llc::JSON_TYPE> rules[] =
        { {llc::JSON_TYPE_STRING , "\"", llc::READER_COMMAND_CLOSE_CURRENT, llc::JSON_TYPE_STRING}
        , {llc::JSON_TYPE_KEY    , "\"", llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_STRING, true}
        , {llc::JSON_TYPE_VALUE  , "\"", llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_STRING, true}
        , {llc::JSON_TYPE_KEY    , ":" , llc::READER_COMMAND_CLOSE_CURRENT, llc::JSON_TYPE_KEY}
        , {llc::JSON_TYPE_KEY    , ":" , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_VALUE, true}
        , {llc::JSON_TYPE_OBJECT , "," , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_KEY, true}
        , {llc::JSON_TYPE_ARRAY  , "," , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_VALUE, true}
        , {llc::JSON_TYPE_UNKNOWN, "]" , llc::READER_COMMAND_CLOSE_CURRENT, llc::JSON_TYPE_ARRAY, true}
        , {llc::JSON_TYPE_UNKNOWN, "}" , llc::READER_COMMAND_CLOSE_CURRENT, llc::JSON_TYPE_OBJECT, true}
        , {llc::JSON_TYPE_VALUE  , "false", llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_BOOLEAN, true}
        , {llc::JSON_TYPE_VALUE  , "true" , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_BOOLEAN, true}
        , {llc::JSON_TYPE_VALUE  , "null" , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_NULL, true}
        , {llc::JSON_TYPE_UNKNOWN, "//" , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_COUNT, true}
        , {llc::JSON_TYPE_UNKNOWN, "{" , llc::READER_COMMAND_OPEN_LIST, llc::JSON_TYPE_OBJECT}
        , {llc::JSON_TYPE_UNKNOWN, "{" , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_KEY, true}
        , {llc::JSON_TYPE_UNKNOWN, "[" , llc::READER_COMMAND_OPEN_LIST, llc::JSON_TYPE_ARRAY}
        , {llc::JSON_TYPE_UNKNOWN, "[" , llc::READER_COMMAND_OPEN_TERM, llc::JSON_TYPE_VALUE, true}
        };
    reader.Reader.Rule = rules; rtrn ::llc::size(rules);
}

sttc	llc::err_t	jsonParseDocumentCharacter	(llc::SReader<llc::JSON_TYPE> & reader, llc::vcst_c & jsonText, cnst llc::SJSONParseOptions & )	{
    llc::SJSONReaderState & stateReader = reader.State; llc::apod<llc::SJSONToken> & tokens = reader.Token;
    if(::llc::is_space(stateReader.CharCurrent)) rtrn 0;
    llc::err_t iRule = ::llc::readerRuleFind(reader, jsonText);
    if(0 > iRule && 0 == stateReader.CurrentElement) {
        if_fail_fef(::llc::readerOpenLevel(stateReader, tokens, false, llc::JSON_TYPE_VALUE, stateReader.IndexCurrentChar), "Failed to open root value at index %" LLC_FMT_U2 ".", stateReader.IndexCurrentChar);
        iRule = ::llc::readerRuleFind(reader, jsonText);
    }
    if(0 <= iRule) {
        cnst llc::SReaderRule<llc::JSON_TYPE> & rule = reader.Rule[iRule];
        if(llc::JSON_TYPE_COUNT == rule.Type) {
            llc::err_t nextMatch = llc::find('\n', jsonText, stateReader.IndexCurrentChar);
            stateReader.IndexCurrentChar = 0 <= nextMatch ? nextMatch - 1 : jsonText.size() - 1;
            rtrn 0;
        }
        if(llc::JSON_TYPE_BOOLEAN == rule.Type || llc::JSON_TYPE_NULL == rule.Type) {
            if_true_fef(stateReader.Flags.ExpectingSeparator, "Expected separator, found '%c'.", stateReader.CharCurrent);
            cnst llc::err_t result = ::jsonParseKeyword(rule.Symbol, rule.Type, stateReader, tokens, jsonText);
            if_fail_fe(::jsonTestAndCloseValue(stateReader, tokens));
            rtrn result;
        }
        if(llc::READER_COMMAND_OPEN_LIST == rule.Command) {
            if_true_fef(stateReader.Flags.ExpectingSeparator, "Expected separator, found '%c'.", stateReader.CharCurrent);
            rtrn ::llc::readerRulesExecute(reader, jsonText);
        }
        if(llc::READER_COMMAND_OPEN_TERM == rule.Command) {
            if(llc::JSON_TYPE_STRING == rule.Type) {
                if_true_fef(stateReader.Flags.ExpectingSeparator, "Expected separator, found '%c'.", stateReader.CharCurrent);
                if_fail_fe(::llc::readerRulesExecute(reader, jsonText));
                stateReader.Flags.InsideString = true;
                rtrn 0;
            }
            if_true_fef(false == stateReader.Flags.ExpectingSeparator, "Separator found when not expected at index %" LLC_FMT_U2 ".", stateReader.IndexCurrentChar);
            if_fail_fe(::llc::readerRulesExecute(reader, jsonText));
            stateReader.Flags.ExpectingSeparator = false;
            rtrn 0;
        }
        if(llc::JSON_TYPE_KEY == rule.Type) {
            if_true_fef(false == stateReader.Flags.ExpectingSeparator && llc::JSON_TYPE_KEY != stateReader.CurrentElement->Type, "Separator found when not expected at index %" LLC_FMT_U2 ".", stateReader.IndexCurrentChar);
            stateReader.Flags.ExpectingSeparator = false;
            rtrn ::llc::readerRulesExecute(reader, jsonText);
        }
        if_true_fef(0 == stateReader.CharCurrent, "Character found at invalid position. Index: %" LLC_FMT_U2 ".", stateReader.IndexCurrentChar);
        if_true_fef(llc::JSON_TYPE_OBJECT == rule.Type && llc::JSON_TYPE_KEY == stateReader.CurrentElement->Type && tokens.size() - 1 != (u2_t)stateReader.IndexCurrentElement, "Invalid format: %s", "Keys cannot be left without a value.");
        rtrn ::jsonCloseContainer(reader, jsonText, rule.Type);
    }
    if(0 <= llc::vcst_t{"0123456789.-+"}.find(stateReader.CharCurrent)) {
        if_true_fef(stateReader.Flags.ExpectingSeparator, "Expected separator, found '%c'.", stateReader.CharCurrent);
        if_true_fef(stateReader.Flags.Escaping, "Invalid character found at index %" LLC_FMT_U2 ": %c.", stateReader.IndexCurrentChar, stateReader.CharCurrent);
        if_true_fef(llc::JSON_TYPE_VALUE != stateReader.CurrentElement->Type, "%s", "Number found outside a value.");
        if_fail_fef(::parseJsonNumber(stateReader, tokens, jsonText), "%s", "Error parsing JSON number.");
        rtrn ::jsonTestAndCloseValue(stateReader, tokens);
    }
    if_true_fef(stateReader.Flags.ExpectingSeparator, "Expected separator, found '%c'.", stateReader.CharCurrent);
    rtrn -1;
}

llc::err_t			llc::jsonParseStep			(SJSONReader & reader, vcst_c & jsonText, cnst SJSONParseOptions & options)	{
    if(0 == reader.Reader.Rule.size()) if_fail_fe(::jsonRulesSet(reader));
    rtrn readerParseStep<JSON_TYPE>(reader.Reader, jsonText, [&options](SReader<JSON_TYPE> & tokenReader, vcst_t text) {
        if(tokenReader.State.Flags.InsideString) {
            if_fail_fef(::jsonParseStringCharacter(tokenReader, text, options), "text:%.*s", LLC_VIEW_ARGS(text));
        }
        else {
            if_fail_fef(::jsonParseDocumentCharacter(tokenReader, text, options), "text:%.*s", LLC_VIEW_ARGS(text));
        }
        rtn0;
    });
}

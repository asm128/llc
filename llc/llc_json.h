#include "llc_reader.h"
#include "llc_enum.h"
#include "llc_bit.h"
#include "llc_string.h"
#include "llc_array_static.h"
#include "llc_encoding.h"

#ifndef LLC_JSON_H_23627
#define LLC_JSON_H_23627

namespace llc
{
    GDEFINE_ENUM_TYPE(JSON_TYPE, s0_t);
    GDEFINE_ENUM_VALUE(JSON_TYPE, NULL		,  0);
    GDEFINE_ENUM_VALUE(JSON_TYPE, INTEGER	,  1);
    GDEFINE_ENUM_VALUE(JSON_TYPE, DECIMAL	,  2);
    GDEFINE_ENUM_VALUE(JSON_TYPE, BOOLEAN	,  3);
    GDEFINE_ENUM_VALUE(JSON_TYPE, STRING	,  4);
    GDEFINE_ENUM_VALUE(JSON_TYPE, KEY		,  5);
    GDEFINE_ENUM_VALUE(JSON_TYPE, VALUE		,  6);
    GDEFINE_ENUM_VALUE(JSON_TYPE, OBJECT	,  7);
    GDEFINE_ENUM_VALUE(JSON_TYPE, ARRAY		,  8);
    GDEFINE_ENUM_VALUE(JSON_TYPE, CODEPOINT	,  9);
    GDEFINE_ENUM_VALUE(JSON_TYPE, COUNT		, 10);
    GDEFINE_ENUM_VALUE(JSON_TYPE, UNKNOWN	, -1);

    GDEFINE_FLAG_TYPE(JSON_PARSE_OPTION, u1_t);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, NONE							, 0x0000U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, BUILD_TREE					, 0x0001U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, BUILD_VIEWS					, 0x0002U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, FINAL_INPUT					, 0x0004U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_LINE_COMMENTS			, 0x0008U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_TRAILING_COMMAS			, 0x0010U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_LEADING_PLUS			, 0x0020U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_LEADING_DECIMAL_POINT	, 0x0040U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_TRAILING_DECIMAL_POINT	, 0x0080U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_LEADING_ZEROES			, 0x0100U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_TRAILING_CONTENT		, 0x0200U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, ALLOW_UNESCAPED_CONTROLS		, 0x0400U);
    GDEFINE_FLAG_VALUE(JSON_PARSE_OPTION, CONTAINER_ROOT_ONLY			, 0x0800U);
    tydf bit_field<JSON_PARSE_OPTION> SJSONParseOptions;
    stxp SJSONParseOptions JSON_PARSE_STRICT		= {JSON_PARSE_OPTION_BUILD_TREE | JSON_PARSE_OPTION_BUILD_VIEWS | JSON_PARSE_OPTION_FINAL_INPUT};
    stxp SJSONParseOptions JSON_PARSE_LEGACY_ROOT	= {JSON_PARSE_OPTION(JSON_PARSE_STRICT) | JSON_PARSE_OPTION_CONTAINER_ROOT_ONLY};
    stxp SJSONParseOptions JSON_PARSE_LLC			= {JSON_PARSE_OPTION(JSON_PARSE_STRICT)
        | JSON_PARSE_OPTION_ALLOW_LINE_COMMENTS | JSON_PARSE_OPTION_ALLOW_TRAILING_COMMAS | JSON_PARSE_OPTION_ALLOW_LEADING_PLUS
        | JSON_PARSE_OPTION_ALLOW_LEADING_DECIMAL_POINT | JSON_PARSE_OPTION_ALLOW_TRAILING_DECIMAL_POINT | JSON_PARSE_OPTION_ALLOW_LEADING_ZEROES
        | JSON_PARSE_OPTION_ALLOW_TRAILING_CONTENT | JSON_PARSE_OPTION_ALLOW_UNESCAPED_CONTROLS};



    tydf STokenizerBase<JSON_TYPE> SJSONReader;

    // Reader functions: Populate a SJSONReader structure from an input JSON string.
    err_t			jsonParse			(SJSONReader & reader, vcst_c & jsonText, cnst SJSONParseOptions & options = JSON_PARSE_LLC);
    err_t			jsonParseStep		(SJSONReader & reader, vcst_c & jsonText, cnst SJSONParseOptions & options = JSON_PARSE_LLC);
    stin err_t		jsonParse			(SJSONReader & reader, vcst_c & jsonText, bool buildTree, bool buildViews = true) {
        SJSONParseOptions options = JSON_PARSE_LLC;
        if(buildTree ) options.Set(JSON_PARSE_OPTION_BUILD_TREE );
        if(buildViews) options.Set(JSON_PARSE_OPTION_BUILD_VIEWS);
        rtrn jsonParse(reader, jsonText, options);
    }
    tydf SReaderNode<JSON_TYPE> SJSONNode;
    tydf SToken<JSON_TYPE> SJSONToken;
    tydf SReaderState<JSON_TYPE> SJSONReaderState;
    nsix	err_t	jsonArraySize		(cnst SJSONNode & node)												nxpt	{ rtrn node.Children.size(); }	// returns the index of the JSON element corresponding to the index provided as parameter.
    nsix	err_t	jsonObjectKeyCount	(cnst SJSONNode & node)												nxpt	{ rtrn node.Children.size() / 2; }
    err_t			jsonArrayValueGet	(cnst SJSONNode & node, u2_t index);	// returns the index of the JSON element corresponding to the index provided as parameter.
    err_t			jsonObjectValueGet	(cnst SJSONNode & node, view<cnst vcst_t> views, vcst_t key);
    err_t			jsonObjectKeyList	(cnst SJSONNode & node, as2_t & indices);
    err_t			jsonObjectKeyList	(cnst SJSONNode & node, view<cnst vcst_t> views, aobj<vcst_t> & keys);
    err_t			jsonObjectKeyList	(cnst SJSONNode & node, view<cnst vcst_t> views, as2_t & indices, aobj<vcst_t> & keys);
    err_t			jsonCompareNumber	(cnst SJSONNode & node, view<cnst vcst_t> views, cnst SJSONNode & other, view<cnst vcst_t> otherViews);
    err_t			jsonCompareArray	(cnst SJSONNode & node, view<cnst vcst_t> views, cnst SJSONNode & other, view<cnst vcst_t> otherViews);
    err_t			jsonCompareObject	(cnst SJSONNode & node, view<cnst vcst_t> views, cnst SJSONNode & other, view<cnst vcst_t> otherViews);


    // Access functions: Iterate over children looking for keys or values.
    ndsi	err_t	jsonArraySize		(cnst SJSONReader & json, u2_t iNode)											{ if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonArraySize      (*json[iNode]); }
    ndsi	err_t	jsonObjectKeyCount	(cnst SJSONReader & json, u2_t iNode)											{ if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonObjectKeyCount (*json[iNode]); }
    ndsi	err_t	jsonArrayValueGet	(cnst SJSONReader & json, u2_t iNode, u2_t indexOfValueToGet)					{ if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonArrayValueGet  (*json[iNode], indexOfValueToGet); }
    ndsi	err_t	jsonObjectValueGet	(cnst SJSONReader & json, u2_t iNode, vcst_t key)								{ if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonObjectValueGet (*json[iNode], json.Reader.View, {key.begin(), key.size()}); }
    stin	err_t	jsonObjectKeyList	(cnst SJSONReader & json, u2_t iNode, as2_t & indices)						    { if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonObjectKeyList  (*json[iNode], indices); }
    stin	err_t	jsonObjectKeyList	(cnst SJSONReader & json, u2_t iNode, aobj<vcst_t> & keys)					    { if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonObjectKeyList  (*json[iNode], json.Reader.View, keys); }
    stin	err_t	jsonObjectKeyList	(cnst SJSONReader & json, u2_t iNode, as2_t & indices, aobj<vcst_t> & keys)	    { if_true_fwf(iNode >= json.Reader.Tree.size(), "Invalid node index: %" LLC_FMT_S2 ". Total nodes: %" LLC_FMT_U2, iNode, json.Reader.Tree.size()); if_null_fe(json[iNode]); rtrn jsonObjectKeyList  (*json[iNode], json.Reader.View, indices, keys); }

    ndsi	err_t	jsonCompareArray	(cnst SJSONNode & node, cnst SJSONNode & other, view<cnst vcst_t> views)	{ rtrn jsonCompareArray		(node, views, other, views); }
    ndsi	err_t	jsonCompareObject	(cnst SJSONNode & node, cnst SJSONNode & other, view<cnst vcst_t> views)	{ rtrn jsonCompareObject	(node, views, other, views); }
    ndsi	err_t	jsonCompareNumber	(cnst SJSONNode & node, cnst SJSONNode & other, view<cnst vcst_t> views)	{ rtrn jsonCompareNumber	(node, views, other, views); }

    err_t	jsonObjectGetCString(cnst SJSONReader & reader, u2_t iNode, vcst_t	& value);
    err_t	jsonObjectGetString (cnst SJSONReader & reader, u2_t iNode, vcst_t	& value);
    err_t	jsonObjectGetString (cnst SJSONReader & reader, u2_t iNode, string	& value);
    err_t	jsonObjectGetBoolean(cnst SJSONReader & reader, u2_t iNode, b8_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, u0_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, u1_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, u2_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, u3_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, s0_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, s1_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, s2_t	& value);
    err_t	jsonObjectGetInteger(cnst SJSONReader & reader, u2_t iNode, s3_t	& value);
    err_t	jsonObjectGetDecimal(cnst SJSONReader & reader, u2_t iNode, f2_t	& value);
    err_t	jsonObjectGetDecimal(cnst SJSONReader & reader, u2_t iNode, f3_t	& value);

    // TODO: Finish
    //err_t	jsonObjectGetIntegerAsString (cnst SJSONReader & reader, u2_t iNode, vcst_t	& value);
    err_t	jsonObjectGetIntegerAsBoolean(cnst SJSONReader & reader, u2_t iNode, b8_t	& value);
    err_t	jsonObjectGetIntegerAsDecimal(cnst SJSONReader & reader, u2_t iNode, f3_t	& value);
    err_t	jsonObjectGetDecimalAsInteger(cnst SJSONReader & reader, u2_t iNode, s3_t	& value);
    //err_t	jsonObjectGetDecimalAsString (cnst SJSONReader & reader, u2_t iNode, vcst_t	& value);
    err_t	jsonObjectGetDecimalAsBoolean(cnst SJSONReader & reader, u2_t iNode, b8_t	& value);
    //err_t	jsonObjectGetStringAsInteger (cnst SJSONReader & reader, u2_t iNode, s3_t	& value);
    //err_t	jsonObjectGetStringAsBoolean (cnst SJSONReader & reader, u2_t iNode, b8_t	& value);
    //err_t	jsonObjectGetStringAsDecimal (cnst SJSONReader & reader, u2_t iNode, f3_t	& value);
    err_t	jsonObjectGetBooleanAsInteger(cnst SJSONReader & reader, u2_t iNode, s3_t	& value);
    //err_t	jsonObjectGetBooleanAsString (cnst SJSONReader & reader, u2_t iNode, vcst_t	& value);
    err_t	jsonObjectGetBooleanAsDecimal(cnst SJSONReader & reader, u2_t iNode, f3_t	& value);
    // 
    //err_t	jsonObjectGetAsString	(cnst SJSONReader & reader, u2_t iNode, vcst_t	& value);
    //err_t	jsonObjectGetAsBoolean	(cnst SJSONReader & reader, u2_t iNode, b8_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, u0_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, u1_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, u2_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, u3_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, s0_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, s1_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, s2_t	& value);
    //err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, s3_t	& value);
    //err_t	jsonObjectGetAsDecimal	(cnst SJSONReader & reader, u2_t iNode, f2_t	& value);
    //err_t	jsonObjectGetAsDecimal	(cnst SJSONReader & reader, u2_t iNode, f3_t	& value);

    err_t	jsonObjectGetAsString	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, vcst_t	& value);
    err_t	jsonObjectGetAsBoolean	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, b8_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u0_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u1_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u2_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, u3_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s0_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s1_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s2_t	& value);
    err_t	jsonObjectGetAsInteger	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, s3_t	& value);
    err_t	jsonObjectGetAsDecimal	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, f2_t	& value);
    err_t	jsonObjectGetAsDecimal	(cnst SJSONReader & reader, u2_t iNode, vcst_t key, f3_t	& value);

    stct SJSONFile {
        string			Bytes					= {};
        SJSONReader		Reader					= {};
    };

    tydf keyval<vcst_t, SJSONFile>	TKeyValJSONFile;

    err_t			jsonFileRead			(SJSONFile & file, vcst_t filename);
    err_t			jsonWrite				(cnst SJSONNode * node, cnst view<vcst_c> & jsonViews, asc_t & output);
    err_t			jsonArraySplit			(cnst SJSONNode & jsonArrayToSplit, view<cnst vcst_t> jsonViews, u2_c blockSize, aobj<string> & outputJsons);

    stct SJSONFieldBinding {
        vcst_t			Field					= {};
        JSON_TYPE		Type					= {};
    };

    err_t			jsonMapToFields			(as2_t & indicesOfFields, view<cnst SJSONFieldBinding> fields, view<cnst keyval<vcst_t>> fieldMaps);
    err_t			jsonFieldsToMap			(as2_t & indicesOfFields, view<cnst SJSONFieldBinding> fields, view<cnst keyval<vcst_t>> fieldMaps);
    stxp err_t		jsonToCodePoint			(vcst_t input, u2_t & unicode, u2_t & sequenceLength) {
        sequenceLength                                  = 0;
        cnst auto decodeHexadecimal = [](vcst_t digits, u2_t & decoded) constexpr -> err_t {
            if(digits.size() < 4)
                rtrn -1;
            decoded                                     = 0;
            cnst vcst_t symbols                         = "0123456789abcdef";
            for(u2_t iDigit = 0; iDigit < 4; ++iDigit) {
                sc_t symbol                             = digits.begin()[iDigit];
                if(symbol >= 'A' && symbol <= 'F')
                    symbol                              = (sc_t)(symbol + ('a' - 'A'));
                cnst err_t value                        = symbols.find(symbol);
                if(0 > value)
                    rtrn -1;
                decoded                                 = (decoded << 4) | (u2_t)value;
            }
            rtrn 0;
        };
        if_fail_e(decodeHexadecimal(input, unicode));
        sequenceLength                                  = 4;
        if(unicode < 0xD800 || unicode > 0xDFFF)
            rtrn 0;
        if(unicode > 0xDBFF || input.size() < 10 || input.begin()[4] != '\\' || input.begin()[5] != 'u')
            rtrn -1;
        u2_t surrogatePair                              = {};
        if_fail_e(decodeHexadecimal({input.begin() + 6, 4U}, surrogatePair));
        if(surrogatePair < 0xDC00 || surrogatePair > 0xDFFF)
            rtrn -1;
        unicode                                         = 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
        sequenceLength                                  = 10;
        rtrn 0;
    }
    err_t			jsonToCodePoint			(vcst_t input, u2_t & unicode);
    stxp err_t		jsonStringDecode		(vcst_t encoded, vstr_t decoded) {
        u2_t iDecoded                                   = 0;
        for(u2_t iEncoded = 0; iEncoded < encoded.size(); ++iEncoded) {
            sc_t value                                  = encoded.begin()[iEncoded];
            if('\\' == value) {
                if(++iEncoded >= encoded.size())
                    rtrn -1;
                value                                   = encoded.begin()[iEncoded];
                switch(value) {
                case '"': case '\\': case '/': break;
                case 'b': value = '\b'; break;
                case 'f': value = '\f'; break;
                case 'n': value = '\n'; break;
                case 'r': value = '\r'; break;
                case 't': value = '\t'; break;
                case 'u': {
                    u2_t codePoint = {}, sequenceLength = {};
                    if_fail_e(jsonToCodePoint({encoded.begin() + iEncoded + 1, encoded.size() - iEncoded - 1}, codePoint, sequenceLength));
                    cnst err_t utf8Length                = utf8FromCodePoint(codePoint, {&decoded[iDecoded], decoded.size() - iDecoded});
                    if_fail_e(utf8Length);
                    iDecoded                            += utf8Length;
                    iEncoded                            += sequenceLength;
                    continue;
                }
                default: rtrn -1;
                }
            }
            if(iDecoded >= decoded.size())
                rtrn -1;
            decoded[iDecoded++]                          = value;
        }
        rtrn iDecoded;
    }
    tplN2usinx err_t	jsonStringDecode		(vcst_t encoded, sstring<N> & decoded) {
        cnst err_t count                                = jsonStringDecode(encoded, {decoded.Storage, N ? N - 1 : 0});
        if(0 > count) {
            decoded.Count                               = 0;
            if constexpr(N)
                decoded.Storage[0]                      = 0;
            rtrn count;
        }
        decoded.Count                                   = (u2_t)count;
        decoded.Storage[count]                          = 0;
        rtrn count;
    }
    err_t			jsonStringDecode		(vcst_t encoded, string & decoded);
} // namespace

#endif // LLC_JSON_H_23627

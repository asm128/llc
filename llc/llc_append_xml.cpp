#include "llc_string_compose.h"
#include "llc_append_xml.h"

llc::err_t	llc::appendXmlOpenTag		(asc_t & output, vcst_c & tagName) 							{ return append_strings(output, '<', tagName); }
llc::err_t	llc::appendXmlTagClosing	(asc_t & output, vcst_c & tagName) 							{ return append_strings(output, "</", tagName, '>'); }
llc::err_t	llc::appendXmlTagOpening	(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes)	{
	return tagAttributes.size()
		? append_strings(output, '<', tagName, ' ', tagAttributes, " >")
		: append_strings(output, '<', tagName, '>')
		;
}
llc::err_t	llc::appendXmlTagVoid		(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes) {
	return tagAttributes.size()
		? append_strings(output, '<', tagName, ' ', tagAttributes, " >")
		: append_strings(output, '<', tagName, " />")
		;
}
llc::err_t	llc::appendXmlTag			(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes, vcst_c & innerHtml) {
	return tagAttributes.size()
		? append_strings(output, '<', tagName, ' ', tagAttributes, " >", innerHtml, "</", tagName, '>')
		: append_strings(output, '<', tagName, '>', innerHtml, "</", tagName, '>')
		;
}
llc::err_t	llc::appendXmlAttr			(asc_t & output, vcst_c & attrName, vcst_c & attrValue)	{
	return attrValue.size()
		? append_strings(output, " ", attrName, "=\"", attrValue, '"')
		: append_strings(output, " ", attrName)
		;
}
llc::err_t	llc::appendXmlTag			(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes, cnst FAppend & funcAppend) {
	::llc::s2_t			result						= 0;

					{ s2_t _result; if_fail_fe(_result = appendXmlTagOpening(output, tagName, tagAttributes)); 	result += _result; }
	if(funcAppend)	{ s2_t _result; if_fail_fe(_result = funcAppend(output));											result += _result; }
					{ s2_t _result; if_fail_fe(_result = appendXmlTagClosing(output, tagName)); 					result += _result; }
	return result;
}
llc::err_t	llc::appendXmlTag			(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes, cnst function<llc::err_t()> & funcAppend) {
	::llc::s2_t			result						= 0;

					{ ::llc::s2_t _result; if_fail_fe(_result = appendXmlTagOpening(output, tagName, tagAttributes)); 	result += _result; }
	if(funcAppend)	{ ::llc::s2_t _result; if_fail_fe(_result = funcAppend());												result += _result; }
					{ ::llc::s2_t _result; if_fail_fe(_result = appendXmlTagClosing(output, tagName)); 					result += _result; }
	return result;
}
llc::err_t	llc::appendXmlTag			(asc_t & output, vcst_c & tagName, cnst function<err_t()> & funcAppendAttrs, cnst function<llc::err_t()> & funcAppend) {
	::llc::s2_t			result						= 0;
	if(!funcAppendAttrs)
		return appendXmlTag(output, tagName, vcst_t{}, funcAppend);

					{ ::llc::s2_t _result; if_fail_fe(_result = append_strings(output, '<', tagName, ' '));	result += _result; }
					{ ::llc::s2_t _result; if_fail_fe(_result = funcAppendAttrs());								result += _result; }
					{ ::llc::s2_t _result; if_fail_fe(_result = append_string(output, " >"));						result += _result; }
	if(funcAppend)	{ ::llc::s2_t _result; if_fail_fe(_result = funcAppend());									result += _result; }
					{ ::llc::s2_t _result; if_fail_fe(_result = appendXmlTagClosing(output, tagName));		result += _result; }
	return result;
}

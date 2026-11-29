#include "llc_string_compose.h"

#ifndef LLC_APPEND_XML_H
#define LLC_APPEND_XML_H

namespace llc
{
	err_t	appendXmlAttr		(asc_t & output, vcst_c & attrName, vcst_c & attrValue = {});
	err_t	appendXmlOpenTag	(asc_t & output, vcst_c & tagName);
	err_t	appendXmlTagVoid	(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes = {});
	err_t	appendXmlTagOpening	(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes = {});
	err_t	appendXmlTagClosing	(asc_t & output, vcst_c & tagName);
	err_t	appendXmlTag		(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes = {}, vcst_c & innerHtml = {});
	err_t	appendXmlTag		(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes, cnst FAppend & funcAppend);
	err_t	appendXmlTag		(asc_t & output, vcst_c & tagName, vcst_c & tagAttributes, cnst function<err_t()> & funcAppend);
	err_t	appendXmlTag		(asc_t & output, vcst_c & tagName, cnst function<err_t()> & funcAppendAttributes, const function<err_t()> & funcAppend);

} // namespace 

#endif // LLC_APPEND_XML_H

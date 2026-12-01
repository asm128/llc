#include "llc_cgi_runtime.h"
#include "llc_parse.h"
#include "llc_keyval_view.h"

LLC_USING_TYPEINT();
LLC_USING_APOD();
LLC_USING_VIEW();
LLC_USING_ASTATIC();

llc::err_t			llc::httpRequestInit			(SHTTPAPIRequest & requestReceived, cnst SCGIRuntimeValues & runtimeValues, b8_c bLogCGIEnviron)	{
	view<cnst kv<vcst_t>>			environViews			= runtimeValues.RuntimeValues.EntryPointArgs.Environment;
	vcst_t							remoteAddr;
	b8_c						isCGIEnviron					= -1 != ::llc::find("REMOTE_ADDR", environViews, remoteAddr);	// Find out if the program is being called as a CGI script.
	requestReceived.IsCGIEnviron	= isCGIEnviron;
	if(bLogCGIEnviron && isCGIEnviron)
		writeCGIEnvironToFile(environViews);

	{	// Try to load query from querystring and request body
		cnst s2_t						offset				= ::llc::find("REQUEST_METHOD", ::llc::view<cnst ::llc::kv<vcst_t>>{environViews.begin(), environViews.size()});
		::llc::string					enumValue			= (-1 == offset) ? vcst_t("GET") : environViews[offset].Val;
		requestReceived.Method		= get_value<HTTP_METHOD>(enumValue);//::llc::VALUE -1 == ::llc::keyValVerify(environViews, "REQUEST_METHOD", "POST") && -1 == ::llc::keyValVerify(environViews, "REQUEST_METHOD", "post") ? ::llc::HTTP_METHOD_GET : ::llc::HTTP_METHOD_POST;
		if(-1 == (s0_t)requestReceived.Method)
			requestReceived.Method							= HTTP_METHOD_GET;
		::llc::find("SCRIPT_NAME", environViews, requestReceived.Script);
		::llc::find("PATH_INFO", environViews, requestReceived.Path);
		::llc::find("QUERY_STRING", environViews, requestReceived.QueryString);
		::llc::find("REMOTE_ADDR", environViews, requestReceived.Ip);
		::llc::find("REMOTE_IP", environViews, requestReceived.Port);

		requestReceived.ContentBody						= runtimeValues.Content.Body;
		requestReceived.QueryStringElements				= runtimeValues.QueryStringElements;
		requestReceived.QueryStringKeyVals				= runtimeValues.QueryStringKeyVals;
	}
	if(false == isCGIEnviron && runtimeValues.RuntimeValues.EntryPointArgs.Positionals.size()) {	// Get query from command line instead of CGI environ
		requestReceived.Path							= runtimeValues.RuntimeValues.EntryPointArgs.Positionals[0];
		if(requestReceived.Path.size() > 2) {
			if('"' == requestReceived.Path[0])
				requestReceived.Path							= {&requestReceived.Path[1], requestReceived.Path.size() - 2};

			cnst s2_t										queryStringStart					= ::llc::find('?', requestReceived.Path);
			if(0 <= queryStringStart) {
				requestReceived.QueryString						= {&requestReceived.Path[queryStringStart + 1], requestReceived.Path.size() - (u2_t)queryStringStart - 1};
				requestReceived.Path							= {&requestReceived.Path[0], (u2_t)queryStringStart};

				//::llc::vcst_t								querystring;
				::llc::querystring_split(requestReceived.QueryString, requestReceived.QueryStringElements);
				requestReceived.QueryStringKeyVals.resize(requestReceived.QueryStringElements.size());
				for(u2_t iKeyVal = 0; iKeyVal < requestReceived.QueryStringKeyVals.size(); ++iKeyVal) {
					::llc::kv<vcst_t>								& keyValDst				= requestReceived.QueryStringKeyVals[iKeyVal];
					::llc::keyval_split(requestReceived.QueryStringElements[iKeyVal], keyValDst);
				}
			}
		}
	}
	if(requestReceived.Path.size() && requestReceived.Path[0] == '/')
		if_fail_fe(requestReceived.Path.slice(requestReceived.Path, 1));
	return isCGIEnviron ? 1 : 0;
}

sttc	llc::err_t cgiLoadContentType			(::llc::CGI_MEDIA_TYPE & contentType, cnst ::llc::vcst_t & strContentType)	{
	if_true_vef(-1, 0 == strContentType.size(), "%s", "No input string");
	sttc	::llc::vcst_t						content_types []			=
		{ "application/javascript"
		, "application/json"
		, "application/x-www-form-urlencoded"
		, "application/xml"
		, "application/zip"
		, "application/pdf"
		, "application/sql"
		, "application/graphql"
		, "application/ld+json"
		, "application/msword"
		, "application/vnd.openxmlformats-officedocument.wordprocessingml.document"
		, "application/vnd.ms-excel"
		, "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet"
		, "application/vnd.ms-powerpoint"
		, "application/vnd.openxmlformats-officedocument.presentationml.presentation"
		, "application/vnd.oasis.opendocument.text"
		, "audio/mpeg"
		, "audio/ogg"
		, "multipart/form-data"
		, "text/css"
		, "text/html"
		, "text/xml"
		, "text/csv"
		, "text/plain"
		, "image/png"
		, "image/jpeg"
		, "image/gif"
		};

	::llc::CGI_MEDIA_TYPE									val;
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_JAVASCRIPT															); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_JSON																); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_X_WWW_FORM_URLENCODED												); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_XML																); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_ZIP																); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_PDF																); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_SQL																); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_GRAPHQL															); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_LD_JSON															); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_MSWORD_DOC															); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_WORDPROCESSINGML_DOCUMENT_DOCX	); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MS_EXCEL_XLS													); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_SPREADSHEETML_SHEET_XLSX			); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MS_POWERPOINT_PPT												); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_PRESENTATIONML_PRESENTATION_PPTX	); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OASIS_OPENDOCUMENT_TEXT_ODT									); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_AUDIO_MPEG																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_AUDIO_OGG																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_MULTIPART_FORM_DATA															); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_TEXT_CSS																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_TEXT_HTML																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_TEXT_XML																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_TEXT_CSV																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_IMAGE_PNG																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_IMAGE_JPEG																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	(val = ::llc::CGI_MEDIA_TYPE_IMAGE_GIF																		); if(0 == strncmp(strContentType.begin(), content_types[val].begin(), content_types[val].size())) { contentType = val; }
	return 0;
}

sttc	llc::err_t cgiLoadAddr		(::llc::SIPv4End & remoteIP, ::llc::vcst_t & strRemoteIP, cnst ::llc::vcst_t& strRemotePort) {
	remoteIP.Port			= 0;
	::llc::parseIntegerDecimal(strRemotePort, remoteIP.Port);

	if(strRemoteIP.size()) {
		u2_t					iOffset			= 0;
		u2_t					iEnd			= 0;
		remoteIP.IP				= 0;
		for(u0_t iVal = 0; iVal < 4; ++iVal) {
			while(iEnd < strRemoteIP.size()) {
				::llc::sc_c curChar = strRemoteIP[iEnd];
				if( curChar == '.'
				 ||	curChar == ':'
				 ||	curChar == '\0'
				 || (iEnd - iOffset) > 3	// 3 digit max
				)
					break;
				++iEnd;
			}
			u0_t			valueRead	= 0;
			::llc::parseIntegerDecimal({&strRemoteIP[iOffset], iEnd - iOffset}, valueRead);

			remoteIP.IP	|= ::llc::byte_to<u2_t>(valueRead, iVal);

			iOffset		= iEnd + 1;
			iEnd		= iOffset;
		}
		if(0 == strRemotePort.size() && iOffset < strRemoteIP.size()) {
			if_fail_fe(llc::parseIntegerDecimal({&strRemoteIP[iOffset], strRemoteIP.size() - iOffset}, remoteIP.Port));
		}
	}
	return 0;
}

sttc	llc::err_t cgiLoadFormData	(::llc::SCGIRuntimeValues & runtimeValues, cnst ::llc::vcst_t & strContent)	{
	(void)runtimeValues, (void)strContent;
	return 0;
}

sttc	llc::err_t cgiLoadContent	(::llc::SCGIRuntimeValues & runtimeValues, cnst ::llc::CGI_MEDIA_TYPE contentType, cnst ::llc::vcst_t & strContent)	{
	switch(contentType) {
	default: break;
	case ::llc::CGI_MEDIA_TYPE_MULTIPART_FORM_DATA:
		::cgiLoadFormData(runtimeValues, strContent);
		break;
	}
	return 0;
}

llc::err_t 		llc::cgiRuntimeValuesLoad	(::llc::SCGIRuntimeValues & cgiRuntimeValues)	{
	::llc::view<cnst ::llc::kv<vcst_t>>	environViews			= cgiRuntimeValues.RuntimeValues.EntryPointArgs.Environment;
	//for(u2_t iEnviron = 0; iEnviron < environViews.size(); ++iEnviron)
	//	info_printf("CGI Environ (original): '%.*s = %.*s'.", LLC_VIEW_ARGS(environViews[iEnviron].Key), LLC_VIEW_ARGS(environViews[iEnviron].Val));

	{
		::llc::vcst_t					querystring;
		if_fail_fe(::llc::find("QUERY_STRING", environViews, querystring));
		if_fail_fe(::llc::querystring_split(querystring, cgiRuntimeValues.QueryStringElements));
		if_fail_fe(cgiRuntimeValues.QueryStringKeyVals.resize(cgiRuntimeValues.QueryStringElements.size()));
		for(u2_t iKeyVal = 0; iKeyVal < cgiRuntimeValues.QueryStringKeyVals.size(); ++iKeyVal) {
			::llc::kv<vcst_t>	& keyValDst				= cgiRuntimeValues.QueryStringKeyVals[iKeyVal];
			if_fail_fe(::llc::keyval_split(cgiRuntimeValues.QueryStringElements[iKeyVal], keyValDst));
		}
	}
	{
		::llc::vcst_t					contentype;
		if_fail_fe(::llc::find("CONTENT_TYPE", environViews, contentype));
		if(contentype.size())
			if_fail_fe(::cgiLoadContentType(cgiRuntimeValues.Content.Type, contentype));
	}
	{
		::llc::vcst_t					remoteIP	;
		::llc::vcst_t					remotePORT	;
		if_fail_fe(::llc::find("REMOTE_IP", environViews, remoteIP	));
		if_fail_fe(::llc::find("REMOTE_PORT", environViews, remotePORT	));
		if_fail_fe(::cgiLoadAddr(cgiRuntimeValues.RemoteIP, remoteIP, remotePORT));
	}
	{
		::llc::vcst_t								contentLength;
		if_fail_fe(::llc::find("CONTENT_LENGTH"	, environViews, contentLength));
		cgiRuntimeValues.Content.Length						= 0;
		if_fail_fe(::llc::parseIntegerDecimal(contentLength, cgiRuntimeValues.Content.Length));
	}
	if_fail_fe(cgiRuntimeValues.Content.Body.resize(cgiRuntimeValues.Content.Length));
	if_true_fe(cgiRuntimeValues.Content.Length != fread(cgiRuntimeValues.Content.Body.begin(), 1, cgiRuntimeValues.Content.Length, stdin));
	//memset(cgiRuntimeValues.Content.Body.begin(), 0, cgiRuntimeValues.Content.Body.size());
	//u2_t												iChar							= 0;
	//int														iArg							= 0;
	//while(iChar < cgiRuntimeValues.Content.Length && (iArg = getc(stdin)) != -1)
	//	cgiRuntimeValues.Content.Body[iChar++]				= (sc_t)iArg;

	::cgiLoadContent(cgiRuntimeValues, cgiRuntimeValues.Content.Type, cgiRuntimeValues.Content.Body);
	return 0;
}

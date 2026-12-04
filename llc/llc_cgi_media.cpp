#include "llc_cgi_runtime.h"
#include "llc_path.h"
#include "llc_stdstring.h"

stxp ::llc::vcst_t CGI_MEDIA_TYPE_NAMES[] =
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
	, "application/octet-stream"
	, "application/vnd.microsoft.portable-executable"
	, "application/x-archive"
	, "application/x-object"
	, "application/x-executable"
	, "application/gzip"
	, "application/x-bzip2"
	, "application/x-7z-compressed"
	, "application/vnd.rar"
	, "audio/wav"
	, "image/bmp"
	, "image/tiff"
	, "image/webp"
	, "video/mp4"
	};

static_assert(::llc::size(CGI_MEDIA_TYPE_NAMES) == ::llc::CGI_MEDIA_TYPE_COUNT);

stct SCGIMediaExtension {
	::llc::vcst_t Extension;
	::llc::CGI_MEDIA_TYPE MediaType;
};

stxp SCGIMediaExtension CGI_MEDIA_EXTENSIONS[] =
	{ {"js"     , ::llc::CGI_MEDIA_TYPE_APPLICATION_JAVASCRIPT}
	, {"mjs"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_JAVASCRIPT}
	, {"json"   , ::llc::CGI_MEDIA_TYPE_APPLICATION_JSON}
	, {"xml"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_XML}
	, {"zip"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_ZIP}
	, {"pdf"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_PDF}
	, {"sql"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_SQL}
	, {"graphql", ::llc::CGI_MEDIA_TYPE_APPLICATION_GRAPHQL}
	, {"jsonld" , ::llc::CGI_MEDIA_TYPE_APPLICATION_LD_JSON}
	, {"doc"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_MSWORD_DOC}
	, {"docx"   , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_WORDPROCESSINGML_DOCUMENT_DOCX}
	, {"xls"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MS_EXCEL_XLS}
	, {"xlsx"   , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_SPREADSHEETML_SHEET_XLSX}
	, {"ppt"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MS_POWERPOINT_PPT}
	, {"pptx"   , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_PRESENTATIONML_PRESENTATION_PPTX}
	, {"odt"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OASIS_OPENDOCUMENT_TEXT_ODT}
	, {"mp3"    , ::llc::CGI_MEDIA_TYPE_AUDIO_MPEG}
	, {"ogg"    , ::llc::CGI_MEDIA_TYPE_AUDIO_OGG}
	, {"css"    , ::llc::CGI_MEDIA_TYPE_TEXT_CSS}
	, {"html"   , ::llc::CGI_MEDIA_TYPE_TEXT_HTML}
	, {"htm"    , ::llc::CGI_MEDIA_TYPE_TEXT_HTML}
	, {"csv"    , ::llc::CGI_MEDIA_TYPE_TEXT_CSV}
	, {"txt"    , ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN}
	, {"md"     , ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN}
	, {"c"      , ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN}
	, {"h"      , ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN}
	, {"cpp"    , ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN}
	, {"hpp"    , ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN}
	, {"png"    , ::llc::CGI_MEDIA_TYPE_IMAGE_PNG}
	, {"jpg"    , ::llc::CGI_MEDIA_TYPE_IMAGE_JPEG}
	, {"jpeg"   , ::llc::CGI_MEDIA_TYPE_IMAGE_JPEG}
	, {"gif"    , ::llc::CGI_MEDIA_TYPE_IMAGE_GIF}
	, {"dll"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MICROSOFT_PORTABLE_EXECUTABLE}
	, {"exe"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MICROSOFT_PORTABLE_EXECUTABLE}
	, {"sys"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MICROSOFT_PORTABLE_EXECUTABLE}
	, {"ocx"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MICROSOFT_PORTABLE_EXECUTABLE}
	, {"lib"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_ARCHIVE}
	, {"a"      , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_ARCHIVE}
	, {"obj"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_OBJECT}
	, {"o"      , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_OBJECT}
	, {"elf"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_EXECUTABLE}
	, {"so"     , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_EXECUTABLE}
	, {"gz"     , ::llc::CGI_MEDIA_TYPE_APPLICATION_GZIP}
	, {"bz2"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_BZIP2}
	, {"7z"     , ::llc::CGI_MEDIA_TYPE_APPLICATION_X_7Z_COMPRESSED}
	, {"rar"    , ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_RAR}
	, {"wav"    , ::llc::CGI_MEDIA_TYPE_AUDIO_WAV}
	, {"wave"   , ::llc::CGI_MEDIA_TYPE_AUDIO_WAV}
	, {"bmp"    , ::llc::CGI_MEDIA_TYPE_IMAGE_BMP}
	, {"dib"    , ::llc::CGI_MEDIA_TYPE_IMAGE_BMP}
	, {"tif"    , ::llc::CGI_MEDIA_TYPE_IMAGE_TIFF}
	, {"tiff"   , ::llc::CGI_MEDIA_TYPE_IMAGE_TIFF}
	, {"webp"   , ::llc::CGI_MEDIA_TYPE_IMAGE_WEBP}
	, {"mp4"    , ::llc::CGI_MEDIA_TYPE_VIDEO_MP4}
	, {"m4v"    , ::llc::CGI_MEDIA_TYPE_VIDEO_MP4}
	};

llc::vcst_t llc::cgiMediaTypeName(CGI_MEDIA_TYPE mediaType) {
	rtrn 0 <= mediaType && mediaType < CGI_MEDIA_TYPE_COUNT ? CGI_MEDIA_TYPE_NAMES[mediaType] : ::llc::vcst_t{};
}

llc::err_t llc::cgiMediaTypeFromText(CGI_MEDIA_TYPE & mediaType, vcst_t text) {
	mediaType = CGI_MEDIA_TYPE_INVALID;
	if_true_vef(-1, !text.size(), "%s", "No input string");
	cnst ::llc::err_t found = ::llc::view<cnst ::llc::vcst_t>{CGI_MEDIA_TYPE_NAMES}.find([&](cnst ::llc::vcst_t & name) { rtrn text.size() >= name.size() && 0 == memcmp(text.begin(), name.begin(), name.size()); });
	if_fail_fe(found);
	mediaType = (::llc::CGI_MEDIA_TYPE)found;
	rtrn mediaType;
}

llc::err_t llc::cgiMediaTypeFromFilename(CGI_MEDIA_TYPE & mediaType, vcst_t filename) {
	mediaType = CGI_MEDIA_TYPE_APPLICATION_OCTET_STREAM;
	::llc::vcst_t name = filename;
	(void)::llc::pathFilename(filename, name);
	cnst ::llc::err_t dot = name.rfind('.');
	if(dot < 0 || (::llc::u2_t)dot + 1 >= name.size())
		rtrn mediaType;
	::llc::vcst_t extensionView = {};
	if_fail_fe(name.slice(extensionView, (::llc::u2_t)dot + 1));
	::llc::string extension = extensionView;
	if_fail_fe(::llc::tolower(extension));
	cnst ::llc::err_t found = ::llc::view<cnst SCGIMediaExtension>{CGI_MEDIA_EXTENSIONS}.find([&](cnst SCGIMediaExtension & entry) { rtrn extension == entry.Extension; });
	if(0 <= found)
		mediaType = CGI_MEDIA_EXTENSIONS[found].MediaType;
	rtrn mediaType;
}

llc::err_t llc::cgiMediaTypeDetect(CGI_MEDIA_TYPE & mediaType, vcst_t filename, vcu0_t prefix) {
	if_fail_fe(::llc::cgiMediaTypeFromFilename(mediaType, filename));
	cnst ::llc::u0_t * bytes = prefix.begin();
	if(prefix.size() >= 8 && 0 == memcmp(bytes, "\x89PNG\r\n\x1A\n", 8)) mediaType = CGI_MEDIA_TYPE_IMAGE_PNG;
	else if(prefix.size() >= 3 && 0xFF == bytes[0] && 0xD8 == bytes[1] && 0xFF == bytes[2]) mediaType = CGI_MEDIA_TYPE_IMAGE_JPEG;
	else if(prefix.size() >= 6 && (0 == memcmp(bytes, "GIF87a", 6) || 0 == memcmp(bytes, "GIF89a", 6))) mediaType = CGI_MEDIA_TYPE_IMAGE_GIF;
	else if(prefix.size() >= 12 && 0 == memcmp(bytes, "RIFF", 4) && 0 == memcmp(bytes + 8, "WAVE", 4)) mediaType = CGI_MEDIA_TYPE_AUDIO_WAV;
	else if(prefix.size() >= 12 && 0 == memcmp(bytes, "RIFF", 4) && 0 == memcmp(bytes + 8, "WEBP", 4)) mediaType = CGI_MEDIA_TYPE_IMAGE_WEBP;
	else if(prefix.size() >= 4 && 0 == memcmp(bytes, "%PDF", 4)) mediaType = CGI_MEDIA_TYPE_APPLICATION_PDF;
	else if(prefix.size() >= 2 && 'M' == bytes[0] && 'Z' == bytes[1]) mediaType = CGI_MEDIA_TYPE_APPLICATION_VND_MICROSOFT_PORTABLE_EXECUTABLE;
	else if(prefix.size() >= 8 && 0 == memcmp(bytes, "!<arch>\n", 8)) mediaType = CGI_MEDIA_TYPE_APPLICATION_X_ARCHIVE;
	else if(prefix.size() >= 4 && 0x7F == bytes[0] && 'E' == bytes[1] && 'L' == bytes[2] && 'F' == bytes[3]) mediaType = CGI_MEDIA_TYPE_APPLICATION_X_EXECUTABLE;
	else if(prefix.size() >= 4 && 0 == memcmp(bytes, "OggS", 4)) mediaType = CGI_MEDIA_TYPE_AUDIO_OGG;
	else if(prefix.size() >= 3 && 0 == memcmp(bytes, "ID3", 3)) mediaType = CGI_MEDIA_TYPE_AUDIO_MPEG;
	else if(prefix.size() >= 2 && 0x1F == bytes[0] && 0x8B == bytes[1]) mediaType = CGI_MEDIA_TYPE_APPLICATION_GZIP;
	else if(prefix.size() >= 3 && 0 == memcmp(bytes, "BZh", 3)) mediaType = CGI_MEDIA_TYPE_APPLICATION_X_BZIP2;
	else if(prefix.size() >= 6 && 0 == memcmp(bytes, "7z\xBC\xAF\x27\x1C", 6)) mediaType = CGI_MEDIA_TYPE_APPLICATION_X_7Z_COMPRESSED;
	else if(prefix.size() >= 7 && (0 == memcmp(bytes, "Rar!\x1A\x07\x00", 7) || (prefix.size() >= 8 && 0 == memcmp(bytes, "Rar!\x1A\x07\x01\x00", 8)))) mediaType = CGI_MEDIA_TYPE_APPLICATION_VND_RAR;
	else if(prefix.size() >= 2 && 'B' == bytes[0] && 'M' == bytes[1]) mediaType = CGI_MEDIA_TYPE_IMAGE_BMP;
	else if(prefix.size() >= 4 && (0 == memcmp(bytes, "II*\0", 4) || 0 == memcmp(bytes, "MM\0*", 4))) mediaType = CGI_MEDIA_TYPE_IMAGE_TIFF;
	else if(prefix.size() >= 8 && 0 == memcmp(bytes + 4, "ftyp", 4)) mediaType = CGI_MEDIA_TYPE_VIDEO_MP4;
	else if(prefix.size() >= 4 && 'P' == bytes[0] && 'K' == bytes[1] && (3 == bytes[2] || 5 == bytes[2] || 7 == bytes[2]) && (4 == bytes[3] || 6 == bytes[3] || 8 == bytes[3])) {
		if(mediaType != CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_WORDPROCESSINGML_DOCUMENT_DOCX
		&& mediaType != CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_SPREADSHEETML_SHEET_XLSX
		&& mediaType != CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_PRESENTATIONML_PRESENTATION_PPTX
		&& mediaType != CGI_MEDIA_TYPE_APPLICATION_VND_OASIS_OPENDOCUMENT_TEXT_ODT)
			mediaType = CGI_MEDIA_TYPE_APPLICATION_ZIP;
	}
	else if(mediaType == CGI_MEDIA_TYPE_APPLICATION_OCTET_STREAM && prefix.find((::llc::u0_t)0) < 0)
		mediaType = CGI_MEDIA_TYPE_TEXT_PLAIN;
	rtrn mediaType;
}

bool llc::cgiMediaTypeIsText(CGI_MEDIA_TYPE mediaType) {
	switch(mediaType) {
	case CGI_MEDIA_TYPE_APPLICATION_JAVASCRIPT:
	case CGI_MEDIA_TYPE_APPLICATION_JSON:
	case CGI_MEDIA_TYPE_APPLICATION_X_WWW_FORM_URLENCODED:
	case CGI_MEDIA_TYPE_APPLICATION_XML:
	case CGI_MEDIA_TYPE_APPLICATION_SQL:
	case CGI_MEDIA_TYPE_APPLICATION_GRAPHQL:
	case CGI_MEDIA_TYPE_APPLICATION_LD_JSON:
	case CGI_MEDIA_TYPE_TEXT_CSS:
	case CGI_MEDIA_TYPE_TEXT_HTML:
	case CGI_MEDIA_TYPE_TEXT_XML:
	case CGI_MEDIA_TYPE_TEXT_CSV:
	case CGI_MEDIA_TYPE_TEXT_PLAIN: rtrn true;
	default: rtrn false;
	}
}

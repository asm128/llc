#include "llc_path.h"
#include "llc_file.h"
#include "llc_cgi_runtime.h"
#include "llc_string_compose.h"

#include "llc_test_core.h"

#include <filesystem>

GDEFINE_ENUM_TYPE(PATH_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, OK						, 0, "All path tests passed.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LAST_SLASH_NONE			, 1, "findLastSlash() did not report that the path contains no separator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LAST_SLASH_POSITION		, 2, "findLastSlash() did not return the last mixed-separator position.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LAST_SLASH_TRAILING		, 3, "findLastSlash() did not return a trailing separator position.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_TEXT				, 4, "pathNameCompose() produced unexpected path text.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_DUPLICATE_SEPARATOR, 5, "pathNameCompose() did not reject adjacent separators within an input component.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_APPEND			, 6, "pathNameCompose() did not append to the caller output.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_EMPTY				, 7, "pathNameCompose() changed an empty composition.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_RETURN			, 8, "pathNameCompose() did not return the resulting output size.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_TERMINATOR		, 9, "pathNameCompose() did not preserve the output terminator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_SEPARATOR			, 10, "pathNameCompose() did not normalize path separators.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_BOUNDARY			, 11, "pathNameCompose() did not collapse separators at the component boundary.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_PATH_ONLY			, 12, "pathNameCompose() changed a path composed without a filename.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_ROOT				, 13, "pathNameCompose() did not preserve the path root.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, COMPOSE_FAILURE_PRESERVE	, 14, "pathNameCompose() changed caller output after rejecting invalid input.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_EMPTY			, 15, "pathNormalize() did not normalize an empty path.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_SEPARATOR		, 16, "pathNormalize() did not normalize path separators.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_DOT				, 17, "pathNormalize() did not remove current-directory segments.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_PARENT			, 18, "pathNormalize() did not resolve parent-directory segments.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_ROOT				, 19, "pathNormalize() did not preserve an absolute root.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_UNC				, 20, "pathNormalize() did not preserve a UNC root.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_DRIVE			, 21, "pathNormalize() did not preserve drive-path semantics.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_TRAILING		, 22, "pathNormalize() did not remove a non-root trailing separator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_REPLACE			, 23, "pathNormalize() appended to output instead of replacing it.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_RETURN			, 24, "pathNormalize() did not return the normalized path size.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_TERMINATOR		, 25, "pathNormalize() did not preserve the output terminator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_INVALID			, 26, "pathNormalize() did not reject invalid input.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, NORMALIZE_FAILURE_PRESERVE, 27, "pathNormalize() changed caller output after rejecting invalid input.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_CURRENT			, 28, "pathAbsolute() did not resolve the current directory.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_RELATIVE			, 29, "pathAbsolute() did not resolve and normalize a relative path.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_NONEXISTENT		, 30, "pathAbsolute() required the target path to exist.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_IDEMPOTENT		, 31, "pathAbsolute() changed an already absolute normalized path.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_SEPARATOR		, 32, "pathAbsolute() did not honor the requested output separator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_RETURN			, 33, "pathAbsolute() did not return the resolved path size.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_TERMINATOR		, 34, "pathAbsolute() did not preserve the output terminator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_INVALID			, 35, "pathAbsolute() did not reject invalid input.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_FAILURE_PRESERVE	, 36, "pathAbsolute() changed caller output after rejecting invalid input.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_CALLBACK_RESULT		, 37, "Recursive pathList() with a callback failed.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_CALLBACK_RECURSIVE	, 38, "Recursive pathList() did not forward its callback to nested folders.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_CALLBACK_COUNTS		, 39, "Recursive pathList() callback reported unexpected file or folder counts.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_CALLBACK_TREE		, 40, "Recursive pathList() with a callback produced an unexpected tree.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_PLAIN_RESULT			, 41, "Non-callback pathList() traversal failed.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, BEGIN_TEXT					, 42, "pathBegin() produced an unexpected protected prefix.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, BEGIN_RETURN				, 43, "pathBegin() did not return the protected prefix size.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, DIRECTORY_TEXT				, 44, "pathDirectory() produced an unexpected directory slice.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, FILENAME_TEXT				, 45, "pathFilename() produced an unexpected filename slice.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, STEM_TEXT					, 46, "pathStem() produced an unexpected stem slice.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_EXTENSION_FILTER		, 47, "Recursive pathList() ignored its extension filter.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_CURRENT_PATH		, 48, "pathAbsolute() did not produce an absolute current-directory path.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_RELATIVE_RETURN	, 49, "pathAbsolute() returned the wrong relative-path result size.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_IDEMPOTENT_RETURN, 50, "pathAbsolute() returned the wrong absolute-path result size.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_RELATIVE_TERMINATOR, 51, "pathAbsolute() omitted the relative-path output terminator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, ABSOLUTE_IDEMPOTENT_TERMINATOR, 52, "pathAbsolute() omitted the absolute-path output terminator.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_CALLBACK_FOLDER_COUNT, 53, "Recursive pathList() callback reported the wrong folder count.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_CALLBACK_TREE_FOLDER_COUNT, 54, "Recursive callback pathList() tree contained the wrong folder count.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_TREE_FILE_EQUIVALENT, 55, "Callback and non-callback pathList() trees disagreed on file count.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_TREE_FOLDER_EQUIVALENT, 56, "Callback and non-callback pathList() trees disagreed on folder count.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, LIST_EXTENSION_FOLDER_COUNT, 57, "Extension-filtered pathList() tree contained the wrong folder count.");

tydf ::llc::err_t (*TFileToString)(::llc::vcst_c &, ::llc::asc_t &, ::llc::u2_t, uint64_t);
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_COUNTS, 58, "SPathTree arrays have inconsistent entry counts.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_STORAGE, 59, "SPathTree names are not consecutive views into Char.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_NODE, 60, "SPathTree node does not reference its own information/index.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_PARENT, 61, "SPathTree parent/child linkage does not match nesting.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_FILTER, 62, "SPathTree filter did not preserve folders or prune rejected branches.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_REUSE, 63, "SPathTree reuse retained old entries or lost reusable character storage.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_FAILURE, 64, "SPathTree failed scan did not retain a usable accepted prefix.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_RESET, 65, "SPathTree Reset did not retain reusable character/node storage.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, TREE_ROOT, 66, "SPathTree did not own the exact caller-provided scan root.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, MEDIA_TYPE_RESULT, 67, "Media type detection failed.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, MEDIA_TYPE_VALUE, 68, "Media type detection returned the wrong enum value.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, MEDIA_TYPE_NAME, 69, "Media type detection returned the wrong text representation.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, MEDIA_TYPE_TEXT, 70, "Media type text classification was incorrect.");
GDEFINE_ENUM_VALUED(PATH_TEST_RESULT, MEDIA_TYPE_PARSE, 71, "Media type text representation did not parse to its enum value.");
tydf ::llc::err_t (*TFileFromBytes)(::llc::vcst_c &, ::llc::vcu0_c &, bool);
tydf ::llc::err_t (*TFileFromString)(::llc::vcst_c &, ::llc::vcst_c &, bool);
tydf ::llc::err_t (*TPathCreate)(::llc::vcst_t, ::llc::sc_c);
tydf ::llc::err_t (*TPathListOwned)(cnst ::llc::SPathContents &, ::llc::aobj<::llc::string> &, ::llc::vcst_t);
tydf ::llc::err_t (*TPathListViews)(cnst ::llc::SPathContents &, ::llc::aobj<::llc::vcst_t> &, ::llc::vcst_t);
tydf ::llc::err_t (*TPathListTree)(::llc::vcst_t, ::llc::SPathContents &, ::llc::vcst_t);
tydf ::llc::err_t (*TPathListRecursive)(::llc::vcst_t, ::llc::aobj<::llc::string> &, ::llc::vcst_t);
tydf ::llc::err_t (*TPathCompose)(::llc::vcst_t, ::llc::vcst_t, ::llc::string &);
tydf ::llc::err_t (*TPathTransform)(::llc::vcst_t, ::llc::string &, ::llc::sc_c);
tydf ::llc::err_t (*TPathSlice)(::llc::vcst_t, ::llc::vcst_t &);
tydf ::llc::err_t (*TPathFindSlash)(::llc::vcst_t);

static_assert(::llc::is_cnst<::llc::vcst_t::T>::Value, "Path string views must expose const characters.");
static_assert(::llc::is_cnst<::llc::vcs0_t::T>::Value, "File byte views must expose const bytes.");
static_assert(requires {
	static_cast<TFileToString>(&::llc::fileToMemory);
	static_cast<TFileFromBytes>(&::llc::fileFromMemory);
	static_cast<TFileFromString>(&::llc::fileFromMemory);
	}, "File memory operations must preserve their string and const-view contracts.");
static_assert(requires {
	static_cast<TPathCreate>(&::llc::pathCreate);
	static_cast<TPathListOwned>(&::llc::pathList);
	static_cast<TPathListViews>(&::llc::pathList);
	static_cast<TPathListTree>(&::llc::pathList);
	static_cast<TPathListRecursive>(&::llc::pathList);
	}, "Path listing must preserve its owned and borrowed output contracts.");
static_assert(requires {
	static_cast<TPathCompose>(&::llc::pathNameCompose);
	static_cast<TPathTransform>(&::llc::pathNormalize);
	static_cast<TPathTransform>(&::llc::pathAbsolute);
	static_cast<TPathSlice>(&::llc::pathBegin);
	static_cast<TPathSlice>(&::llc::pathDirectory);
	static_cast<TPathSlice>(&::llc::pathFilename);
	static_cast<TPathSlice>(&::llc::pathStem);
	static_cast<TPathFindSlash>(&::llc::findLastSlash);
	}, "Path operations must preserve their string-view contracts.");

stct SPathSlashCase {
	::llc::vcst_t		Path;
	::llc::err_t		Expected;
	PATH_TEST_RESULT	Result;
};

stct SPathComposeCase {
	::llc::vcst_t		Prefix;
	::llc::vcst_t		Path;
	::llc::vcst_t		FileName;
	::llc::vcst_t		Expected;
	PATH_TEST_RESULT	Result;
};

stct SPathNormalizeCase {
	::llc::vcst_t		Path;
	::llc::vcst_t		Expected;
	::llc::sc_t		Separator;
	PATH_TEST_RESULT	Result;
};

stct SPathBeginCase {
	::llc::vcst_t		Path;
	::llc::vcst_t		Expected;
};

stct SPathPartsCase {
	::llc::vcst_t		Path		= {};
	::llc::vcst_t		Directory	= {};
	::llc::vcst_t		Filename	= {};
	::llc::vcst_t		Stem		= {};
};

sttc bool pathTextMismatch(::llc::vcst_t actual, ::llc::vcst_t expected) {
	rtrn actual != expected;
}

stct SPathListCounts {
	::llc::u2_t		Files		= 0;
	::llc::u2_t		Folders		= 0;
};

stct SPathListFixture {
	::llc::vcst_t			Root		= "./llc_test_path_list";
						~SPathListFixture	() { std::error_code error; std::filesystem::remove_all(Root.begin(), error); }
};

sttc SPathListCounts pathListCounts(const ::llc::SPathContents & pathContents) {
	SPathListCounts		counts		= {pathContents.Files.size(), pathContents.Folders.size()};
	for(cnst ::llc::SPathContents & child : pathContents.Folders) {
		cnst SPathListCounts	childCounts	= ::pathListCounts(child);
		counts.Files		+= childCounts.Files;
		counts.Folders		+= childCounts.Folders;
	}
	rtrn counts;
}

sttc ::llc::err_t testFindLastSlash(::llc::ATestError & errors) {
	cnst SPathSlashCase cases[] =
		{ {""						, -1, PATH_TEST_RESULT_LAST_SLASH_NONE}
		, {"file.txt"				, -1, PATH_TEST_RESULT_LAST_SLASH_NONE}
		, {"folder/file.txt"		,  6, PATH_TEST_RESULT_LAST_SLASH_POSITION}
		, {"folder\\file.txt"		,  6, PATH_TEST_RESULT_LAST_SLASH_POSITION}
		, {"root/child\\file.txt"	, 10, PATH_TEST_RESULT_LAST_SLASH_POSITION}
		, {"/file.txt"				,  0, PATH_TEST_RESULT_LAST_SLASH_POSITION}
		, {"folder/"				,  6, PATH_TEST_RESULT_LAST_SLASH_TRAILING}
		, {"folder\\"				,  6, PATH_TEST_RESULT_LAST_SLASH_TRAILING}
		};
	for(cnst SPathSlashCase & testCase : cases) {
		::llc::err_t actual;
		LLC_TEST_CHECKF(errors, testCase.Result, (actual = ::llc::findLastSlash(testCase.Path)) != testCase.Expected , "Path:'%.*s' returned:%" LLC_FMT_S2 ", expected:%" LLC_FMT_S2 "." , LLC_VIEW_ARGS(testCase.Path), actual, testCase.Expected );
	}
	cnst SPathPartsCase partCases[] =
		{ {"file.txt"					, ""			, "file.txt"			, "file"}
		, {"folder/archive.test.cpp"	, "folder/"	, "archive.test.cpp"	, "archive.test"}
		, {"C:\\folder\\archive.test.cpp", "C:\\folder\\", "archive.test.cpp"	, "archive.test"}
		, {"/file"						, "/"		, "file"				, "file"}
		, {"README"						, ""			, "README"			, "README"}
		, {".profile"					, ""			, ".profile"			, ".profile"}
		};
	for(cnst SPathPartsCase & testCase : partCases) {
		::llc::vcst_t directory = {};
		::llc::vcst_t filename  = {};
		::llc::vcst_t stem      = {};
		if_fail_fe(::llc::pathDirectory(testCase.Path, directory));
		if_fail_fe(::llc::pathFilename(testCase.Path, filename));
		if_fail_fe(::llc::pathStem(testCase.Path, stem));
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_DIRECTORY_TEXT, pathTextMismatch(directory, testCase.Directory), "Path:'%.*s'.", LLC_VIEW_ARGS(testCase.Path));
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_FILENAME_TEXT , pathTextMismatch(filename , testCase.Filename ), "Path:'%.*s'.", LLC_VIEW_ARGS(testCase.Path));
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_STEM_TEXT     , pathTextMismatch(stem     , testCase.Stem     ), "Path:'%.*s'.", LLC_VIEW_ARGS(testCase.Path));
	}
	rtrn 0;
}

sttc ::llc::err_t testPathBegin(::llc::ATestError & errors) {
	cnst SPathBeginCase cases[] =
		{ {""						, ""}
		, {"folder/file"			, ""}
		, {"/a/b"					, "/"}
		, {"/folder/file"			, "/"}
		, {"\\folder\\file"			, "\\"}
		, {"C:a"					, "C:"}
		, {"C:folder\\file"			, "C:"}
		, {"C:/a"					, "C:/"}
		, {"D:/folder/file"			, "D:/"}
		, {"z:\\folder\\file"			, "z:\\"}
		, {"C:"						, "C:"}
		, {"C:/"					, "C:/"}
		, {"//server/share/a"		, "//server/share/"}
		, {"//server/share/folder"	, "//server/share/"}
		, {"\\\\server\\share\\folder"	, "\\\\server\\share\\"}
		, {"1:/folder"					, ""}
		};
	for(cnst SPathBeginCase & testCase : cases) {
		::llc::vcst_t		actual;
		::llc::err_t result;
		if_fail_e(result = ::llc::pathBegin(testCase.Path, actual));
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_BEGIN_TEXT, pathTextMismatch(actual, testCase.Expected) , "Path:'%.*s' produced prefix:'%.*s'/%u, expected:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(actual), actual.size(), LLC_VIEW_ARGS(testCase.Expected), testCase.Expected.size() );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_BEGIN_RETURN, result != (::llc::err_t)actual.size() , "Path:'%.*s' returned:%" LLC_FMT_S2 ", prefix size:%u." , LLC_VIEW_ARGS(testCase.Path), result, actual.size() );
	}
	rtrn 0;
}

sttc ::llc::err_t testPathNameCompose(::llc::ATestError & errors) {
	cnst SPathComposeCase cases[] =
		{ {""		, ""				, ""			, ""					, PATH_TEST_RESULT_COMPOSE_EMPTY}
		, {""		, ""				, "file.txt"	, "file.txt"			, PATH_TEST_RESULT_COMPOSE_TEXT}
		, {""		, "folder"			, "file.txt"	, "folder/file.txt"		, PATH_TEST_RESULT_COMPOSE_TEXT}
		, {""		, "folder/"		, "file.txt"	, "folder/file.txt"		, PATH_TEST_RESULT_COMPOSE_TEXT}
		, {""		, "folder\\"		, "file.txt"	, "folder/file.txt"		, PATH_TEST_RESULT_COMPOSE_SEPARATOR}
		, {""		, "folder/"		, "/file.txt"	, "folder/file.txt"		, PATH_TEST_RESULT_COMPOSE_BOUNDARY}
		, {""		, "folder"			, "\\file.txt"	, "folder/file.txt"		, PATH_TEST_RESULT_COMPOSE_BOUNDARY}
		, {""		, "folder"			, ""			, "folder"				, PATH_TEST_RESULT_COMPOSE_PATH_ONLY}
		, {""		, "/"				, "/file.txt"	, "/file.txt"			, PATH_TEST_RESULT_COMPOSE_ROOT}
		, {""		, "C:\\root"			, "file.txt"	, "C:/root/file.txt"		, PATH_TEST_RESULT_COMPOSE_SEPARATOR}
		, {""		, "\\\\server\\share"	, "file.txt"	, "//server/share/file.txt"	, PATH_TEST_RESULT_COMPOSE_ROOT}
		, {"prefix:"	, "folder"			, "file.txt"	, "prefix:folder/file.txt", PATH_TEST_RESULT_COMPOSE_APPEND}
		};
	for(cnst SPathComposeCase & testCase : cases) {
		::llc::string		output		= testCase.Prefix;
		::llc::err_t result;
		if_fail_e(result = ::llc::pathNameCompose(testCase.Path, testCase.FileName, output));
		always_printf("PATH compose prefix:'%.*s', path:'%.*s', filename:'%.*s'\nExpected:'%.*s'\nActual:'%.*s'; return:%i; text:%s.", LLC_VIEW_ARGS(testCase.Prefix), LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.FileName), LLC_VIEW_ARGS(testCase.Expected), LLC_VIEW_ARGS(output), result, pathTextMismatch(output, testCase.Expected) ? "FAIL" : "PASS");
		LLC_TEST_CHECKF(errors, testCase.Result, pathTextMismatch(output, testCase.Expected) , "Prefix:'%.*s', path:'%.*s', file:'%.*s' produced:'%.*s'/%u, expected:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Prefix), LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.FileName) , LLC_VIEW_ARGS(output), output.size(), LLC_VIEW_ARGS(testCase.Expected), testCase.Expected.size() );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_COMPOSE_RETURN, result != (::llc::err_t)output.size() , "Prefix:'%.*s', path:'%.*s', file:'%.*s' returned:%" LLC_FMT_S2 ", output size:%u." , LLC_VIEW_ARGS(testCase.Prefix), LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.FileName), result, output.size() );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_COMPOSE_TERMINATOR, output.size() && output.begin()[output.size()] , "Prefix:'%.*s', path:'%.*s', file:'%.*s' output size:%u, terminator:%i." , LLC_VIEW_ARGS(testCase.Prefix), LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.FileName), output.size(), output.size() ? output.begin()[output.size()] : 0 );
	}
	rtrn 0;
}

sttc ::llc::err_t testPathNameComposeInvalid(::llc::ATestError & errors) {
	cnst SPathComposeCase cases[] =
		{ {"preserved:"	, "root//folder"	, "file.txt"		, "preserved:"	, PATH_TEST_RESULT_COMPOSE_DUPLICATE_SEPARATOR}
		, {"preserved:"	, "root\\\\folder"	, "file.txt"		, "preserved:"	, PATH_TEST_RESULT_COMPOSE_DUPLICATE_SEPARATOR}
		, {"preserved:"	, "root\\/folder"	, "file.txt"		, "preserved:"	, PATH_TEST_RESULT_COMPOSE_DUPLICATE_SEPARATOR}
		, {"preserved:"	, "root"			, "child//file"	, "preserved:"	, PATH_TEST_RESULT_COMPOSE_DUPLICATE_SEPARATOR}
		, {"preserved:"	, "///server/share"	, "file.txt"		, "preserved:"	, PATH_TEST_RESULT_COMPOSE_DUPLICATE_SEPARATOR}
		};
	for(cnst SPathComposeCase & testCase : cases) {
		::llc::string		output		= testCase.Prefix;
		::llc::err_t result;
		LLC_TEST_CHECKF(errors, testCase.Result, false == ::llc::failed((result = ::llc::pathNameCompose(testCase.Path, testCase.FileName, output))) , "Path:'%.*s', file:'%.*s' returned:%" LLC_FMT_S2 ", expected failure." , LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.FileName), result );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_COMPOSE_FAILURE_PRESERVE, pathTextMismatch(output, testCase.Expected) , "Path:'%.*s', file:'%.*s' changed output to:'%.*s'/%u, expected:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.FileName) , LLC_VIEW_ARGS(output), output.size(), LLC_VIEW_ARGS(testCase.Expected), testCase.Expected.size() );
	}
	rtrn 0;
}

sttc ::llc::err_t testPathNormalize(::llc::ATestError & errors) {
	cnst SPathNormalizeCase cases[] =
		{ {""							, ""						, '/', PATH_TEST_RESULT_NORMALIZE_EMPTY}
		, {"."							, "."						, '/', PATH_TEST_RESULT_NORMALIZE_DOT}
		, {"./folder/./file"			, "folder/file"			, '/', PATH_TEST_RESULT_NORMALIZE_DOT}
		, {"folder\\child/file"			, "folder/child/file"		, '/', PATH_TEST_RESULT_NORMALIZE_SEPARATOR}
		, {"folder/child/"				, "folder/child"			, '/', PATH_TEST_RESULT_NORMALIZE_TRAILING}
		, {"folder/child/../file"		, "folder/file"			, '/', PATH_TEST_RESULT_NORMALIZE_PARENT}
		, {"folder/../../file"			, "../file"				, '/', PATH_TEST_RESULT_NORMALIZE_PARENT}
		, {"folder/.."					, "."						, '/', PATH_TEST_RESULT_NORMALIZE_PARENT}
		, {"/a/b"						, "/a/b"					, '/', PATH_TEST_RESULT_NORMALIZE_ROOT}
		, {"/folder/../"				, "/"						, '/', PATH_TEST_RESULT_NORMALIZE_ROOT}
		, {"C:/a"						, "C:/a"					, '/', PATH_TEST_RESULT_NORMALIZE_DRIVE}
		, {"C:a"						, "C:a"					, '/', PATH_TEST_RESULT_NORMALIZE_DRIVE}
		, {"C:\\folder\\..\\file"		, "C:/file"				, '/', PATH_TEST_RESULT_NORMALIZE_DRIVE}
		, {"C:folder\\..\\file"			, "C:file"				, '/', PATH_TEST_RESULT_NORMALIZE_DRIVE}
		, {"C:\\"						, "C:/"					, '/', PATH_TEST_RESULT_NORMALIZE_ROOT}
		, {"//server/share/a"			, "//server/share/a"		, '/', PATH_TEST_RESULT_NORMALIZE_UNC}
		, {"\\\\server\\share\\folder\\..\\file", "//server/share/file"	, '/', PATH_TEST_RESULT_NORMALIZE_UNC}
		, {"\\\\server\\share\\"			, "//server/share/"		, '/', PATH_TEST_RESULT_NORMALIZE_UNC}
		, {"C:/folder/file"				, "C:\\folder\\file"		, '\\', PATH_TEST_RESULT_NORMALIZE_SEPARATOR}
		};
	for(cnst SPathNormalizeCase & testCase : cases) {
		::llc::string		output		= "stale";
		::llc::err_t result;
		if_fail_e(result = ::llc::pathNormalize(testCase.Path, output, testCase.Separator));
		always_printf("PATH normalize input:'%.*s', separator:'%c'\nExpected:'%.*s'\nActual:'%.*s'; return:%i; text:%s.", LLC_VIEW_ARGS(testCase.Path), testCase.Separator, LLC_VIEW_ARGS(testCase.Expected), LLC_VIEW_ARGS(output), result, pathTextMismatch(output, testCase.Expected) ? "FAIL" : "PASS");
		LLC_TEST_CHECKF(errors, testCase.Result, pathTextMismatch(output, testCase.Expected) , "Path:'%.*s', separator:'%c' produced:'%.*s'/%u, expected:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Path), testCase.Separator, LLC_VIEW_ARGS(output), output.size(), LLC_VIEW_ARGS(testCase.Expected), testCase.Expected.size() );
		cnst ::llc::vcst_t stale = "stale";
		cnst ::llc::vcst_t outputPrefix = {output.begin(), ::llc::min(output.size(), stale.size())};
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_NORMALIZE_REPLACE, output.size() >= stale.size() && outputPrefix == stale , "Path:'%.*s' retained stale output:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(output), output.size() );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_NORMALIZE_RETURN, result != (::llc::err_t)output.size() , "Path:'%.*s' returned:%" LLC_FMT_S2 ", output size:%u." , LLC_VIEW_ARGS(testCase.Path), result, output.size() );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_NORMALIZE_TERMINATOR, output.size() && output.begin()[output.size()] , "Path:'%.*s' output size:%u, terminator:%i." , LLC_VIEW_ARGS(testCase.Path), output.size(), output.size() ? output.begin()[output.size()] : 0 );
	}
	rtrn 0;
}

sttc ::llc::err_t testPathNormalizeInvalid(::llc::ATestError & errors) {
	cnst SPathNormalizeCase cases[] =
		{ {"a//b"			, "preserved"	, '/', PATH_TEST_RESULT_NORMALIZE_INVALID}
		, {"root//folder"	, "preserved"	, '/', PATH_TEST_RESULT_NORMALIZE_INVALID}
		, {"C://a"			, "preserved"	, '/', PATH_TEST_RESULT_NORMALIZE_INVALID}
		, {"//server/share//a", "preserved"	, '/', PATH_TEST_RESULT_NORMALIZE_INVALID}
		, {"///server/share"	, "preserved"	, '/', PATH_TEST_RESULT_NORMALIZE_INVALID}
		, {"//server"		, "preserved"	, '/', PATH_TEST_RESULT_NORMALIZE_INVALID}
		, {"folder/file"		, "preserved"	, ':', PATH_TEST_RESULT_NORMALIZE_INVALID}
		};
	for(cnst SPathNormalizeCase & testCase : cases) {
		::llc::string		output		= testCase.Expected;
		::llc::err_t result;
		LLC_TEST_CHECKF(errors, testCase.Result, false == ::llc::failed((result = ::llc::pathNormalize(testCase.Path, output, testCase.Separator))) , "Path:'%.*s', separator:'%c' returned:%" LLC_FMT_S2 ", expected failure." , LLC_VIEW_ARGS(testCase.Path), testCase.Separator, result );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_NORMALIZE_FAILURE_PRESERVE, pathTextMismatch(output, testCase.Expected) , "Path:'%.*s', separator:'%c' changed output to:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Path), testCase.Separator, LLC_VIEW_ARGS(output), output.size() );
	}
	rtrn 0;
}

sttc bool pathIsAbsolute(::llc::vcst_t path) {
	rtrn path.size() && ('/' == path[0] || '\\' == path[0] || (path.size() > 2 && ':' == path[1] && ('/' == path[2] || '\\' == path[2])));
}

sttc ::llc::err_t testPathAbsolute(::llc::ATestError & errors) {
	::llc::string		current;
	::llc::err_t currentResult;
	LLC_TEST_REQUIREF(errors, PATH_TEST_RESULT_ABSOLUTE_CURRENT, ::llc::failed((currentResult = ::llc::pathAbsolute(".", current))) , "Current directory resolution returned:%" LLC_FMT_S2 ", path:'%.*s'/%u." , currentResult, LLC_VIEW_ARGS(current), current.size() );
	LLC_TEST_REQUIREF(errors, PATH_TEST_RESULT_ABSOLUTE_CURRENT_PATH, false == ::pathIsAbsolute(current) , "Current directory resolution produced:'%.*s'/%u, expected an absolute path." , LLC_VIEW_ARGS(current), current.size() );

	::llc::string		expected;
	if_fail_fe(::llc::pathNameCompose(current, "llc_test_path_nonexistent", expected));
	::llc::string		resolved;
	::llc::err_t resolvedResult;
	if_fail_e(resolvedResult = ::llc::pathAbsolute("./llc/../llc_test_path_nonexistent", resolved));
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_RELATIVE, pathTextMismatch(resolved, expected) , "Relative resolution produced:'%.*s'/%u, expected:'%.*s'/%u." , LLC_VIEW_ARGS(resolved), resolved.size(), LLC_VIEW_ARGS(expected), expected.size() );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_NONEXISTENT, ::llc::failed(resolvedResult) , "Nonexistent target resolution returned:%" LLC_FMT_S2 ", path:'%.*s'/%u." , resolvedResult, LLC_VIEW_ARGS(resolved), resolved.size() );

	::llc::string		idempotent;
	::llc::err_t idempotentResult;
	if_fail_e(idempotentResult = ::llc::pathAbsolute(current, idempotent));
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_IDEMPOTENT, pathTextMismatch(idempotent, current) , "Absolute input:'%.*s'/%u produced:'%.*s'/%u." , LLC_VIEW_ARGS(current), current.size(), LLC_VIEW_ARGS(idempotent), idempotent.size() );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_RETURN, currentResult != (::llc::err_t)current.size() , "Current path returned:%" LLC_FMT_S2 ", output size:%u." , currentResult, current.size() );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_RELATIVE_RETURN, resolvedResult != (::llc::err_t)resolved.size() , "Resolved path returned:%" LLC_FMT_S2 ", output size:%u." , resolvedResult, resolved.size() );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_IDEMPOTENT_RETURN, idempotentResult != (::llc::err_t)idempotent.size() , "Idempotent path returned:%" LLC_FMT_S2 ", output size:%u." , idempotentResult, idempotent.size() );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_TERMINATOR, current.size() && current.begin()[current.size()] , "Current path terminator:%i, expected:0." , current.size() ? current.begin()[current.size()] : 0 );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_RELATIVE_TERMINATOR, resolved.size() && resolved.begin()[resolved.size()] , "Resolved path terminator:%i, expected:0." , resolved.size() ? resolved.begin()[resolved.size()] : 0 );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_IDEMPOTENT_TERMINATOR, idempotent.size() && idempotent.begin()[idempotent.size()] , "Idempotent path terminator:%i, expected:0." , idempotent.size() ? idempotent.begin()[idempotent.size()] : 0 );

	::llc::string		backslash;
	if_fail_fe(::llc::pathAbsolute(".", backslash, '\\'));
	::llc::string		backslashAsSlash;
	if_fail_fe(::llc::pathNormalize(backslash, backslashAsSlash));
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_SEPARATOR, pathTextMismatch(backslashAsSlash, current) , "Backslash path:'%.*s' normalized to:'%.*s', expected:'%.*s'." , LLC_VIEW_ARGS(backslash), LLC_VIEW_ARGS(backslashAsSlash), LLC_VIEW_ARGS(current) );
	rtrn 0;
}

sttc ::llc::err_t testPathAbsoluteInvalid(::llc::ATestError & errors) {
	cnst SPathNormalizeCase cases[] =
		{ {""				, "preserved"	, '/', PATH_TEST_RESULT_ABSOLUTE_INVALID}
		, {"root//folder"	, "preserved"	, '/', PATH_TEST_RESULT_ABSOLUTE_INVALID}
		, {"folder/file"		, "preserved"	, ':', PATH_TEST_RESULT_ABSOLUTE_INVALID}
		};
	for(cnst SPathNormalizeCase & testCase : cases) {
		::llc::string		output		= testCase.Expected;
		::llc::err_t result;
		LLC_TEST_CHECKF(errors, testCase.Result, false == ::llc::failed((result = ::llc::pathAbsolute(testCase.Path, output, testCase.Separator))) , "Path:'%.*s', separator:'%c' returned:%" LLC_FMT_S2 ", expected failure." , LLC_VIEW_ARGS(testCase.Path), testCase.Separator, result );
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_ABSOLUTE_FAILURE_PRESERVE, pathTextMismatch(output, testCase.Expected) , "Path:'%.*s', separator:'%c' changed output to:'%.*s'/%u." , LLC_VIEW_ARGS(testCase.Path), testCase.Separator, LLC_VIEW_ARGS(output), output.size() );
	}
	rtrn 0;
}

sttc ::llc::err_t testPathTreeLayout(::llc::ATestError & errors, cnst ::llc::SPathTree & tree) {
	LLC_TEST_REQUIRE(errors, PATH_TEST_RESULT_TREE_COUNTS, tree.Name.size() != tree.Info.size() || tree.Tree.size() != tree.Info.size());
	::llc::u2_t offset = 0;
	cnst ::llc::SPathNode * parents[128] = {};
	for(::llc::u2_t i = 0; i < tree.Info.size(); ++i) {
		LLC_TEST_REQUIRE(errors, PATH_TEST_RESULT_TREE_NODE, !tree[i]);
		cnst ::llc::SPathNode & node = *tree[i];
		LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_NODE, node.Info != &tree.Info[i] || node.ObjectIndex != i);
		LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_STORAGE, tree.Name[i].begin() != tree.Char.begin() + offset || !tree.Name[i].size());
		for(cnst char character : tree.Name[i])
			LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_STORAGE, !character || '/' == character || '\\' == character);
		offset += tree.Name[i].size();
		cnst ::llc::u2_t level = tree.Info[i].NestLevel;
		cnst ::llc::SPathNode * expectedParent = level ? parents[level - 1] : nullptr;
		LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_PARENT, node.Parent != expectedParent || (level && !expectedParent));
		parents[level] = tree.Info[i].Folder ? &node : nullptr;
		::llc::u2_t children = 0;
		for(::llc::u2_t j = i + 1; j < tree.Info.size() && tree.Info[j].NestLevel > level; ++j) {
			if(tree.Info[j].NestLevel == level + 1) {
				LLC_TEST_REQUIRE(errors, PATH_TEST_RESULT_TREE_PARENT, children >= node.Children.size());
				LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_PARENT, (cnst ::llc::SPathNode*)node.Children[children] != (cnst ::llc::SPathNode*)tree[j]);
				++children;
			}
		}
		LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_PARENT, children != node.Children.size() || (!tree.Info[i].Folder && children));
	}
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_STORAGE, offset != tree.Char.size());
	rtrn 0;
}

sttc ::llc::err_t testPathTree(::llc::ATestError & errors, ::llc::vcst_t root) {
	::llc::string emptyPath;
	if_fail_fe(::llc::pathNameCompose(root, "empty", emptyPath));
	if_fail_fe(::llc::pathCreate(emptyPath));
	::llc::SPathTree tree;
	if_fail_fe(::llc::pathList(tree, root));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != root);
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_COUNTS, tree.Info.size() != 6);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	cnst char * storage = tree.Char.begin();
	cnst ::llc::SPathNode * firstNode = tree[0];
	cnst ::llc::u2_t characters = tree.Char.size();
	if_fail_fe(::llc::pathList(tree, tree.Root));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != root);
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_REUSE, tree.Info.size() != 6 || characters != tree.Char.size() || storage != tree.Char.begin() || firstNode != (cnst ::llc::SPathNode*)tree[0]);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	::llc::string callerRoot;
	if_fail_fe(::llc::append_strings(callerRoot, root, '/'));
	cnst ::llc::string suppliedRoot = callerRoot;
	if_fail_fe(::llc::pathList(tree, callerRoot, ".bin"));
	if_fail_fe(callerRoot.clear());
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != suppliedRoot);
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FILTER, tree.Info.size() != 6);
	if_fail_fe(::llc::pathList(tree, root, ".txt"));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FILTER, tree.Info.size() != 3);
	for(cnst ::llc::SPathInfo & info : tree.Info)
		LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FILTER, !info.Folder);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	if_fail_fe(::llc::pathList(tree, root, [] (bool folder, ::llc::vcst_c & path) -> ::llc::err_t {
		::llc::vcst_t name;
		if_fail_fe(::llc::pathFilename(path, name));
		rtrn folder && name == "child" ? 1 : 0;
	}));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FILTER, tree.Info.size() != 2);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	::llc::u2_t visited = 0;
	if_fail_fe(::llc::pathList(tree, root, [&](bool folder, ::llc::vcst_c &) -> ::llc::err_t {
		++visited;
		rtrn folder ? 2 : 0;
	}));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FILTER, visited != 3 || tree.Info.size() != 3);
	for(cnst ::llc::SPathInfo & info : tree.Info)
		LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FILTER, info.NestLevel != 0);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	::llc::err_t failedScan;
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FAILURE, !::llc::failed((failedScan = ::llc::pathList(tree, root, [&](bool, ::llc::vcst_c &) -> ::llc::err_t {
		rtrn tree.Info.size() == 2 ? -1 : 0;
	}))) || tree.Info.size() != 2);
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != root);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	if_fail_fe(::llc::pathList(tree, emptyPath));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != emptyPath);
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_REUSE, tree.Char.size() || tree.Info.size() || tree.Name.size() || tree.Tree.size());
	::llc::string missingPath;
	if_fail_fe(::llc::pathNameCompose(root, "not-present", missingPath));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_FAILURE, !::llc::failed(::llc::pathList(tree, missingPath)));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != missingPath);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	// Force growth of both backing arrays before verifying every borrowed address.
	for(::llc::u2_t i = 0; i < 80; ++i) {
		::llc::string filename;
		if_fail_fe(::llc::append_strings(filename, emptyPath, "/file-", ::llc::str(i), ".bin"));
		if_fail_fe(::llc::fileFromMemory(filename, ::llc::vcu0_c{}));
	}
	if_fail_fe(::llc::pathList(tree, root));
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_COUNTS, tree.Info.size() != 86);
	if_fail_fe(::testPathTreeLayout(errors, tree));
	cnst ::llc::u2_t retainedCharacters = tree.Char.size(), retainedNodes = tree.Tree.size();
	if_fail_fe(tree.Reset());
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_ROOT, tree.Root != root);
	LLC_TEST_CHECK(errors, PATH_TEST_RESULT_TREE_RESET, tree.Char.size() != retainedCharacters || tree.Info.size() || tree.Name.size() || tree.Tree.size() != retainedNodes);
	rtrn 0;
}

sttc ::llc::err_t testPathListRecursive(::llc::ATestError & errors) {
	SPathListFixture		fixture;
	std::error_code		filesystemError;
	std::filesystem::remove_all(fixture.Root.begin(), filesystemError);
	if_true_fef(filesystemError.value(), "Failed to clear pathList() test fixture:'%s'. Error:%i.", fixture.Root.begin(), filesystemError.value());
	std::filesystem::create_directories("./llc_test_path_list/child/grandchild", filesystemError);
	if_true_fef(filesystemError.value(), "Failed to create pathList() test fixture:'%s'. Error:%i.", fixture.Root.begin(), filesystemError.value());
	if_fail_fe(::llc::fileFromMemory("./llc_test_path_list/root.bin", ::llc::vcu0_c{}));
	if_fail_fe(::llc::fileFromMemory("./llc_test_path_list/child/child.bin", ::llc::vcu0_c{}));
	if_fail_fe(::llc::fileFromMemory("./llc_test_path_list/child/grandchild/deep.bin", ::llc::vcu0_c{}));

	cnst ::llc::vcst_t	rootPath		= fixture.Root;
	::llc::u2_t			callbackFiles	= 0;
	::llc::u2_t			callbackFolders	= 0;
	bool					deepFileSeen	= false;
	stxp ::llc::vcst_t	deepFileName	= "deep.bin";
	::llc::SPathContents	callbackTree;
	::llc::err_t callbackResult;
	if_fail_e(callbackResult = ::llc::pathList(rootPath, callbackTree
		, [&](::llc::b8_t isFolder, ::llc::vcst_c & path) -> ::llc::err_t {
			isFolder ? ++callbackFolders : ++callbackFiles;
			if(false == isFolder && deepFileName.size() <= path.size()) {
				::llc::vcst_t filename;
				if_fail_e(path.slice(filename, path.size() - deepFileName.size()));
				deepFileSeen |= filename == deepFileName;
			}
			rtrn 0;
		}
		, {}
		));
	LLC_TEST_REQUIREF(errors, PATH_TEST_RESULT_LIST_CALLBACK_RESULT, ::llc::failed(callbackResult) , "Root:'%.*s' returned:%" LLC_FMT_S2 "." , LLC_VIEW_ARGS(rootPath), callbackResult );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_CALLBACK_RECURSIVE, false == deepFileSeen , "Root:'%.*s' did not report the grandchild file. Callback files:%u, folders:%u." , LLC_VIEW_ARGS(rootPath), callbackFiles, callbackFolders );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_CALLBACK_COUNTS, 3 != callbackFiles , "Root:'%.*s' callback files:%u, expected:3." , LLC_VIEW_ARGS(rootPath), callbackFiles );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_CALLBACK_FOLDER_COUNT, 2 != callbackFolders , "Root:'%.*s' callback folders:%u, expected:2." , LLC_VIEW_ARGS(rootPath), callbackFolders );

	cnst SPathListCounts	callbackCounts	= ::pathListCounts(callbackTree);
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_CALLBACK_TREE, 3 != callbackCounts.Files , "Root:'%.*s' callback tree files:%u, expected:3." , LLC_VIEW_ARGS(rootPath), callbackCounts.Files );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_CALLBACK_TREE_FOLDER_COUNT, 2 != callbackCounts.Folders , "Root:'%.*s' callback tree folders:%u, expected:2." , LLC_VIEW_ARGS(rootPath), callbackCounts.Folders );

	::llc::SPathContents	plainTree;
	::llc::err_t plainResult;
	LLC_TEST_REQUIREF(errors, PATH_TEST_RESULT_LIST_PLAIN_RESULT, ::llc::failed((plainResult = ::llc::pathList(rootPath, plainTree, {}))) , "Root:'%.*s' non-callback traversal returned:%" LLC_FMT_S2 "." , LLC_VIEW_ARGS(rootPath), plainResult );
	cnst SPathListCounts	plainCounts		= ::pathListCounts(plainTree);
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_TREE_FILE_EQUIVALENT, callbackCounts.Files != plainCounts.Files , "Root:'%.*s' callback files:%u, plain files:%u." , LLC_VIEW_ARGS(rootPath), callbackCounts.Files, plainCounts.Files );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_TREE_FOLDER_EQUIVALENT, callbackCounts.Folders != plainCounts.Folders , "Root:'%.*s' callback folders:%u, plain folders:%u." , LLC_VIEW_ARGS(rootPath), callbackCounts.Folders, plainCounts.Folders );

	::llc::SPathContents	filteredTree;
	if_fail_fe(::llc::pathList(rootPath, filteredTree, ".txt"));
	cnst SPathListCounts	filteredCounts	= ::pathListCounts(filteredTree);
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_EXTENSION_FILTER, filteredCounts.Files , "Root:'%.*s' filtered files:%u, expected:0." , LLC_VIEW_ARGS(rootPath), filteredCounts.Files );
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_LIST_EXTENSION_FOLDER_COUNT, 2 != filteredCounts.Folders , "Root:'%.*s' filtered folders:%u, expected:2." , LLC_VIEW_ARGS(rootPath), filteredCounts.Folders );
	if_fail_fe(::testPathTree(errors, rootPath));
	rtrn 0;
}

sttc ::llc::err_t testMediaType(::llc::ATestError & errors) {
	::llc::CGI_MEDIA_TYPE parsed = ::llc::CGI_MEDIA_TYPE_INVALID;
	cnst ::llc::err_t parsedResult = ::llc::cgiMediaTypeFromText(parsed, "application/json; charset=utf-8");
	LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_MEDIA_TYPE_PARSE, ::llc::failed(parsedResult) || parsed != ::llc::CGI_MEDIA_TYPE_APPLICATION_JSON, "Result:%i. Type:%i.", parsedResult, parsed);
	stxp ::llc::u0_t png[] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n', 0};
	stxp ::llc::u0_t jpeg[] = {0xFF, 0xD8, 0xFF, 0};
	stxp ::llc::u0_t archive[] = {'!', '<', 'a', 'r', 'c', 'h', '>', '\n', 0};
	stxp ::llc::u0_t pe[] = {'M', 'Z', 0, 0};
	stxp ::llc::u0_t elf[] = {0x7F, 'E', 'L', 'F', 0};
	stxp ::llc::u0_t rar[] = {'R', 'a', 'r', '!', 0x1A, 7, 1, 0, 0x7F};
	stxp ::llc::u0_t tiff[] = {'I', 'I', 0x2A, 0, 0x7F};
	stxp ::llc::u0_t zip[] = {'P', 'K', 3, 4, 0};
	stxp ::llc::u0_t wave[] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E'};
	stxp ::llc::u0_t text[] = {'p', 'l', 'a', 'i', 'n', ' ', 'w', 'o', 'r', 'd', 's'};
	stxp ::llc::u0_t binary[] = {0, 1, 2, 3};
	stct SMediaTypeCase { ::llc::vcst_t Path; ::llc::vcu0_t Prefix; ::llc::CGI_MEDIA_TYPE Expected; ::llc::vcst_t Name; bool Text; };
	cnst SMediaTypeCase cases[] =
		{ {"picture.txt", png, ::llc::CGI_MEDIA_TYPE_IMAGE_PNG, "image/png", false}
		, {"photo.bin", jpeg, ::llc::CGI_MEDIA_TYPE_IMAGE_JPEG, "image/jpeg", false}
		, {"library.LIB", archive, ::llc::CGI_MEDIA_TYPE_APPLICATION_X_ARCHIVE, "application/x-archive", false}
		, {"renamed.bin", pe, ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_MICROSOFT_PORTABLE_EXECUTABLE, "application/vnd.microsoft.portable-executable", false}
		, {"program.bin", elf, ::llc::CGI_MEDIA_TYPE_APPLICATION_X_EXECUTABLE, "application/x-executable", false}
		, {"compressed.bin", rar, ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_RAR, "application/vnd.rar", false}
		, {"scan.bin", tiff, ::llc::CGI_MEDIA_TYPE_IMAGE_TIFF, "image/tiff", false}
		, {"document.docx", zip, ::llc::CGI_MEDIA_TYPE_APPLICATION_VND_OPENXMLFORMATS_OFFICEDOCUMENT_WORDPROCESSINGML_DOCUMENT_DOCX, "application/vnd.openxmlformats-officedocument.wordprocessingml.document", false}
		, {"sound.dat", wave, ::llc::CGI_MEDIA_TYPE_AUDIO_WAV, "audio/wav", false}
		, {"notes.unknown", text, ::llc::CGI_MEDIA_TYPE_TEXT_PLAIN, "text/plain", true}
		, {"blob.unknown", binary, ::llc::CGI_MEDIA_TYPE_APPLICATION_OCTET_STREAM, "application/octet-stream", false}
		};
	cnst ::llc::err_t tested = ::llc::view<cnst SMediaTypeCase>{cases}.for_each([&](cnst SMediaTypeCase & testCase) -> ::llc::err_t {
		::llc::CGI_MEDIA_TYPE actual = ::llc::CGI_MEDIA_TYPE_INVALID;
		cnst ::llc::err_t result = ::llc::cgiMediaTypeDetect(actual, testCase.Path, testCase.Prefix);
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_MEDIA_TYPE_RESULT, ::llc::failed(result), "Path:'%.*s'. Result:%i.", LLC_VIEW_ARGS(testCase.Path), result);
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_MEDIA_TYPE_VALUE, actual != testCase.Expected, "Path:'%.*s'. Actual:%i, expected:%i.", LLC_VIEW_ARGS(testCase.Path), actual, testCase.Expected);
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_MEDIA_TYPE_NAME, ::llc::cgiMediaTypeName(actual) != testCase.Name, "Path:'%.*s'. Actual:'%.*s', expected:'%.*s'.", LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(::llc::cgiMediaTypeName(actual)), LLC_VIEW_ARGS(testCase.Name));
		LLC_TEST_CHECKF(errors, PATH_TEST_RESULT_MEDIA_TYPE_TEXT, ::llc::cgiMediaTypeIsText(actual) != testCase.Text, "Path:'%.*s'. Type:%.*s.", LLC_VIEW_ARGS(testCase.Path), LLC_VIEW_ARGS(testCase.Name));
		rtrn 0;
	});
	if_fail_fe(tested);
	rtrn 0;
}

::llc::err_t test_path(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(testFindLastSlash(errors));
	if_fail_fe(testPathBegin(errors));
	if_fail_fe(testPathNameCompose(errors));
	if_fail_fe(testPathNameComposeInvalid(errors));
	if_fail_fe(testPathNormalize(errors));
	if_fail_fe(testPathNormalizeInvalid(errors));
	if_fail_fe(testPathAbsolute(errors));
	if_fail_fe(testPathAbsoluteInvalid(errors));
	if_fail_fe(testPathListRecursive(errors));
	if_fail_fe(testMediaType(errors));
	rtrn 0;
}

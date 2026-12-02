#include "llc_index.h"
#include "llc_path.h"

#ifndef LLC_INDEX_PATH_H_261109
#define LLC_INDEX_PATH_H_261109

namespace llc
{
	stxp vcst_c	INDEX_PATH_INCLUSIONS_DEFAULT[]	= {".cpp", ".h", ".txt", ".log"};

	// Source views alias caller-owned storage that must outlive indexing.
	struct SPathIndexData {
		vcst_t			RelativePath		= {};
		vcst_t			FilePath			= {};
		vcst_t			FileContents		= {};
		b8_t			Folder				= false;
		b8_t			IndexPath			= true;
	};

	err_t	pathNodePath		(string & relativePath, string & output, cnst SPathTree & tree, cnst SPathNode & node);
	err_t	pathNodePath		(string & output, cnst SPathTree & tree, cnst SPathNode & node);
	err_t	getWordDict			(SWordDictData & wordData, aobj<SWordIndices> & wordSet, cnst SPathIndexData & item, u2_t iItem, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);
	stin err_t	getWordDict		(aobj<SWordIndices> & wordSet, cnst SPathIndexData & item, u2_t iItem, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS) { SWordDictData tempCache; rtrn getWordDict(tempCache, wordSet, item, iItem, exceptions); }
	err_t	getWordDict			(SWordDictData & wordData, aobj<SWordIndices> & wordSet, view<cnst SPathIndexData> items, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);
	stin err_t	getWordDict		(aobj<SWordIndices> & wordSet, view<cnst SPathIndexData> items, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS) { SWordDictData tempCache; rtrn getWordDict(tempCache, wordSet, items, exceptions); }
	err_t	getWordList			(aobj<string> & itemWords, cnst SPathIndexData & item, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);
}


#endif // LLC_INDEX_PATH_H_261109



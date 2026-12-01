#include "llc_index.h"
#include "llc_path.h"

#ifndef LLC_INDEX_PATH_H_261109
#define LLC_INDEX_PATH_H_261109

namespace llc
{
	stxp vcst_c	INDEX_PATH_INCLUSIONS_DEFAULT[]	= {".cpp", ".h", ".txt", ".log"};

	// Source views alias the caller-owned strings supplied to getWordDict().
	struct SPathIndexData {
		vcst_t			RelativePath		= {};
		vcst_t			FilePath			= {};
		vcst_t			FileContents		= {};
		b8_t			IndexPath			= true;
	};

	// reverseMap copies tree.Name views; tree.Char owns their storage and must outlive the map.
	err_t	pathNodePath		(string & output, cnst SPathTree & tree, cnst SPathNode & node);
	err_t	pathWordList		(aobj<string> & itemWords, aobj<vcst_t> & upper, cnst SPathTree & tree, cnst SPathNode & node, view<vcst_c> exceptions);
	err_t	getWordDict			(SWordDictData & wordData, SPathIndexData & indexData, string & relativePath, string & filePath, string & fileContents, aobj<SWordIndices> & wordSet, aobj<vcst_t> & reverseMap, cnst SPathTree & tree, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);
}


#endif // LLC_INDEX_PATH_H_261109



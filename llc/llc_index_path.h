#include "llc_index.h"
#include "llc_path.h"

#ifndef LLC_INDEX_PATH_H_261109
#define LLC_INDEX_PATH_H_261109

namespace llc
{
	stxp vcst_c	INDEX_PATH_INCLUSIONS_DEFAULT[]	= {".cpp", ".h", ".txt", ".log"};

	struct SPathIndexData {
		SWordDictData	WordData			= {};
		string			RelativePath		= {};
		string			FilePath			= {};
		string			FileContents		= {};
		b8_t			IndexPath			= true;
	};

	// reverseMap copies tree.Name views; tree.Char owns their storage and must outlive the map.
	err_t	pathNodePath		(string & output, cnst SPathTree & tree, cnst SPathNode & node);
	err_t	pathWordList		(aobj<string> & itemWords, aobj<vcst_t> & upper, cnst SPathTree & tree, cnst SPathNode & node, view<vcst_c> exceptions);
	err_t	getWordDict			(SPathIndexData & indexData, aobj<SWordIndices> & wordSet, aobj<vcst_t> & reverseMap, cnst SPathTree & tree, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);
	stin err_t	getWordDict		(aobj<SWordIndices> & wordSet, aobj<vcst_t> & reverseMap, cnst SPathTree & tree, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS) { SPathIndexData tempCache; rtrn getWordDict(tempCache, wordSet, reverseMap, tree, exceptions); }
}


#endif // LLC_INDEX_PATH_H_261109



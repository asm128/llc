#include "llc_array.h"
#include "llc_enum.h"
#include "llc_functional.h"
#include "llc_json.h"
#include "llc_string.h"

#ifndef LLC_INDEX_H_261109
#define LLC_INDEX_H_261109

nmsp llc
{
	stxp vcst_c		INDEX_EXCLUSION_DEFAULTS[]	=
		{ "the", "and", "it", "to", "an", "by", "was", "is", "in", "as", "for", "of", "up", "a"
		, "un", "con", "del", "por", "que", "es", "en", "de", "la", "el", "para", "los", "las"
		};

	struct SWordIndices {
		string	Text				= {};
		au2_t	Indices				= {};
	};
	struct SWordIndex {
		u0_t			Level				= 0;
		aobj<vcst_t>	Items				= {};
		aobj<SWordIndices> Words				= {};
	};
	struct SWordDictData {
		aobj<vcst_t>	ItemViews			= {};
		aobj<string>	ItemWords			= {};
	};
	using FWordDictProject = function<err_t(u2_t, u2_t &, aobj<vcst_t> &)>;
	err_t	wordIndexSave		(au0_t & output, cnst SWordIndex & index);
	err_t	wordIndexLoad		(vcu0_t & input, SWordIndex & index);
	err_t	wordIndexFileSave	(vcst_t path, cnst SWordIndex & index);
	err_t	wordIndexFileLoad	(vcst_t path, au0_t & inputStorage, SWordIndex & index);
	err_t	wordListNormalize	(aobj<string> & itemWords, view<vcst_c> upper, view<vcst_c> indexExceptions = INDEX_EXCLUSION_DEFAULTS);
	err_t	getWordList			(aobj<string> & itemWords, view<vcst_c> upper, view<vcst_c> indexExceptions = INDEX_EXCLUSION_DEFAULTS);
	err_t	wordDictAppend		(aobj<SWordIndices> & wordSet, u2_t iItem, view<cnst string> itemWords);
	err_t	wordDictBuild		(SWordDictData & wordData, aobj<SWordIndices> & wordSet, u2_t sourceCount, cnst FWordDictProject & funcGetItemViews, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);
	err_t	wordDictResolve		(view<cnst SWordIndices> wordSet, vcst_t input, u2_t itemCount, au2_t & itemIndices, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS);

	tplt<tpnm _tProject>
	err_t	getWordDict
		(SWordDictData			& wordData
		, aobj<SWordIndices>	& wordSet
		, u2_t					sourceCount
		, _tProject				&& funcGetItemViews
		, view<vcst_c>			exceptions = INDEX_EXCLUSION_DEFAULTS
		) {
		rtrn wordDictBuild(wordData, wordSet, sourceCount, FWordDictProject{funcGetItemViews}, exceptions);
	}

	tplt<tpnm _tProject>
	stin err_t	getWordDict
		(aobj<SWordIndices> & wordSet
		, u2_t sourceCount
		, _tProject && project
		, view<vcst_c> exceptions = INDEX_EXCLUSION_DEFAULTS
		) {
		SWordDictData		tempCache			= {};
		rtrn getWordDict(tempCache, wordSet, sourceCount, project, exceptions);
	}

} // nmsp

#endif // LLC_INDEX_H_261109

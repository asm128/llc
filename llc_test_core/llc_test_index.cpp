#include "llc_index.h"

#include "llc_test_core_suites.h"
LLC_USING_TYPEINT();

GDEFINE_ENUM_TYPE(INDEX_CORE_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, NORMALIZE_RESULT	, 0, "wordListNormalize() rejected valid input.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, NORMALIZE_COUNT	, 1, "wordListNormalize() returned an unexpected word count.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, NORMALIZE_VALUE	, 2, "wordListNormalize() returned an unexpected normalized word.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, APPEND_RESULT		, 3, "wordDictAppend() rejected valid input.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, APPEND_WORD		, 4, "wordDictAppend() did not create an expected dictionary word.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, APPEND_POSTING	, 5, "wordDictAppend() did not create the expected unique posting.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LIST_RESULT		, 6, "getWordList() rejected a valid item.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LIST_WORD		, 7, "getWordList() did not expose an expected item word.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, BUILD_RESULT		, 8, "getWordDict() rejected a valid item.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, RESOLVE_RESULT	, 9, "wordDictResolve() returned an unexpected result count.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, RESOLVE_ITEM		, 10, "wordDictResolve() returned an unexpected item order.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, PROJECT_COUNT	, 13, "getWordDict() did not project every source item exactly once.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, PROJECT_CACHE	, 14, "getWordDict() did not clear the raw-view cache before projection.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, REBUILD_RESULT	, 15, "getWordDict() rejected a rebuild with retained word data.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, REBUILD_STORAGE	, 16, "getWordDict() replaced retained workspace storage during an identical rebuild.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, SPANISH_ACCENT	, 17, "Spanish accent normalization did not expose the plain-word variant.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, SAVE_RESULT		, 18, "wordIndexSave() rejected a valid index.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LOAD_RESULT		, 19, "wordIndexLoad() rejected a valid index.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LOAD_LEVEL		, 20, "wordIndexLoad() returned an unexpected level.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, HIERARCHY_ROUTE	, 21, "The recursive index returned an unexpected route.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, HIERARCHY_ITEM	, 22, "The recursive index returned an unexpected source item.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LOAD_ITEM_VIEW	, 23, "wordIndexLoad() did not retain an item view into its input storage.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LOAD_TRUNCATED	, 24, "wordIndexLoad() accepted truncated input.");
GDEFINE_ENUM_VALUED(INDEX_CORE_TEST_RESULT, LOAD_TRAILING	, 25, "wordIndexLoad() accepted trailing input.");

sttc cnst ::llc::SWordIndices * indexWord(cnst ::llc::aobj<::llc::SWordIndices> & wordSet, ::llc::vcst_t word) {
	for(::llc::u2_t iWord = 0; iWord < wordSet.size(); ++iWord)
		if(wordSet[iWord].Text == word)
			rtrn &wordSet[iWord];
	rtrn {};
}

sttc b8_t indexWordHas(cnst ::llc::aobj<::llc::SWordIndices> & wordSet, ::llc::vcst_t word, ::llc::u2_t item) {
	cnst ::llc::SWordIndices * indexed = ::indexWord(wordSet, word);
	rtrn indexed && 0 <= ::llc::find(item, {indexed->Indices.begin(), indexed->Indices.size()});
}

sttc ::llc::err_t testIndexNormalizeAndAppend(::llc::ATestError & errors) {
	stxp ::llc::vcst_c spanishWord[] = {"café"};
	::llc::aobj<::llc::string> spanishNormalized = {};
	if_fail_fe(::llc::getWordList(spanishNormalized, spanishWord));
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_SPANISH_ACCENT, spanishNormalized.size() < 2 || spanishNormalized[1] != "cafe");
	stxp ::llc::vcst_c inputWords[] = {"ALPHA", "the", "Beta"};
	::llc::aobj<::llc::string> normalized = {};
	::llc::err_t normalizeResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_NORMALIZE_RESULT, ::llc::failed((normalizeResult = ::llc::getWordList(normalized, inputWords))), "Result:%i.", normalizeResult);
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_NORMALIZE_COUNT, normalized.size() != ::llc::size(inputWords), "Count:%u.", normalized.size());
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_NORMALIZE_VALUE, normalized[0] != "alpha");
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_NORMALIZE_VALUE, normalized[1].size());
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_NORMALIZE_VALUE, normalized[2] != "beta");

	if_fail_fe(normalized.push_back("alpha"));
	::llc::aobj<::llc::SWordIndices> wordSet = {};
	::llc::err_t appendResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_APPEND_RESULT, ::llc::failed((appendResult = ::llc::wordDictAppend(wordSet, 7, normalized))), "Result:%i.", appendResult);
	cnst ::llc::SWordIndices * alpha = ::indexWord(wordSet, "alpha");
	cnst ::llc::SWordIndices * beta = ::indexWord(wordSet, "beta");
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_APPEND_WORD, !alpha || !beta, "Words:%u.", wordSet.size());
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_APPEND_POSTING, 1 != alpha->Indices.size() || 7 != alpha->Indices[0], "Alpha postings:%u.", alpha->Indices.size());
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_APPEND_POSTING, 1 != beta->Indices.size() || 7 != beta->Indices[0], "Beta postings:%u.", beta->Indices.size());
	rtrn 0;
}

sttc ::llc::err_t testIndexBuildAndResolve(::llc::ATestError & errors) {
	stxp ::llc::vcst_c items[] = {"Alpha orchard common", "Betamax relay common", "Alphabet soup common"};
	::llc::aobj<::llc::vcst_t> itemViews = {};
	::llc::aobj<::llc::string> itemWords = {};
	if_fail_fe(::llc::split(items[0], ' ', itemViews));
	::llc::err_t listResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_LIST_RESULT, ::llc::failed((listResult = ::llc::getWordList(itemWords, itemViews))), "Result:%i.", listResult);
	b8_t foundAlpha = false;
	b8_t foundOrchard = false;
	for(::llc::u2_t iWord = 0; iWord < itemWords.size(); ++iWord) {
		foundAlpha |= itemWords[iWord] == "alpha";
		foundOrchard |= itemWords[iWord] == "orchard";
	}
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_LIST_WORD, false == foundAlpha);
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_LIST_WORD, false == foundOrchard);

	::llc::aobj<::llc::SWordIndices> wordSet = {};
	::llc::SWordDictData wordData = {};
	::llc::u2_t projectedCount = 0;
	b8_t rawCacheWasDirty = false;
	auto project = [&projectedCount, &rawCacheWasDirty](::llc::u2_t iItem, ::llc::u2_t & itemIndex, ::llc::aobj<::llc::vcst_t> & rawWords) -> ::llc::err_t {
			rawCacheWasDirty |= 0 != rawWords.size();
			++projectedCount;
			itemIndex = (iItem + 2) % ::llc::size(items);
			rtrn ::llc::split(items[iItem], ' ', rawWords);
		};
	::llc::err_t buildResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_BUILD_RESULT, ::llc::failed((buildResult = ::llc::getWordDict(wordData, wordSet, ::llc::size(items), project))), "Result:%i.", buildResult);
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_PROJECT_COUNT, projectedCount != ::llc::size(items), "Projected:%u, expected:%u.", projectedCount, ::llc::size(items));
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_PROJECT_CACHE, rawCacheWasDirty);
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_APPEND_WORD, false == ::indexWordHas(wordSet, "alpha", 2));
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_APPEND_POSTING, false == ::indexWordHas(wordSet, "relay", 0));
	cnst ::llc::vcst_t * itemViewStorage = wordData.ItemViews.begin();
	cnst ::llc::string * itemWordStorage = wordData.ItemWords.begin();
	cnst ::llc::sc_t * firstWordStorage = wordData.ItemWords.size() ? wordData.ItemWords[0].begin() : 0;
	projectedCount = 0;
	rawCacheWasDirty = false;
	::llc::aobj<::llc::SWordIndices> rebuiltWordSet = {};
	::llc::err_t rebuildResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_REBUILD_RESULT, ::llc::failed((rebuildResult = ::llc::getWordDict(wordData, rebuiltWordSet, ::llc::size(items), project))), "Result:%i.", rebuildResult);
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_PROJECT_COUNT, projectedCount != ::llc::size(items), "Projected:%u, expected:%u.", projectedCount, ::llc::size(items));
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_PROJECT_CACHE, rawCacheWasDirty);
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_REBUILD_STORAGE, itemViewStorage != wordData.ItemViews.begin() || itemWordStorage != wordData.ItemWords.begin() || firstWordStorage != wordData.ItemWords[0].begin());

	::llc::au2_t resolved = {};
	::llc::err_t sharedResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_RESOLVE_RESULT, (sharedResult = ::llc::wordDictResolve(wordSet, "COMMON", ::llc::size(items), resolved)) != 3 || resolved.size() != 3, "Result:%i, count:%u.", sharedResult, resolved.size());
	for(::llc::u2_t iItem = 0; iItem < resolved.size(); ++iItem)
		LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_RESOLVE_ITEM, resolved[iItem] != iItem, "Position:%u, item:%u.", iItem, resolved[iItem]);
	::llc::err_t resolveResult;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_RESOLVE_RESULT, (resolveResult = ::llc::wordDictResolve(wordSet, "PHA MAX", ::llc::size(items), resolved)) != 3 || resolved.size() != 3, "Result:%i, count:%u.", resolveResult, resolved.size());
	for(::llc::u2_t iItem = 0; iItem < resolved.size(); ++iItem)
		LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_RESOLVE_ITEM, resolved[iItem] != iItem, "Position:%u, item:%u.", iItem, resolved[iItem]);
	::llc::err_t emptyResult;
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_RESOLVE_RESULT, (emptyResult = ::llc::wordDictResolve(wordSet, "", ::llc::size(items), resolved)) || resolved.size(), "Result:%i, count:%u.", emptyResult, resolved.size());

	rtrn 0;
}

sttc ::llc::err_t testIndexHierarchyPersistence(::llc::ATestError & errors) {
	stxp ::llc::vcst_c documents[] =
		{ "alpha orchard common", "beta river common"
		, "gamma orchard common", "delta forge common"
		, "epsilon lightning common", "zeta orchard common"
		};
	stxp ::llc::vcst_c documentPaths[] = {"page-0", "page-1", "page-2", "page-3", "page-4", "page-5"};
	::llc::aobj<::llc::SWordIndex> leaves = {};
	if_fail_fe(leaves.resize(3));
	if_fail_fe(leaves.enumerate([&](::llc::u2_t iLeaf, ::llc::SWordIndex & leaf) -> ::llc::err_t {
		leaf.Level = 0;
		if_fail_fe(leaf.Items.resize(2));
		if_fail_fe(leaf.Items.enumerate([iLeaf](::llc::u2_t iItem, ::llc::vcst_t & item) -> ::llc::err_t {
			item = documentPaths[iLeaf * 2 + iItem];
			rtrn 0;
		}));
		rtrn ::llc::getWordDict(leaf.Words, leaf.Items.size(), [iLeaf](::llc::u2_t iItem, ::llc::u2_t & itemIndex, ::llc::aobj<::llc::vcst_t> & views) -> ::llc::err_t {
			itemIndex = iItem;
			rtrn ::llc::split(documents[iLeaf * 2 + iItem], ' ', views);
		});
	}));

	::llc::aobj<::llc::SWordIndex> routes = {};
	if_fail_fe(routes.resize(2));
	if_fail_fe(routes.enumerate([&](::llc::u2_t iRoute, ::llc::SWordIndex & route) -> ::llc::err_t {
		route.Level = 1;
		cnst ::llc::u2_t leafCount = iRoute ? 1 : 2;
		cnst ::llc::u2_t leafBase = iRoute ? 2 : 0;
		if_fail_fe(route.Items.resize(leafCount));
		if_fail_fe(route.Items.enumerate([leafBase](::llc::u2_t iItem, ::llc::vcst_t & item) -> ::llc::err_t {
			item = documentPaths[(leafBase + iItem) * 2];
			rtrn 0;
		}));
		rtrn ::llc::getWordDict(route.Words, leafCount, [&](::llc::u2_t iLeaf, ::llc::u2_t & itemIndex, ::llc::aobj<::llc::vcst_t> & views) -> ::llc::err_t {
			itemIndex = iLeaf;
			rtrn leaves[leafBase + iLeaf].Words.for_each([&views](cnst ::llc::SWordIndices & word) -> ::llc::err_t {
				rtrn views.push_back(word.Text);
			});
		});
	}));

	::llc::SWordIndex root = {};
	root.Level = 2;
	stxp ::llc::vcst_c routePaths[] = {"route-0.lli", "route-1.lli"};
	if_fail_fe(root.Items.append(routePaths));
	if_fail_fe(::llc::getWordDict(root.Words, routes.size(), [&](::llc::u2_t iRoute, ::llc::u2_t & itemIndex, ::llc::aobj<::llc::vcst_t> & views) -> ::llc::err_t {
		itemIndex = iRoute;
		rtrn routes[iRoute].Words.for_each([&views](cnst ::llc::SWordIndices & word) -> ::llc::err_t {
			rtrn views.push_back(word.Text);
		});
	}));

	::llc::aobj<::llc::SWordIndex> restoredLeaves = {}, restoredRoutes = {};
	::llc::aobj<::llc::au0_t> savedLeaves = {}, savedRoutes = {};
	if_fail_fe(restoredLeaves.resize(leaves.size()));
	if_fail_fe(restoredRoutes.resize(routes.size()));
	if_fail_fe(savedLeaves.resize(leaves.size()));
	if_fail_fe(savedRoutes.resize(routes.size()));
	if_fail_fe(leaves.enumerate([&](::llc::u2_t iLeaf, cnst ::llc::SWordIndex & leaf) -> ::llc::err_t {
		LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_SAVE_RESULT, ::llc::failed(::llc::wordIndexSave(savedLeaves[iLeaf], leaf)), "Leaf:%u.", iLeaf);
		::llc::vcu0_t input = savedLeaves[iLeaf];
		LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_LOAD_RESULT, ::llc::failed(::llc::wordIndexLoad(input, restoredLeaves[iLeaf])), "Leaf:%u.", iLeaf);
		rtrn 0;
	}));
	if_fail_fe(routes.enumerate([&](::llc::u2_t iRoute, cnst ::llc::SWordIndex & route) -> ::llc::err_t {
		LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_SAVE_RESULT, ::llc::failed(::llc::wordIndexSave(savedRoutes[iRoute], route)), "Route:%u.", iRoute);
		::llc::vcu0_t input = savedRoutes[iRoute];
		LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_LOAD_RESULT, ::llc::failed(::llc::wordIndexLoad(input, restoredRoutes[iRoute])), "Route:%u.", iRoute);
		rtrn 0;
	}));
	::llc::au0_t savedRoot = {};
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_SAVE_RESULT, ::llc::failed(::llc::wordIndexSave(savedRoot, root)), "Root bytes:%u.", savedRoot.size());
	::llc::SWordIndex restoredRoot = {};
	::llc::vcu0_t rootInput = savedRoot;
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_LOAD_RESULT, ::llc::failed(::llc::wordIndexLoad(rootInput, restoredRoot)), "Root bytes:%u.", savedRoot.size());
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_LOAD_LEVEL, restoredRoot.Level != 2, "Level:%u.", restoredRoot.Level);
	cnst ::llc::err_t rootItemOffset = savedRoot.find(root.Items[0].as<::llc::u0_c>());
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_LOAD_ITEM_VIEW, rootItemOffset < 0, "Offset:%i.", rootItemOffset);
	LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_LOAD_ITEM_VIEW, restoredRoot.Items[0] != root.Items[0] || restoredRoot.Items[0].begin() != (::llc::sc_c*)&savedRoot[rootItemOffset], "Offset:%i.", rootItemOffset);

	::llc::au2_t matchedRoutes = {}, matchedLeaves = {}, matchedItems = {}, matchedDocuments = {};
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_HIERARCHY_ROUTE, 2 != ::llc::wordDictResolve(restoredRoot.Words, "orchard", restoredRoot.Items.size(), matchedRoutes), "Routes:%u.", matchedRoutes.size());
	if_fail_fe(matchedRoutes.for_each([&](cnst ::llc::u2_t & iRoute) -> ::llc::err_t {
		cnst ::llc::SWordIndex & route = restoredRoutes[iRoute];
		if_fail_fe(::llc::wordDictResolve(route.Words, "orchard", route.Items.size(), matchedLeaves));
		rtrn matchedLeaves.for_each([&](cnst ::llc::u2_t & iLeafInRoute) -> ::llc::err_t {
			cnst ::llc::u2_t iLeaf = iRoute ? 2 : iLeafInRoute;
			cnst ::llc::SWordIndex & leaf = restoredLeaves[iLeaf];
			if_fail_fe(::llc::wordDictResolve(leaf.Words, "orchard", leaf.Items.size(), matchedItems));
			rtrn matchedItems.for_each([&](cnst ::llc::u2_t & iItem) -> ::llc::err_t {
				rtrn matchedDocuments.push_back(iLeaf * 2 + iItem);
			});
		});
	}));
	stxp ::llc::u2_c expectedDocuments[] = {0, 2, 5};
	LLC_TEST_REQUIREF(errors, INDEX_CORE_TEST_RESULT_HIERARCHY_ITEM, matchedDocuments.size() != ::llc::size(expectedDocuments), "Documents:%u.", matchedDocuments.size());
	if_fail_fe(matchedDocuments.enumerate([&](::llc::u2_t iDocument, cnst ::llc::u2_t & document) -> ::llc::err_t {
		LLC_TEST_CHECKF(errors, INDEX_CORE_TEST_RESULT_HIERARCHY_ITEM, document != expectedDocuments[iDocument], "Position:%u. Document:%u.", iDocument, document);
		rtrn 0;
	}));

	::llc::vcu0_t truncatedInput = {savedRoot.begin(), savedRoot.size() - 1};
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_LOAD_TRUNCATED, !::llc::failed(::llc::wordIndexLoad(truncatedInput, restoredRoot)));
	::llc::au0_t trailing = savedRoot;
	if_fail_fe(trailing.push_back(0));
	::llc::vcu0_t trailingInput = trailing;
	LLC_TEST_CHECK(errors, INDEX_CORE_TEST_RESULT_LOAD_TRAILING, !::llc::failed(::llc::wordIndexLoad(trailingInput, restoredRoot)));
	rtrn 0;
}

::llc::err_t test_index(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(::testIndexNormalizeAndAppend(errors));
	if_fail_fe(::testIndexBuildAndResolve(errors));
	if_fail_fe(::testIndexHierarchyPersistence(errors));
	rtrn 0;
}

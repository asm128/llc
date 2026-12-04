#include "llc_index.h"
#include "llc_apod_serialize.h"
#include "llc_file.h"
#include "llc_parse.h"
#include "llc_keyval_view.h"
#include "llc_stdstring.h"
#include "llc_string_compose.h"
#include <unordered_map>

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();

usng nmsp llc;

stxp llc::u2_c WORD_INDEX_MAGIC = 0x31494C4C;
stxp llc::u2_c WORD_INDEX_MAX_ITEMS = 1000000;
stxp llc::u2_c WORD_INDEX_MAX_WORDS = 10000000;

llc::err_t	llc::wordIndexSave				(au0_t & output, cnst SWordIndex & index) {
	if_true_fef(index.Items.size() > WORD_INDEX_MAX_ITEMS, "Index items:%u.", index.Items.size());
	if_true_fef(index.Words.size() > WORD_INDEX_MAX_WORDS, "Index words:%u.", index.Words.size());
	if_fail_fe(output.clear());
	if_fail_fe(savePOD(output, WORD_INDEX_MAGIC));
	if_fail_fe(savePOD(output, index.Level));
	if_fail_fe(savePOD(output, index.Items.size()));
	if_fail_fe(index.Items.for_each([&output](cnst string & item) -> err_t {
		rtrn saveView(output, vcst_t{item.begin(), item.size()});
	}));
	if_fail_fe(savePOD(output, index.Words.size()));
	cnst err_t wordsSaved = index.Words.for_each([&output, &index](cnst SWordIndices & word) -> err_t {
		if_true_fef(word.Indices.size() > index.Items.size(), "Word:%.*s. Postings:%u. Items:%u.", LLC_VIEW_ARGS(word.Text), word.Indices.size(), index.Items.size());
		cnst err_t postingsValid = word.Indices.for_each([&index, &word](cnst u2_t & iItem) -> err_t {
			if_true_fef(iItem >= index.Items.size(), "Word:%.*s. Posting:%u. Items:%u.", LLC_VIEW_ARGS(word.Text), iItem, index.Items.size());
			rtrn 0;
		});
		if_fail_fe(postingsValid);
		if_fail_fe(saveView(output, vcst_t{word.Text.begin(), word.Text.size()}));
		rtrn saveView(output, vcu2_t{word.Indices.begin(), word.Indices.size()});
	});
	if_fail_fe(wordsSaved);
	rtrn 0;
}

llc::err_t	llc::wordIndexLoad				(vcu0_t & input, SWordIndex & index) {
	SWordIndex loaded = {};
	u2_t magic = 0, itemCount = 0, wordCount = 0;
	if_fail_fe(loadPOD(input, magic));
	if_true_fef(magic != WORD_INDEX_MAGIC, "Index magic:%u.", magic);
	if_fail_fe(loadPOD(input, loaded.Level));
	if_fail_fe(loadPOD(input, itemCount));
	if_true_fef(itemCount > WORD_INDEX_MAX_ITEMS || itemCount > input.size(), "Index items:%u. Bytes:%u.", itemCount, input.size());
	if_fail_fe(loaded.Items.resize(itemCount));
	if_fail_fe(loaded.Items.for_each([&input](string & item) -> err_t {
		vcst_t itemView = {};
		if_fail_fe(loadView(input, itemView));
		item = itemView;
		rtrn 0;
	}));
	if_fail_fe(loadPOD(input, wordCount));
	if_true_fef(wordCount > WORD_INDEX_MAX_WORDS || wordCount > input.size(), "Index words:%u. Bytes:%u.", wordCount, input.size());
	if_fail_fe(loaded.Words.resize(wordCount));
	cnst err_t wordsLoaded = loaded.Words.for_each([&input, itemCount](SWordIndices & word) -> err_t {
		vcst_t text = {};
		vcu2_t postings = {};
		if_fail_fe(loadView(input, text));
		if_fail_fe(loadView(input, postings));
		if_true_fef(postings.size() > itemCount, "Word:%.*s. Postings:%u. Items:%u.", LLC_VIEW_ARGS(text), postings.size(), itemCount);
		cnst err_t postingsValid = postings.for_each([itemCount, text](cnst u2_t & iItem) -> err_t {
			if_true_fef(iItem >= itemCount, "Word:%.*s. Posting:%u. Items:%u.", LLC_VIEW_ARGS(text), iItem, itemCount);
			rtrn 0;
		});
		if_fail_fe(postingsValid);
		word.Text = text;
		word.Indices = postings;
		rtrn 0;
	});
	if_fail_fe(wordsLoaded);
	if_true_fef(input.size(), "Index trailing bytes:%u.", input.size());
	index = ::std::move(loaded);
	rtrn 0;
}

llc::err_t	llc::wordIndexFileSave			(vcst_t path, cnst SWordIndex & index) {
	au0_t output = {};
	if_fail_fef(wordIndexSave(output, index), "Index:%.*s.", LLC_VIEW_ARGS(path));
	rtrn fileFromMemory(path, output);
}

llc::err_t	llc::wordIndexFileLoad			(vcst_t path, SWordIndex & index) {
	au0_t inputStorage = {};
	if_fail_fef(fileToMemory(path, inputStorage), "Index:%.*s.", LLC_VIEW_ARGS(path));
	vcu0_t input = inputStorage;
	rtrn wordIndexLoad(input, index);
}

llc::err_t	llc::wordListNormalize			(aobj<string> & itemWords, view<vcst_c> upper, view<vcst_c> exceptions) {
	if_fail_fe(itemWords.resize(upper.size()));
	cnst kv<vcst_t>			replaceDict	[]						=
		{	{ "áéíóúàèìòùäëïöüãõñçºª"
			, "aeiouaeiouaeiouaoncoa"
			}
		};
	string					fixedWord;
	for(u2_t iWord = 0, countWords = upper.size(); iWord < countWords; ++iWord) {
		vcst_t					originalWord						= upper[iWord];
		trim(originalWord);
		string					& finalWord							= itemWords[iWord];
		finalWord.clear();
		if_fail_fe(append_strings(finalWord, originalWord));
		tolower(finalWord);
		if(0 <= exceptions.find(finalWord)) {
			finalWord.clear();
			continue;
		}
		fixedWord.clear();
		b8_t					replaced		= false;
		for(u2_t iChar = 0; iChar < finalWord.size(); ++iChar) {
			b8_t found = false;
			for(u2_t iTable = 0; iTable < size(replaceDict); ++iTable) {
				cnst kv<vcst_t> &	table = replaceDict[iTable];
				if(iChar + 1 >= finalWord.size())
					continue;
				cnst err_t iItem = table.Key.find(vcst_t{&finalWord[iChar], 2});
				if(0 <= iItem && 0 == (iItem % 2)) {
					if_fail_fe(fixedWord.push_back(table.Val[iItem / 2]));
					++iChar;
					found = replaced = true;
					break;
				}
			}
			if(false == found)
				if_fail_fe(fixedWord.push_back(finalWord[iChar]));
		}
		if(replaced) {
			if_fail_fe(itemWords.push_back(fixedWord));
		}
	}
	return 0;
}

llc::err_t	llc::getWordList				(aobj<string> & itemWords, view<vcst_c> upper, view<vcst_c> exceptions) {
	rtrn wordListNormalize(itemWords, upper, exceptions);
}

llc::err_t	llc::wordDictAppend				(aobj<SWordIndices> & wordSet, u2_t iItem, view<cnst string> itemWords) {
	for(u2_t iItemWord = 0; iItemWord < itemWords.size(); ++iItemWord) {
		vcst_t			itemWord			= itemWords[iItemWord];
		if(1 >= itemWord.size())
			continue;
		b8_t			bFound				= false;
		if(',' == itemWord[itemWord.size() - 1] || '.' == itemWord[itemWord.size() - 1]) {
			if_fail_fe(itemWord.slice(itemWord, 0, itemWord.size()-1));
			if(0 >= itemWord.size())
				continue;
		}
		for(u2_t iWordInSet = 0; iWordInSet < wordSet.size(); ++iWordInSet) {
			SWordIndices	& dictWord			= wordSet[iWordInSet];
			if(itemWord != dictWord.Text)
				continue;
			bFound		= true;
			if(0 > find(iItem, {dictWord.Indices.begin(), dictWord.Indices.size()}))
				if_fail_fe(dictWord.Indices.push_back(iItem));
		}
		if(false == bFound)
			if_fail_fe(wordSet[wordSet.push_back({itemWord})].Indices.push_back(iItem));
	}
	return 0;
}

llc::err_t	llc::wordDictBuild				(SWordDictData & wordData, aobj<SWordIndices> & wordSet, u2_t sourceCount, cnst FWordDictProject & funcGetItemViews, view<vcst_c> exceptions) {
	::std::unordered_map<::std::string, u2_t> lookup = {};
	cnst err_t lookupBuilt = wordSet.enumerate([&lookup](u2_t iWord, cnst SWordIndices & word) -> err_t {
		lookup.emplace(::std::string{word.Text.begin(), word.Text.size()}, iWord);
		rtrn 0;
	});
	if_fail_fe(lookupBuilt);
	SWordIndices * currentWord = {};
	u2_t iSource = 0;
	while(iSource < sourceCount) {
		u2_t itemIndex = iSource;
		if_fail_fe(wordData.ItemViews.clear());
		if_fail_fe(funcGetItemViews(iSource, itemIndex, wordData.ItemViews));
		if_fail_fe(getWordList(wordData.ItemWords, wordData.ItemViews, exceptions));
		cnst view<cnst string> words = {wordData.ItemWords.begin(), wordData.ItemWords.size()};
		cnst err_t wordsAppended = words.for_each([&](cnst string & normalized) -> err_t {
			vcst_t word = normalized;
			if(!word.size())
				rtrn 0;
			if(word[word.size() - 1] == ',' || word[word.size() - 1] == '.')
				if_fail_fe(word.slice(word, 0, word.size() - 1));
			if(!word.size())
				rtrn 0;
			::std::string key{word.begin(), word.size()};
			cnst auto found = lookup.find(key);
			if(found != lookup.end())
				currentWord = &wordSet[found->second];
			else {
				cnst err_t iWord = wordSet.push_back({word});
				if_fail_fe(iWord);
				lookup.emplace(::std::move(key), (u2_t)iWord);
				currentWord = &wordSet[iWord];
			}
			if(0 > find(itemIndex, {currentWord->Indices.begin(), currentWord->Indices.size()}))
				rtrn currentWord->Indices.push_back(itemIndex);
			rtrn 0;
		});
		if_fail_fe(wordsAppended);
		++iSource;
	}
	rtrn 0;
}

llc::err_t	llc::wordDictResolve	(view<cnst SWordIndices> wordSet, vcst_t input, u2_t itemCount, au2_t & itemIndices, view<vcst_c> exceptions) {
	if_fail_fe(itemIndices.clear());
	aobj<vcst_t>		inputWords						= {};
	aobj<string>		normalizedWords					= {};
	au0_t				matchedItems						= {};
	if_fail_fe(split(input, ' ', inputWords));
	if_fail_fe(wordListNormalize(normalizedWords, inputWords, exceptions));
	if_fail_fe(matchedItems.resize(itemCount));
	matchedItems.fill(0);
	for(u2_t iInputWord = 0; iInputWord < normalizedWords.size(); ++iInputWord) {
		vcst_c		inputWord						= normalizedWords[iInputWord];
		if(0 == inputWord.size())
			continue;
		for(u2_t iWord = 0; iWord < wordSet.size(); ++iWord) {
			cnst SWordIndices & indexedWord					= wordSet[iWord];
			if(0 > indexedWord.Text.find(inputWord))
				continue;
			for(u2_t iPosting = 0; iPosting < indexedWord.Indices.size(); ++iPosting) {
				u2_c		itemIndex						= indexedWord.Indices[iPosting];
				if_true_fef(itemIndex >= itemCount, "Invalid item index: %u. Item count: %u.", itemIndex, itemCount);
				matchedItems[itemIndex] = 1;
			}
		}
	}
	for(u2_t iItem = 0; iItem < matchedItems.size(); ++iItem)
		if(matchedItems[iItem])
			if_fail_fe(itemIndices.push_back(iItem));
	rtrn (err_t)itemIndices.size();
}

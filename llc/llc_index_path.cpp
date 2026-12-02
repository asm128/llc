#include "llc_index_path.h"
#include "llc_string_compose.h"

usng nmsp llc;

sttc llc::err_t	pathRelative				(llc::string & output, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	if_fail_fe(output.clear());
	cnst SPathNode		* hierarchy[128]					= {};
	u2_t				count							= 0;
	for(cnst SPathNode * current = &node; current; current = current->Parent) {
		if_true_fef(count >= size(hierarchy), "Path hierarchy exceeds SPathInfo: %u.", count);
		hierarchy[count++] = current;
	}
	while(count) {
		cnst SPathNode		& current						= *hierarchy[--count];
		if_true_fef(current.ObjectIndex >= tree.Name.size(), "Invalid path object index: %u.", current.ObjectIndex);
		if(output.size())
			if_fail_fe(output.push_back('/'));
		if_fail_fe(append_strings(output, tree.Name[current.ObjectIndex]));
	}
	rtrn output.size();
}

llc::err_t	llc::pathNodePath			(llc::string & relativePath, llc::string & output, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	if_fail_fe(::pathRelative(relativePath, tree, node));
	if_fail_fe(output.clear());
	rtrn pathNameCompose(tree.Root, relativePath, output);
}

llc::err_t	llc::pathNodePath			(llc::string & output, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	llc::string			relativePath						= {};
	rtrn pathNodePath(relativePath, output, tree, node);
}

sttc llc::err_t	pathWordViews				(llc::aobj<llc::vcst_t> & upper, cnst llc::SPathIndexData & item) {
	if(false == item.IndexPath)
		rtrn 0;
	if_fail_fe(split(item.FilePath, '/', upper));
	if_fail_fe(split(item.RelativePath, '/', upper));
	vcst_t			fileName							= {};
	if_fail_fe(pathFilename(item.RelativePath, fileName));
	if_fail_fe(split(fileName, ' ', upper));
	vcst_t				title								= fileName;
	if(false == item.Folder) {
		if_fail_fe(pathStem(fileName, title));
		if(title.size() < fileName.size()) {
			vcst_t				extension;
			if_fail_fe(fileName.slice(extension, title.size() + 1));
			if_fail_fe(split(extension, ' ', upper));
		}
	}
	if_fail_fe(split(title, ' ', upper));
	if_fail_fe(upper.push_back(item.Folder ? vcst_t{"folder"} : vcst_t{"file"}));
	rtrn 0;
}

sttc b8_t	pathContentsText				(llc::vcst_t contents) {
	for(u2_t iByte = 0; iByte < contents.size(); ++iByte) {
		cnst u0_t		value							= (u0_t)contents[iByte];
		if(0 == value || (value < ' ' && '\t' != value && '\n' != value && '\r' != value))
			rtrn false;
	}
	rtrn true;
}

sttc llc::err_t	pathContentWordViews			(llc::aobj<llc::vcst_t> & upper, llc::vcst_t contents) {
	for(u2_t begin = 0; begin < contents.size();) {
		while(begin < contents.size() && (u0_t)contents[begin] <= ' ')
			++begin;
		u2_t				end								= begin;
		while(end < contents.size() && (u0_t)contents[end] > ' ')
			++end;
		if(begin < end)
			if_fail_fe(upper.push_back({contents.begin() + begin, end - begin}));
		begin = end;
	}
	rtrn upper.size();
}

sttc llc::err_t	pathIndexViews				(llc::aobj<llc::vcst_t> & upper, cnst llc::SPathIndexData & item) {
	if_fail_fe(::pathWordViews(upper, item));
	if(item.Folder || false == ::pathContentsText(item.FileContents))
		rtrn 0;
	rtrn ::pathContentWordViews(upper, item.FileContents);
}

llc::err_t	llc::getWordList					(aobj<string> & itemWords, cnst SPathIndexData & item, view<vcst_c> exceptions) {
	aobj<vcst_t>			upper								= {};
	if_fail_fe(::pathIndexViews(upper, item));
	rtrn llc::getWordList(itemWords, upper, exceptions);
}

llc::err_t	llc::getWordDict	(SWordDictData & wordData, aobj<SWordIndices> & wordSet, cnst SPathIndexData & item, u2_t iItem, view<vcst_c> exceptions) {
	rtrn getWordDict(wordData, wordSet, 1
		, [&item, iItem](u2_t, u2_t & itemIndex, aobj<vcst_t> & itemViews) {
			itemIndex = iItem;
			rtrn ::pathIndexViews(itemViews, item);
		}
		, exceptions);
}

llc::err_t	llc::getWordDict	(SWordDictData & wordData, aobj<SWordIndices> & wordSet, view<cnst SPathIndexData> items, view<vcst_c> exceptions) {
	rtrn getWordDict(wordData, wordSet, items.size()
		, [items](u2_t iItem, u2_t & itemIndex, aobj<vcst_t> & itemViews) {
			itemIndex = iItem;
			rtrn ::pathIndexViews(itemViews, items[iItem]);
		}
		, exceptions);
}



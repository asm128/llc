#include "llc_index_path.h"
#include "llc_file.h"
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

sttc llc::err_t	pathNodePath				(llc::string & relativePath, llc::string & output, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	if_fail_fe(::pathRelative(relativePath, tree, node));
	if_fail_fe(output.clear());
	rtrn pathNameCompose(tree.Root, relativePath, output);
}

llc::err_t	llc::pathNodePath			(llc::string & output, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	llc::string			relativePath						= {};
	rtrn ::pathNodePath(relativePath, output, tree, node);
}

sttc llc::err_t	pathWordViews				(llc::aobj<llc::vcst_t> & upper, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	for(cnst SPathNode * parent = node.Parent; parent; parent = parent->Parent)
		if_fail_fe(split(tree.Name[parent->ObjectIndex], ' ', upper));
	vcst_c			fileName							= tree.Name[node.ObjectIndex];
	if_fail_fe(split(fileName, ' ', upper));
	vcst_t				title								= fileName;
	if(false == node.Info->Folder) {
		if_fail_fe(pathStem(fileName, title));
		if(title.size() < fileName.size()) {
			vcst_t				extension;
			if_fail_fe(fileName.slice(extension, title.size() + 1));
			if_fail_fe(split(extension, ' ', upper));
		}
	}
	if_fail_fe(split(title, ' ', upper));
	if_fail_fe(upper.push_back(node.Info->Folder ? vcst_t{"folder"} : vcst_t{"file"}));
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

sttc llc::err_t	pathIndexViews				(llc::SPathIndexData & indexData, llc::string & relativePath, llc::string & filePath, llc::string & fileContents, llc::aobj<llc::vcst_t> & upper, cnst llc::SPathTree & tree, cnst llc::SPathNode & node) {
	if_fail_fe(::pathNodePath(relativePath, filePath, tree, node));
	indexData.RelativePath = relativePath;
	indexData.FilePath = filePath;
	if(indexData.IndexPath) {
		if_fail_fe(::llc::split(indexData.FilePath, '/', upper));
		if_fail_fe(::pathWordViews(upper, tree, node));
	}
	if(node.Info->Folder) {
		if_fail_fe(fileContents.clear());
		indexData.FileContents = fileContents;
		rtrn 0;
	}
	if_fail_fe(fileToMemory(indexData.FilePath, fileContents));
	indexData.FileContents = fileContents;
	if(false == ::pathContentsText(indexData.FileContents))
		rtrn 0;
	rtrn ::pathContentWordViews(upper, indexData.FileContents);
}

llc::err_t	llc::pathWordList					(aobj<string> & itemWords, aobj<vcst_t> & upper, cnst SPathTree & tree, cnst SPathNode & node, view<vcst_c> exceptions) {
	if_fail_fe(upper.clear());
	if_fail_fe(::pathWordViews(upper, tree, node));
	rtrn llc::getWordList(itemWords, upper, exceptions);
}

llc::err_t	llc::getWordDict	(SWordDictData & wordData, SPathIndexData & indexData, string & relativePath, string & filePath, string & fileContents, aobj<SWordIndices> & wordSet, aobj<vcst_t> & reverseMap, cnst SPathTree & tree, view<vcst_c> exceptions) {
	if_true_fef(tree.Tree.size() != tree.Name.size(), "Path tree nodes:%u, names:%u.", tree.Tree.size(), tree.Name.size());
	if_fail_fe(reverseMap.resize(tree.Name.size()));
	rtrn llc::getWordDict(wordData, wordSet, tree.Tree.size()
		, [&indexData, &relativePath, &filePath, &fileContents, &reverseMap, &tree](u2_t iNode, u2_t & itemIndex, aobj<vcst_t> & itemViews) -> err_t {
			cnst pobj<SPathNode> & node = tree.Tree[iNode];
			if_true_fef(!node || !node->Info || node->ObjectIndex >= tree.Name.size(), "Invalid path node: %u.", iNode);
			itemIndex = node->ObjectIndex;
			reverseMap[itemIndex] = tree.Name[itemIndex];
			rtrn ::pathIndexViews(indexData, relativePath, filePath, fileContents, itemViews, tree, *node);
		}
		, exceptions);
}



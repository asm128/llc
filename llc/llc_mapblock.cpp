#include "llc_block.h"
/*
llc::err_t 		llc::SMapBlock::MapGet					(u2_t index, ::llc::vcu0_t & data)				cnst	{
	if_true_vef(-1, index >= Allocator.Views.size(), "Index out of range: %i", index);
	data											= {Allocator.Views[index], Allocator.Counts[index]};
	return 0;
}

llc::err_t 		llc::SMapBlock::MapId					(::llc::vcu0_c & dataToAdd)						cnst	{
	if_true_vef(-1, 0 == dataToAdd.size(), "%s", "Empty data is not allowed");
	for(u2_t iMap = 0; iMap < Allocator.Views.size(); ++iMap) {
		u1_c										currentViewLen							= Allocator.Counts[iMap];
		if(currentViewLen != dataToAdd.size())
			continue;

		if(currentViewLen && 0 == memcmp(Allocator.Views[iMap], dataToAdd.begin(), currentViewLen))
			return iMap;
	}
	return -1;
}
*/
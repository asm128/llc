#include "llc_voxel.h"
#include "llc_geometry.h"
#include "llc_geometry_lh.h"

#ifndef LLC_VOXEL_GEOMETRY_H_23627
#define LLC_VOXEL_GEOMETRY_H_23627

nmsp llc
{
	struct SVoxelGeometry {
		::llc::SGeometryBuffers						Geometry			= {};
		::llc::au2_t								VoxelIndices		= {};
		::llc::au2_t								FaceIndices			= {};
		::llc::apod<::llc::SRenderMaterialPaletted>	Materials			= {};
		::llc::apod<::llc::SGeometryGroup>			GeometrySlices	[6]	= {};
		::llc::SAABBGeometry						AABBModel			= {};
		::llc::SAABBGeometry						AABBSlices		[6]	= {};
	};

	llc::err_t 		geometryVoxelModel	(::llc::SVoxelGeometry & output, cnst ::llc::SVoxelMap<u0_t> & voxelMap);

} // nmsp

#endif // LLC_VOXEL_GEOMETRY_H_098273498237423
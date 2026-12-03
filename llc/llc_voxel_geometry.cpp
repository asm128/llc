#include "llc_voxel_geometry.h"

LLC_USING_TYPEINT();


sttc	llc::err_t geometryVoxelFace
	( ::llc::SGeometryBuffers						& geometry
	, cnst ::llc::n3f2_t							& voxelPos
	, cnst ::llc::view<cnst ::llc::n3f2_t>	& rawVertices
	, cnst ::llc::vcu0_t						& rawIndices
	) {
	::llc::n3f2_t				vertices [4]				= {}; 
	u2_t					indices  [6]				= {}; 
	u2_t					offsetVertex				= geometry.Positions.size();
	for(u2_t iVertex = 0; iVertex < 4; ++iVertex)
		vertices[iVertex] = rawVertices[iVertex] + voxelPos; 

	for(u2_t iIndex = 0; iIndex < 6; ++iIndex)
		indices[iIndex] = rawIndices[iIndex] + offsetVertex;

	if_fail_fe(geometry.Positions			.append(vertices));
	if_fail_fe(geometry.PositionIndices	.append(indices));
	return 0;
}

llc::err_t 		llc::geometryVoxelModel		(::llc::SVoxelGeometry & output, cnst ::llc::SVoxelMap<u0_t> & voxelMap) {
	cnst ::llc::n3u0_t		dimensions				= voxelMap.Dimensions;

	::llc::SGeometryBuffers	& geometry				= output.Geometry;
	::llc::apod<::llc::SRenderMaterialPaletted>		& materials				= output.Materials;

	::llc::SAABBGeometry		& aabbModel				= output.AABBModel;
	for(u2_t i = 0; i < 8; ++i) {
		aabbModel.Vertices[i]								= ::llc::VOXEL_VERTICES[i];
		aabbModel.Vertices[i].Scale(dimensions.f2());
	}

	::llc::view<cnst ::llc::bgra>	rgba					= voxelMap.Palette;
	if(0 == rgba.size())
		rgba				= ::llc::VOXEL_PALETTE;

	cnst ::llc::view<cnst ::llc::SVoxel<u0_t>>	voxels					= voxelMap.Voxels;
	for(u2_t iFace = 0; iFace < 6; ++iFace) {
		::llc::apod<::llc::SGeometryGroup>	& faceSlices			= output.GeometrySlices[iFace];
		::llc::SAABBGeometry				& aabbSlice				= output.AABBSlices[iFace];

		cnst ::llc::n3s0_t					faceDelta				= ::llc::VOXEL_DELTAS			[iFace];
		::llc::vcu0_t						rawIndices				= ::llc::VOXEL_FACE_INDICES		[iFace];
		::llc::view<cnst ::llc::n3f2_t>	rawVertices				= {&::llc::VOXEL_FACE_VERTICES	[iFace].A, 4};
		::llc::view<cnst ::llc::n2f2_t>	rawTexCoord				= {&::llc::VOXEL_FACE_UV		[iFace].A, 4};

		geometry.Normals.push_back(::llc::VOXEL_NORMALS[iFace]);
		geometry.TextureCoords.append(rawTexCoord);
		for(u2_t iValue = 0; iValue < rgba.size(); ++iValue) {
			::llc::SGeometryGroup				newGroup					= {};
			newGroup.Geometry				= 0;
			newGroup.Image					= iValue;
			newGroup.Material				= iValue;
			newGroup.Modes.IndexMode		= ::llc::INDEX_MODE_LIST;
			newGroup.Modes.PrimitiveType	= ::llc::PRIMITIVE_TYPE_TRIANGLE;
			newGroup.Slice.Offset			= (u1_t)geometry.PositionIndices.size();
			::llc::minmax<::llc::n3f2_t>			aabbLimits					= {};

			for(u2_t iVoxel = 0; iVoxel < voxels.size(); ++iVoxel) {
				cnst ::llc::SVoxel<u0_t>		voxel						= voxels[iVoxel];
				if(voxel.ColorIndex != iValue)
					continue;

				aabbLimits.Min.x = ::llc::min(aabbLimits.Min.x, (f2_t)voxel.Position.x);
				aabbLimits.Min.y = ::llc::min(aabbLimits.Min.y, (f2_t)voxel.Position.y);
				aabbLimits.Min.z = ::llc::min(aabbLimits.Min.z, (f2_t)voxel.Position.z);
				aabbLimits.Max.x = ::llc::max(aabbLimits.Max.x, (f2_t)voxel.Position.x);
				aabbLimits.Max.y = ::llc::max(aabbLimits.Max.y, (f2_t)voxel.Position.y);
				aabbLimits.Max.z = ::llc::max(aabbLimits.Max.z, (f2_t)voxel.Position.z);

				::llc::bgra							color						= rgba[iValue ? iValue - 1 : 0];
				u0_t								adjacentValue				= {};
				voxelMap.GetValue((voxel.Position.s2() + faceDelta.s2()).u0(), adjacentValue);
				b8_t								renderFace					= 0 == adjacentValue || color.a < 0xFF;
				if(false == renderFace)
					continue;

				::geometryVoxelFace(geometry, voxel.Position.f2(), rawVertices, rawIndices);
				if_fail_fe(output.FaceIndices.push_back(iFace));
				if_fail_fe(output.VoxelIndices.push_back(iVoxel));
			}
			newGroup.Slice.Count						= geometry.PositionIndices.size() / 3;
			if(newGroup.Slice.Count) {
				faceSlices.push_back(newGroup);
				materials.push_back({rgba[iValue], (u1_t)iValue});
				// -- top
				aabbSlice.Vertices[0] = {aabbLimits.Min.x, aabbLimits.Max.y, aabbLimits.Min.z};
				aabbSlice.Vertices[1] = {aabbLimits.Max.x, aabbLimits.Max.y, aabbLimits.Min.z};
				aabbSlice.Vertices[2] = {aabbLimits.Min.x, aabbLimits.Max.y, aabbLimits.Max.z};
				aabbSlice.Vertices[3] = {aabbLimits.Max.x, aabbLimits.Max.y, aabbLimits.Max.z};

				// -- bottom
				aabbSlice.Vertices[4] = {aabbLimits.Min.x, aabbLimits.Min.y, aabbLimits.Min.z};
				aabbSlice.Vertices[5] = {aabbLimits.Max.x, aabbLimits.Min.y, aabbLimits.Min.z};
				aabbSlice.Vertices[6] = {aabbLimits.Min.x, aabbLimits.Min.y, aabbLimits.Max.z};
				aabbSlice.Vertices[7] = {aabbLimits.Max.x, aabbLimits.Min.y, aabbLimits.Max.z};
			}
		}
	}
	return 0;
}

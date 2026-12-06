#ifndef LLC_ATMEL

#include "llc_geometry.h"
#include "llc_voxel.h"
#include "llc_view_n3.h"
#include "llc_sphere.h"

llc::err_t   llc::geometryBuildBox		(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsBox & params) {
	cnst ::llc::u2_t				offsetPositions				= geometry.Positions		.size(); geometry.Positions			.resize(offsetPositions			+ 24);
	cnst ::llc::u2_t				offsetNormals				= geometry.Normals			.size(); geometry.Normals			.resize(offsetNormals			+ 24);
	cnst ::llc::u2_t				offsetTextureCoords			= geometry.TextureCoords	.size(); geometry.TextureCoords		.resize(offsetTextureCoords		+ 24);
	cnst ::llc::u2_t				offsetPositionIndices		= geometry.PositionIndices	.size(); geometry.PositionIndices	.resize(offsetPositionIndices	+ 36);
	cnst ::llc::vcn3f2_t			vertices					= {&::llc::VOXEL_FACE_VERTICES[0].A, 24};
	for(::llc::u2_t iVertex = offsetPositions; iVertex < geometry.Positions.size(); ++iVertex)
		geometry.Positions[iVertex]	= params.Orientation.RotateVector(vertices[iVertex - offsetPositions].Scaled(params.HalfSizes * 2.0f) - params.Origin);

	memcpy(&geometry.Normals		[offsetNormals		], ::llc::VOXEL_FACE_NORMALS.begin(), ::llc::VOXEL_FACE_NORMALS	.byte_count());
	for(::llc::u2_t iVertex = offsetNormals; iVertex < geometry.Normals.size(); ++iVertex)
		geometry.Normals[iVertex]	= params.Orientation.RotateVector(geometry.Normals[iVertex]);
	memcpy(&geometry.TextureCoords	[offsetTextureCoords], ::llc::VOXEL_FACE_UV.begin()		, ::llc::VOXEL_FACE_UV		.byte_count());
	cnst ::llc::vcu1_t			indices						= {::llc::VOXEL_FACE_INDICES_16[0], 36};
	for(::llc::u2_t iIndex = offsetPositionIndices; iIndex < geometry.PositionIndices.size(); ++iIndex) 
		geometry.PositionIndices[iIndex] = offsetPositions + indices[iIndex - offsetPositionIndices];

	return 0;
}

enum SQUARE_MODE 
	{ SQUARE_MODE_TOP_LEFT
	, SQUARE_MODE_TOP_RIGHT
	};

tplt<tpnm _tIndex>
sttc	::llc::err_t	geometryBuildGridIndices	(::llc::apod<_tIndex> & positionIndices, ::llc::u2_t vertexOffset, cnst ::llc::n2u1_t cellCount, bool counterClockwise, bool outward) {
	cnst ::llc::u1_t				pitch						= cellCount.x + 1;								// 2 3 
	cnst ::llc::astu2_t<4>		indices						= counterClockwise ? ::llc::astu2_t<4>{{1U, 0U, ::llc::u2_t(pitch + 1U), pitch}} : ::llc::astu2_t<4>{{0U, 1U, pitch, ::llc::u2_t(pitch + 1U)}};	// 0 1 2 3
	cnst ::llc::u2_t				indices_modes[2][6]			=
		{ {indices[0], indices[2], indices[3], indices[0], indices[3], indices[1]}
		, {indices[0], indices[2], indices[1], indices[1], indices[2], indices[3]}
		};
	cnst ::llc::n2u1_t			halfCount					= {::llc::u1_t(cellCount.x >> 1U), ::llc::u1_t(cellCount.y >> 1U)};
	cellCount.enumerate([&positionIndices, halfCount, indices_modes, vertexOffset, outward](::llc::u2_t & vertexIndex, ::llc::n2u1_t & coord) {
		cnst bool					reverseQuad 
			= ( (coord.x >= halfCount.x && coord.y <  halfCount.y)
			 || (coord.x <  halfCount.x && coord.y >= halfCount.y)
			);
		cnst ::llc::vcu2_t			relative_indices			= indices_modes[((reverseQuad ? SQUARE_MODE_TOP_RIGHT : SQUARE_MODE_TOP_LEFT) + one_if(outward)) % 2];
		for(::llc::u2_t i = 0; i < 6; ++i) {
			positionIndices.push_back(vertexOffset + vertexIndex + relative_indices[i]);
		}
	}, [](::llc::u2_t & vertexIndex, ::llc::n2u1_t & ) { 
		++vertexIndex; 
	});
	return 0;
}
llc::err_t   llc::geometryBuildGrid		(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsGrid & params) {
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	cnst ::llc::n2u1_t			vertexCount					= params.CellCount + ::llc::n2u1_t{1, 1};

	// -- Generate texture coordinates
	cnst ::llc::n2f3_t			cellUnits					= {1.0f / params.CellCount.x, 1.0f / params.CellCount.y};
	vertexCount.for_each([&geometry, &params, cellUnits](::llc::n2u1_t & coord) { geometry.TextureCoords.push_back(::llc::n2u2_t{coord.x, (::llc::u2_t)params.CellCount.y - coord.y}.f2().InPlaceScale(cellUnits).f2()); });

	// -- Generate normals
	geometry.Normals.resize(geometry.Normals.size() + vertexCount.Area(), params.Orientation.RotateVector({0, params.Reverse ? -1.0f : 1.0f, 0}));	// The normals are all the same for grids

	// -- Generate positions
	cnst ::llc::n2f3_t			scale						= params.Size.f3().InPlaceScale(cellUnits);
	vertexCount.for_each([&geometry, scale, params](::llc::n2u1_t & coord) {
		cnst ::llc::n3f3_t			position					= {coord.x * scale.x, 0, coord.y * scale.y};
		geometry.Positions.push_back(params.Orientation.RotateVector(position.f2() - params.Origin));
	});
	return ::geometryBuildGridIndices(geometry.PositionIndices, vertexOffset, params.CellCount, params.Reverse, params.Outward); 
}
llc::err_t   llc::geometryBuildSphere	(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsSphere & params) {
	cnst ::llc::u2_t				 vertexOffset				= geometry.Positions.size();
	cnst ::llc::n2u1_t			vertexCount					= params.CellCount + ::llc::n2u1_t{1, 1};

	// -- Generate texture coordinates
	cnst ::llc::n2f3_t			cellUnits					= {1.0f / params.CellCount.x, 1.0f / params.CellCount.y};
	vertexCount.for_each([&geometry, &params, cellUnits](::llc::n2u1_t & coord) { geometry.TextureCoords.push_back(::llc::n2u2_t{coord.x, (::llc::u2_t)params.CellCount.y - coord.y}.f3().InPlaceScale(cellUnits).f2()); });

	// -- Generate normals and positions
	cnst double				reverseScale				= params.Reverse ? -1.0 : 1.0;
	cnst ::llc::n2f3_t			sliceScale					= ::llc::n2f3_t{::llc::math_2pi * cellUnits.x * reverseScale * params.Circumference, ::llc::math_pi * cellUnits.y};
	cnst double				sliceOffset					= 0; //::llc::math_pi * (1.0 - params.Circumference) * .5;
	for(::llc::u2_t y = 0; y < vertexCount.y; ++y) {
		cnst double				currentY					= sliceScale.y * y;
		cnst double				currentRadius				= sin(currentY);
		for(::llc::u2_t x = 0; x < vertexCount.x; ++x) {
			cnst double				currentX					= sliceScale.x * x + sliceOffset;
			cnst ::llc::n3f3_t			coord 						= ::llc::n3f3_t{currentRadius * cos(currentX), -cos(currentY), currentRadius * sin(currentX)};
			if_fail_fe(geometry.Normals	.push_back(params.Orientation.RotateVector((coord * reverseScale).f2())));
			if_fail_fe(geometry.Positions	.push_back(params.Orientation.RotateVector((coord * params.Radius).f2() - params.Origin)));
		}
	}
	return ::geometryBuildGridIndices(geometry.PositionIndices, vertexOffset, params.CellCount, false, false); 
}
llc::err_t   llc::geometryBuildCircleSide(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsCircle & params) {
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	cnst ::llc::u2_t				vertexCount					= (::llc::u2_t)params.Slices + 1;
	cnst double				cellUnits					= 1.0 / params.Slices;
	cnst double				reverseScale				= params.Reverse ? -1.0 : 1.0;
	cnst double				sliceScale					= cellUnits * ::llc::math_2pi * params.Circumference * reverseScale;
	cnst double				sliceOffset					= 0; //::llc::math_2pi * (1.0 - params.Circumference);

	// -- Generate positions and texture coordinates
	if_fail_fe(geometry.Positions		.push_back(params.Orientation.RotateVector(-params.Origin)));	// The first vertex is the center of the circle
	if_fail_fe(geometry.TextureCoords	.push_back(::llc::n2f2_t{.5f, .5f}));					// The first vertex is the center of the circle
	for(::llc::u2_t iVertex = 0; iVertex < vertexCount; ++iVertex) {
		double						angle						= sliceScale * iVertex + sliceOffset;
		if_fail_fe(geometry.Positions		.push_back(params.Orientation.RotateVector(::llc::n3f3_t{params.Radius}.RotateY(angle).f2() - params.Origin)));
		if_fail_fe(geometry.TextureCoords	.push_back(::llc::n2f3_t{.5}.Rotate(angle).f2() + ::llc::n2f2_t{.5f, .5f}));
	}

	// -- Generate normals
	if_fail_fe(geometry.Normals.resize(geometry.Normals.size() + vertexCount + 1, params.Orientation.RotateVector({0, 1, 0})));	// The normals are all the same for a circle

	for(::llc::u2_t iSlice = 0, sliceCount = params.Slices + 1; iSlice < sliceCount; ++iSlice)
		if_fail_fe(geometry.PositionIndices.append({vertexOffset + 0, vertexOffset + iSlice + 1, vertexOffset + iSlice + 0}));

	return 0; 
}
llc::err_t   llc::geometryBuildCylinderWall	(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsCylinderWall & params) {
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	cnst ::llc::n2u1_t			vertexCount					= params.CellCount + ::llc::n2u1_t{1, 1};

	// -- Generate texture coordinates
	cnst ::llc::n2f3_t			cellUnits					= {1.0f / params.CellCount.x, 1.0f / params.CellCount.y};
	vertexCount.for_each([&geometry, &params, cellUnits](::llc::n2u1_t & coord) { geometry.TextureCoords.push_back(::llc::n2u2_t{coord.x, (::llc::u2_t)params.CellCount.y - coord.y}.f3().InPlaceScale(cellUnits).f2()); });

	// -- Generate normals
	cnst double				reverseScale				= params.Reverse ? -1.0 : 1.0;
	cnst double				lengthScale					= cellUnits.y * params.Height;
	cnst ::llc::n3f3_t			normalBase					= llc::n3f3_t{params.Height, -(params.Radius.Max - params.Radius.Min)}.Normalize() * reverseScale;
	cnst double				sliceScale					= cellUnits.x * ::llc::math_2pi * params.Circumference * reverseScale;
	cnst double				sliceOffset					= 0; //::llc::math_pi * (1.0 - params.Circumference) * .5;
	vertexCount.for_each([&geometry, &normalBase, sliceScale, sliceOffset, &params](::llc::n2u1_t & coord) { geometry.Normals.push_back(params.Orientation.RotateVector((::llc::n3f3_t{normalBase}.RotateY(sliceScale * coord.x + sliceOffset)).f2())); });

	// -- Generate positions
	for(::llc::u2_t y = 0; y < vertexCount.y; ++y) {
		cnst double				radius						= ::llc::interpolate_linear(params.Radius.Min, params.Radius.Max, cellUnits.y * y);
		for(::llc::u2_t x = 0; x < vertexCount.x; ++x)
			geometry.Positions.push_back(params.Orientation.RotateVector(::llc::n3f3_t{radius, (double)y * lengthScale}.RotateY(sliceScale * x + sliceOffset).f2() - params.Origin));
	}
	return ::geometryBuildGridIndices(geometry.PositionIndices, vertexOffset, params.CellCount, false, false); 
}
//
llc::err_t   llc::geometryBuildFigure0	(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsHelix & params) { //(::llc::SGeometryQuads & geometry, ::llc::u2_t stacks, ::llc::u2_t slices, float radius, cnst ::llc::n3f2_t & gridCenter)	{
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	cnst ::llc::n2u1_t			vertexCount					= params.CellCount + ::llc::n2u1_t{1, 1};

	// -- Generate texture coordinates
	cnst ::llc::n2f3_t			cellUnits					= {1.0f / params.CellCount.x, 1.0f / params.CellCount.y};
	geometry.TextureCoords	.reserve(vertexCount.Area());
	geometry.Positions		.reserve(vertexCount.Area());
	geometry.Normals		.reserve(vertexCount.Area());
	vertexCount.for_each([&geometry, &params, cellUnits](::llc::n2u1_t & coord) { geometry.TextureCoords.push_back(::llc::n2u2_t{coord.x, (::llc::u2_t)params.CellCount.y - coord.y}.f2().InPlaceScale(cellUnits).f2()); });

	//cnst double				lengthScale					= cellUnits.y * params.Length;
	cnst ::llc::n2f3_t			sliceScale					= ::llc::n2f3_t{::llc::math_2pi * cellUnits.x, ::llc::math_pi * cellUnits.y};
	for(::llc::u2_t y = 0; y < vertexCount.y; ++y) {
		cnst double				radius						= ::llc::interpolate_linear(params.Radius.Min, params.Radius.Max, cellUnits.y * y);
		for(::llc::u2_t x = 0; x < vertexCount.x; ++x) {
			::llc::n3f3_t				position					= {sin(sliceScale.y * y) * sin(sliceScale.x * x) * radius, sin(sliceScale.y * y) * sin(::llc::math_pi * x / params.CellCount.x) * params.Length, cos(sliceScale.x * x) * radius};
			geometry.Positions.push_back(params.Orientation.RotateVector(position.f2() - params.Origin));
		}
	}
	cnst ::llc::u2_t				indexOffset				= geometry.PositionIndices.size();
	if_fail_fe(::geometryBuildGridIndices(geometry.PositionIndices, vertexOffset, params.CellCount, false, false)); 
	for(::llc::u2_t iVertexIndex = indexOffset; iVertexIndex < geometry.PositionIndices.size(); iVertexIndex += 3) {
		cnst ::llc::n3f2_t	a	= geometry.Positions[geometry.PositionIndices[iVertexIndex + 0]];
		cnst ::llc::n3f2_t	b	= geometry.Positions[geometry.PositionIndices[iVertexIndex + 1]];
		cnst ::llc::n3f2_t	c	= geometry.Positions[geometry.PositionIndices[iVertexIndex + 2]];
		geometry.Normals.push_back(params.Orientation.RotateVector((a - b).Normalize().Cross((a - c).Normalize()).Normalize()));
	}
	return 0;
}
llc::err_t   llc::geometryBuildHelixHalf	(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsHelix & params) {
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	cnst ::llc::n2u1_t			vertexCount					= params.CellCount + ::llc::n2u1_t{1, 1};

	// -- Generate texture coordinates
	cnst ::llc::n2f3_t			cellUnits					= {1.0f / params.CellCount.x, 1.0f / params.CellCount.y};
	geometry.TextureCoords	.reserve(vertexCount.Area());
	geometry.Positions		.reserve(vertexCount.Area());
	geometry.Normals		.reserve(vertexCount.Area());
	vertexCount.for_each([&geometry, &params, cellUnits](::llc::n2u1_t & coord) { geometry.TextureCoords.push_back(::llc::n2u2_t{coord.x, (::llc::u2_t)params.CellCount.y - coord.y}.f2().InPlaceScale(cellUnits).f2()); });

	//cnst double				lengthScale					= cellUnits.y * params.Length;
	cnst ::llc::n2f3_t			sliceScale					= ::llc::n2f3_t{::llc::math_2pi * cellUnits.x, ::llc::math_pi * cellUnits.y};
	for(::llc::u2_t y = 0; y < vertexCount.y; ++y) {
		cnst double				radius						= ::llc::interpolate_linear(params.Radius.Min, params.Radius.Max, cellUnits.y * y);
		for(::llc::u2_t x = 0; x < vertexCount.x; ++x) {
			::llc::n3f3_t				position					= {sin(sliceScale.y * y) * sin(sliceScale.x * x) * radius, sin(sliceScale.y * y) * cos(::llc::math_pi * x / params.CellCount.x) * params.Length, cos(sliceScale.x * x) * radius};
			geometry.Positions.push_back(params.Orientation.RotateVector(position.f2() - params.Origin));
		}
	}

	cnst ::llc::u2_t				indexOffset				= geometry.PositionIndices.size();
	if_fail_fe(::geometryBuildGridIndices(geometry.PositionIndices, vertexOffset, params.CellCount, false, false)); 
	for(::llc::u2_t iVertexIndex = indexOffset; iVertexIndex < geometry.PositionIndices.size(); iVertexIndex += 3) {
		cnst ::llc::n3f2_t	a	= geometry.Positions[geometry.PositionIndices[iVertexIndex + 0]];
		cnst ::llc::n3f2_t	b	= geometry.Positions[geometry.PositionIndices[iVertexIndex + 1]];
		cnst ::llc::n3f2_t	c	= geometry.Positions[geometry.PositionIndices[iVertexIndex + 2]];
		geometry.Normals.push_back(params.Orientation.RotateVector((a - b).Normalize().Cross((a - c).Normalize()).Normalize()));
	}
	return 0;
}
llc::err_t   llc::geometryBuildHelix		(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsHelix & params)	{
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	cnst ::llc::u2_t				normalOffset				= geometry.Normals.size();
	cnst ::llc::u2_t				indexOffset				= geometry.PositionIndices.size();
	if_fail_fe(llc::geometryBuildHelixHalf(geometry, params));
	cnst ::llc::u2_t				vertexCount					= geometry.Positions.size() - vertexOffset;
	cnst ::llc::u2_t				normalCount					= geometry.Normals.size() - normalOffset;
	cnst ::llc::u2_t				indexCount					= geometry.PositionIndices.size() - indexOffset;
	if_fail_fe(geometry.TextureCoords	.append({&geometry.TextureCoords[vertexOffset], vertexCount}));
	if_fail_fe(geometry.Positions		.append({&geometry.Positions	[vertexOffset], vertexCount}));
	if_fail_fe(geometry.Normals		.append({&geometry.Normals		[normalOffset], normalCount}));
	for(::llc::u2_t iIndex = 0; iIndex < indexCount; ++iIndex)
		if_fail_fe(geometry.PositionIndices.push_back(geometry.PositionIndices[indexOffset + iIndex] + vertexCount));
	geometry.Positions	.for_each([](::llc::n3f2_t & coord){ coord.z *= -1; coord.y *= -1; return 0; }, vertexOffset + vertexCount);
	geometry.Normals	.for_each([](::llc::n3f2_t & coord){ coord.z *= -1; coord.y *= -1; return 0; }, normalOffset + normalCount);
	return 0;
}
llc::err_t   llc::geometryBuildRingSide	(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsRingSide & params) {
	cnst ::llc::u2_t				vertexOffset				= geometry.Positions.size();
	::llc::SParamsGrid			paramsGrid					= {{}, {params.Slices, 1}, params.Reverse};
	if_fail_fef(llc::geometryBuildGrid(geometry, paramsGrid), "params.Slices: %i", params.Slices);
	cnst ::llc::u2_t				vertexCount					= geometry.Positions.size() - vertexOffset;
	cnst double				sliceScale					= ::llc::math_2pi * params.Circumference;
	geometry.Positions.enumerate([sliceScale, params, &geometry](cnst ::llc::u2_t & index, cnst ::llc::n3f2_t & position) {
			cnst double				weight						= position.x * sliceScale;
			cnst ::llc::SSinCos		sinCos						= {sin(weight), -cos(weight)};
			cnst ::llc::n3f3_t			relativePosOuter			= {sinCos.Sin * params.Radius.Max, 0, sinCos.Cos * params.Radius.Max};
			cnst ::llc::n3f3_t			relativePosInner			= {sinCos.Sin * params.Radius.Min, 0, sinCos.Cos * params.Radius.Min};
			::llc::n3f2_t				& posOuter					= geometry.Positions[index];
			::llc::n3f2_t				& posInner					= geometry.Positions[index + params.Slices + 1];
			posInner				= params.Orientation.RotateVector((relativePosInner.f2() * -1.f) - params.Origin);
			posOuter				= params.Orientation.RotateVector((relativePosOuter.f2() * -1.f) - params.Origin);
			return 0; 
		}, vertexOffset, vertexOffset + (vertexCount >> 1)
	);
	return 0;
}
llc::err_t   llc::geometryBuildRingFlat	(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsRingSide & params) {
	if_fail_fe(llc::geometryBuildRingSide(geometry, params));
	::llc::SParamsRingSide		paramsSide					= params;
	paramsSide.Reverse		= true;
	if_fail_fe(llc::geometryBuildRingSide(geometry, paramsSide));
	return 0;
}
llc::err_t   llc::geometryBuildDisc(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsDisc & params) {
	::llc::SParamsCircle		paramsSide					= params;
	if_fail_fe(llc::geometryBuildCircleSide(geometry, params));
	paramsSide.Reverse		= true;
	if_fail_fe(llc::geometryBuildCircleSide(geometry, paramsSide));
	return 0;
}
llc::err_t   llc::geometryBuildRing		(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsTube & params) {
	::llc::SParamsRingSide		paramsSide					= {};
	paramsSide.Origin		= params.Origin;
	paramsSide.Slices		= params.CellCount.x;
	paramsSide.Radius		= params.RadiusYMin;
	paramsSide.Reverse		= !params.Reverse;	// looking down
	paramsSide.Circumference= params.Circumference;
	paramsSide.Orientation	= params.Orientation;
	if_fail_fe(llc::geometryBuildRingSide(geometry, paramsSide));
	{
		::llc::SParamsCylinderWall	paramsWall					= {};
		paramsWall.Origin		= params.Origin;
		paramsWall.CellCount	= params.CellCount;
		paramsWall.Radius		= {params.RadiusYMin.Max, params.RadiusYMax.Max};
		paramsWall.Circumference= params.Circumference;
		paramsWall.Height		= params.Height;
		paramsWall.Orientation	= params.Orientation;
		paramsWall.Reverse		= params.Reverse;
		if_fail_fe(llc::geometryBuildCylinderWall(geometry, paramsWall));
		////
		paramsWall.Radius		= {params.RadiusYMin.Min, params.RadiusYMax.Min};
		paramsWall.Reverse		= !paramsWall.Reverse;
		if_fail_fe(llc::geometryBuildCylinderWall(geometry, paramsWall));
	}
	//
	paramsSide.Origin.y		-= params.Height;
	paramsSide.Radius		= params.RadiusYMax;
	paramsSide.Reverse		= !paramsSide.Reverse;	// looking up
	if_fail_fe(llc::geometryBuildRingSide(geometry, paramsSide));
	return 0;
}
llc::err_t   llc::geometryBuildCylinder		(::llc::SGeometryBuffers & geometry, cnst ::llc::SParamsCylinderWall & params) {
	::llc::SParamsCircle		cap							= {};
	cap.Origin				= params.Origin;
	cap.Radius				= params.Radius.Min;
	cap.Reverse				= !params.Reverse;
	cap.Orientation			= params.Orientation;
	if_fail_fe(llc::geometryBuildCircleSide(geometry, cap));

	if_fail_fe(llc::geometryBuildCylinderWall(geometry, params));

	cap.Reverse				= !cap.Reverse;
	cap.Radius				= params.Radius.Max;
	cap.Origin.y			-= params.Height;
	if_fail_fe(llc::geometryBuildCircleSide(geometry, cap));
	return 0;
}
#endif

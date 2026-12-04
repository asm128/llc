// Copyright (c) 2011 Pablo Ariel Zorrilla Cepeda
//
// Permission is hereby granted, free of charge, to any person obtaining
// a copy of this software and associated documentation files (the "Software"),
// to deal in the Software without restriction, including without limitation the rights to use,
// copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software,
// and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
// INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
// IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
// WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
// OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// http://www.opensource.org/licenses/mit-license.php

#include "llc_ro_map.h"
#include "llc_ro_gnd.h"

#include "llc_view_stream.h"

::llc::err_t				llc::roGNDLoad					(SROGND & output, vcu0_t input) {
	::llc::view_stream<::llc::u0_c>	inputStream					= {input.begin(), input.size()};
	::llc::u0_t				magic[4]					= {};
	if_fail_fe(inputStream.read_pod(magic));
	if_true_fef('G' != magic[0] || 'R' != magic[1] || 'G' != magic[2] || 'N' != magic[3]
		, "Invalid GND signature: %02X %02X %02X %02X.", (::llc::u2_t)magic[0], (::llc::u2_t)magic[1], (::llc::u2_t)magic[2], (::llc::u2_t)magic[3]);
	if_fail_fe(inputStream.read_pod(output.Version));
	if_true_fef(1 != output.Version.Major || (5 != output.Version.Minor && 7 != output.Version.Minor)
		, "Unsupported GND version: %u.%u.", (::llc::u2_t)output.Version.Major, (::llc::u2_t)output.Version.Minor);
	if_fail_fe(inputStream.read_pod(output.Dimensions));
	if_fail_fe(inputStream.read_pod(output.TileScale));

	::llc::u2_t				textureCount					= 0;
	if_fail_fe(inputStream.read_pod(textureCount));
	if_fail_fe(inputStream.read_pod(output.TextureNameSize));
	if_true_fef(textureCount && 0 == output.TextureNameSize, "GND declares %" LLC_FMT_U2 " textures with zero-length names.", textureCount);
	if_true_fef(textureCount && output.TextureNameSize > inputStream.remaining() / textureCount
		, "GND texture names exceed the remaining input: %" LLC_FMT_U2 " x %" LLC_FMT_U2 " > %" LLC_FMT_U2 ".", textureCount, output.TextureNameSize, inputStream.remaining());
	if_fail_fe(output.TextureNames.resize(textureCount));
	for(::llc::u2_t iTexture = 0; iTexture < textureCount; ++iTexture) {
		if_fail_fe(output.TextureNames[iTexture].resize(output.TextureNameSize));
		if_fail_fe(inputStream.read_pod(::llc::view<::llc::sc_t>{output.TextureNames[iTexture].begin(), output.TextureNames[iTexture].size()}));
	}

	::llc::u2_t				lightmapCount					= 0;
	if_fail_fe(inputStream.read_pod(lightmapCount));
	if_fail_fe(inputStream.read_pod(output.LightmapDimensions));
	if_fail_fe(inputStream.read_pod(output.LightmapTiles));
	if_true_fef((lightmapCount && output.LightmapDimensions != ::llc::n2u2_t{8, 8})
		, "Unsupported GND lightmap dimensions: %" LLC_FMT_U2 " x %" LLC_FMT_U2 ".", output.LightmapDimensions.x, output.LightmapDimensions.y);
	if_true_fef(lightmapCount > inputStream.remaining() / szof(::llc::SROGNDLightmap)
		, "GND lightmap payload exceeds the remaining input: %" LLC_FMT_U2 " > %" LLC_FMT_U2 ".", lightmapCount, inputStream.remaining() / szof(::llc::SROGNDLightmap));
	if_fail_fe(output.Lightmaps.resize(lightmapCount));
	if_fail_fe(inputStream.read_pod(::llc::view<::llc::SROGNDLightmap>{output.Lightmaps.begin(), output.Lightmaps.size()}));

	::llc::u2_t				skinCount						= 0;
	if_fail_fe(inputStream.read_pod(skinCount));
	if_true_fef(skinCount > inputStream.remaining() / szof(::llc::SROGNDSkin)
		, "GND skin payload exceeds the remaining input: %" LLC_FMT_U2 " > %" LLC_FMT_U2 ".", skinCount, inputStream.remaining() / szof(::llc::SROGNDSkin));
	if_fail_fe(output.Skins.resize(skinCount));
	if_fail_fe(inputStream.read_pod(::llc::view<::llc::SROGNDSkin>{output.Skins.begin(), output.Skins.size()}));

	::llc::u3_c				tileCount64					= (::llc::u3_t)output.Dimensions.x * output.Dimensions.y;
	if_true_fef(tileCount64 > 0x3FFFFFFFU, "GND tile count exceeds LLC array capacity: %" LLC_FMT_U3 ".", tileCount64);
	::llc::u2_c				tileCount						= (::llc::u2_t)tileCount64;
	::llc::u2_c				tileByteCount					= 5 == output.Version.Minor ? 24U : 28U;
	if_true_fef(tileCount > inputStream.remaining() / tileByteCount
		, "GND tile payload exceeds the remaining input: %" LLC_FMT_U2 " > %" LLC_FMT_U2 ".", tileCount, inputStream.remaining() / tileByteCount);
	if_fail_fe(output.Tiles.resize(tileCount));
	for(::llc::u2_t iTile = 0; iTile < tileCount; ++iTile) {
		::llc::SROGNDTile		& tile						= output.Tiles[iTile];
		tile							= {};
		if_fail_fe(inputStream.read_pod(tile.Height));
		if(5 == output.Version.Minor) {
			::llc::s1_t			indicesAndFlags[4]			= {};
			if_fail_fe(inputStream.read_pod(indicesAndFlags));
			tile.SkinIndexTop				= indicesAndFlags[0];
			tile.SkinIndexRight				= indicesAndFlags[1];
			tile.SkinIndexFront				= indicesAndFlags[2];
			tile.Flags						= indicesAndFlags[3];
		}
		else {
			::llc::s2_t			indices[3]					= {};
			if_fail_fe(inputStream.read_pod(indices));
			tile.SkinIndexTop				= indices[0];
			tile.SkinIndexRight				= indices[1];
			tile.SkinIndexFront				= indices[2];
		}
	}

	if_true_fef(inputStream.CursorPosition > 0x7FFFFFFFU, "GND byte count exceeds the result range: %" LLC_FMT_U2 ".", inputStream.CursorPosition);
	return (::llc::err_t)inputStream.CursorPosition;
}

sttc ::llc::err_t gndGenerateFaceGeometryRight
	( ::llc::u2_t baseX
	, ::llc::u2_t baseZ
	, ::llc::f2_t tileScale
	, cnst ::llc::SROGNDTile & tile
	, cnst ::llc::SROGNDTile * tileRight
	, cnst ::llc::SROGNDSkin & skin
	, ::llc::SGeometryBuffers & generated
	, ::llc::STileMapping & mapping
	) {
	cnst ::llc::u2_t baseVertex = generated.Positions.size();
	cnst ::llc::n3f2_t vertices[] =
		{ {baseX + 0.0f, tile.Height[2] / tileScale, baseZ + 1.0f}
		, {baseX + 1.0f, tile.Height[3] / tileScale, baseZ + 1.0f}
		, {baseX + 0.0f, tileRight ? tileRight->Height[0] / tileScale : 0.0f, baseZ + 1.0f}
		, {baseX + 1.0f, tileRight ? tileRight->Height[1] / tileScale : 0.0f, baseZ + 1.0f}
		};
	cnst ::llc::n3f2_t normals[] =
		{ (vertices[1] - vertices[0]).Cross(vertices[2] - vertices[0]).Normalize()
		, (vertices[3] - vertices[1]).Cross(vertices[0] - vertices[1]).Normalize()
		, (vertices[0] - vertices[2]).Cross(vertices[3] - vertices[2]).Normalize()
		, (vertices[2] - vertices[3]).Cross(vertices[1] - vertices[3]).Normalize()
		};
	cnst ::llc::n2f2_t textureCoords[] = {{skin.U[0], skin.V[0]}, {skin.U[1], skin.V[1]}, {skin.U[2], skin.V[2]}, {skin.U[3], skin.V[3]}};
	cnst ::llc::u2_t indices[] = {baseVertex + 0, baseVertex + 1, baseVertex + 2, baseVertex + 1, baseVertex + 3, baseVertex + 2};
	if_fail_fe(generated.Positions.append(vertices));
	if_fail_fe(generated.Normals.append(normals));
	if_fail_fe(generated.TextureCoords.append(textureCoords));
	if_fail_fe(generated.PositionIndices.append(indices));
	mapping.VerticesRight[0] = (::llc::s2_t)baseVertex + 0;
	mapping.VerticesRight[1] = (::llc::s2_t)baseVertex + 1;
	mapping.VerticesRight[2] = (::llc::s2_t)baseVertex + 2;
	mapping.VerticesRight[3] = (::llc::s2_t)baseVertex + 3;
	rtrn 0;
}

sttc ::llc::err_t gndGenerateFaceGeometryFront
	( ::llc::u2_t baseX
	, ::llc::u2_t baseZ
	, ::llc::f2_t tileScale
	, cnst ::llc::SROGNDTile & tile
	, cnst ::llc::SROGNDTile * tileFront
	, cnst ::llc::SROGNDSkin & skin
	, ::llc::SGeometryBuffers & generated
	, ::llc::STileMapping & mapping
	) {
	cnst ::llc::u2_t baseVertex = generated.Positions.size();
	cnst ::llc::n3f2_t vertices[] =
		{ {baseX + 1.0f, tile.Height[3] / tileScale, baseZ + 1.0f}
		, {baseX + 1.0f, tile.Height[1] / tileScale, baseZ + 0.0f}
		, {baseX + 1.0f, tileFront ? tileFront->Height[2] / tileScale : 0.0f, baseZ + 1.0f}
		, {baseX + 1.0f, tileFront ? tileFront->Height[0] / tileScale : 0.0f, baseZ + 0.0f}
		};
	cnst ::llc::n3f2_t normals[] =
		{ (vertices[1] - vertices[0]).Cross(vertices[2] - vertices[0]).Normalize()
		, (vertices[3] - vertices[1]).Cross(vertices[0] - vertices[1]).Normalize()
		, (vertices[0] - vertices[2]).Cross(vertices[3] - vertices[2]).Normalize()
		, (vertices[2] - vertices[3]).Cross(vertices[1] - vertices[3]).Normalize()
		};
	cnst ::llc::n2f2_t textureCoords[] = {{skin.U[0], skin.V[0]}, {skin.U[1], skin.V[1]}, {skin.U[2], skin.V[2]}, {skin.U[3], skin.V[3]}};
	cnst ::llc::u2_t indices[] = {baseVertex + 0, baseVertex + 1, baseVertex + 2, baseVertex + 1, baseVertex + 3, baseVertex + 2};
	if_fail_fe(generated.Positions.append(vertices));
	if_fail_fe(generated.Normals.append(normals));
	if_fail_fe(generated.TextureCoords.append(textureCoords));
	if_fail_fe(generated.PositionIndices.append(indices));
	mapping.VerticesFront[0] = (::llc::s2_t)baseVertex + 0;
	mapping.VerticesFront[1] = (::llc::s2_t)baseVertex + 1;
	mapping.VerticesFront[2] = (::llc::s2_t)baseVertex + 2;
	mapping.VerticesFront[3] = (::llc::s2_t)baseVertex + 3;
	rtrn 0;
}

sttc ::llc::err_t gndGenerateFaceGeometryTop
	( ::llc::u2_t baseX
	, ::llc::u2_t baseZ
	, ::llc::f2_t tileScale
	, cnst ::llc::SROGNDTile & tile
	, cnst ::llc::SROGNDSkin & skin
	, ::llc::SGeometryBuffers & generated
	, ::llc::STileMapping & mapping
	) {
	cnst ::llc::u2_t baseVertex = generated.Positions.size();
	cnst ::llc::n3f2_t vertices[] =
		{ {baseX + 0.0f, tile.Height[0] / tileScale, baseZ + 0.0f}
		, {baseX + 1.0f, tile.Height[1] / tileScale, baseZ + 0.0f}
		, {baseX + 0.0f, tile.Height[2] / tileScale, baseZ + 1.0f}
		, {baseX + 1.0f, tile.Height[3] / tileScale, baseZ + 1.0f}
		};
	cnst ::llc::n3f2_t normals[] =
		{ (vertices[1] - vertices[0]).Cross(vertices[2] - vertices[0]).Normalize()
		, (vertices[3] - vertices[1]).Cross(vertices[0] - vertices[1]).Normalize()
		, (vertices[0] - vertices[2]).Cross(vertices[3] - vertices[2]).Normalize()
		, (vertices[2] - vertices[3]).Cross(vertices[1] - vertices[3]).Normalize()
		};
	cnst ::llc::n2f2_t textureCoords[] = {{skin.U[0], skin.V[0]}, {skin.U[1], skin.V[1]}, {skin.U[2], skin.V[2]}, {skin.U[3], skin.V[3]}};
	cnst ::llc::u2_t indices[] = {baseVertex + 0, baseVertex + 1, baseVertex + 2, baseVertex + 1, baseVertex + 3, baseVertex + 2};
	if_fail_fe(generated.Positions.append(vertices));
	if_fail_fe(generated.Normals.append(normals));
	if_fail_fe(generated.TextureCoords.append(textureCoords));
	if_fail_fe(generated.PositionIndices.append(indices));
	mapping.VerticesTop[0] = (::llc::s2_t)baseVertex + 0;
	mapping.VerticesTop[1] = (::llc::s2_t)baseVertex + 1;
	mapping.VerticesTop[2] = (::llc::s2_t)baseVertex + 2;
	mapping.VerticesTop[3] = (::llc::s2_t)baseVertex + 3;
	rtrn 0;
}

::llc::err_t llc::gndGenerateFaceGeometry
	( cnst SROGND & gnd
	, TILE_FACE_FACING requestedDirection
	, s2_t textureIndex
	, SGeometryBuffers & generated
	, grid<STileMapping> & outMapping
	) {
	if_true_fef(0 == gnd.TileScale, "%s", "GND tile scale cannot be zero.");
	if_true_fef(gnd.Tiles.size() != gnd.Dimensions.Area(), "Tile count:%u. Dimensions:%ux%u.", gnd.Tiles.size(), gnd.Dimensions.x, gnd.Dimensions.y);
	if_true_fef(outMapping.metrics() != gnd.Dimensions, "Mapping dimensions:%ux%u. GND dimensions:%ux%u.", outMapping.metrics().x, outMapping.metrics().y, gnd.Dimensions.x, gnd.Dimensions.y);
	if_true_fef(textureIndex < -1 || textureIndex >= (s2_t)gnd.TextureNames.size(), "Texture index:%i. Texture count:%u.", textureIndex, gnd.TextureNames.size());
	cnst u2_t textureCount = gnd.TextureNames.size();
	rtrn gnd.Tiles.enumerate([&](u2_t iTile, cnst SROGNDTile & tile) -> err_t {
		cnst u2_t x = iTile % gnd.Dimensions.x;
		cnst u2_t y = iTile / gnd.Dimensions.x;
		cnst SROGNDTile * tileFront = x + 1 < gnd.Dimensions.x ? &gnd.Tiles[iTile + 1] : 0;
		cnst SROGNDTile * tileRight = y + 1 < gnd.Dimensions.y ? &gnd.Tiles[iTile + gnd.Dimensions.x] : 0;
		TILE_FACE_FACING direction = requestedDirection;
		if(direction == TILE_FACE_FACING_FRONT && tileFront && (tileFront->Height[0] > tile.Height[1] || tileFront->Height[2] > tile.Height[3])) direction = TILE_FACE_FACING_BACK;
		if(direction == TILE_FACE_FACING_BACK  && tileFront && (tileFront->Height[0] < tile.Height[1] || tileFront->Height[2] < tile.Height[3])) direction = TILE_FACE_FACING_FRONT;
		if(direction == TILE_FACE_FACING_RIGHT && tileRight && (tileRight->Height[0] > tile.Height[2] || tileRight->Height[1] > tile.Height[3])) direction = TILE_FACE_FACING_LEFT;
		if(direction == TILE_FACE_FACING_LEFT  && tileRight && (tileRight->Height[0] < tile.Height[2] || tileRight->Height[1] < tile.Height[3])) direction = TILE_FACE_FACING_RIGHT;
		if(direction == TILE_FACE_FACING_FRONT && 0 == tileFront && (0 > tile.Height[1] || 0 > tile.Height[3])) direction = TILE_FACE_FACING_BACK;
		if(direction == TILE_FACE_FACING_BACK  && 0 == tileFront && (0 < tile.Height[1] || 0 < tile.Height[3])) direction = TILE_FACE_FACING_FRONT;
		if(direction == TILE_FACE_FACING_RIGHT && 0 == tileRight && (0 > tile.Height[2] || 0 > tile.Height[3])) direction = TILE_FACE_FACING_LEFT;
		if(direction == TILE_FACE_FACING_LEFT  && 0 == tileRight && (0 < tile.Height[2] || 0 < tile.Height[3])) direction = TILE_FACE_FACING_RIGHT;
		if(direction != requestedDirection)
			rtrn 0;

		s2_t skinIndex = -1;
		s2_t * subsetIndex = 0;
		switch(requestedDirection) {
		default: rtrn 0;
		case TILE_FACE_FACING_TOP  : skinIndex = tile.SkinIndexTop  ; subsetIndex = &outMapping[y][x].SubsetIndexTop  ; break;
		case TILE_FACE_FACING_FRONT:
		case TILE_FACE_FACING_BACK : skinIndex = tile.SkinIndexFront; subsetIndex = &outMapping[y][x].SubsetIndexFront; break;
		case TILE_FACE_FACING_RIGHT:
		case TILE_FACE_FACING_LEFT : skinIndex = tile.SkinIndexRight; subsetIndex = &outMapping[y][x].SubsetIndexRight; break;
		}
		if(skinIndex < 0 || skinIndex >= (s2_t)gnd.Skins.size())
			rtrn 0;
		cnst SROGNDSkin & skin = gnd.Skins[skinIndex];
		if(skin.TextureIndex < 0 || skin.TextureIndex >= (s1_t)textureCount || (textureIndex >= 0 && textureIndex != skin.TextureIndex))
			rtrn 0;
		if(subsetIndex && textureIndex >= 0)
			*subsetIndex = (::llc::s2_t)(textureCount * requestedDirection + textureIndex);
		switch(requestedDirection) {
		default: rtrn 0;
		case TILE_FACE_FACING_TOP  : rtrn ::gndGenerateFaceGeometryTop  (x, y, gnd.TileScale, tile, skin, generated, outMapping[y][x]);
		case TILE_FACE_FACING_FRONT:
		case TILE_FACE_FACING_BACK : rtrn ::gndGenerateFaceGeometryFront(x, y, gnd.TileScale, tile, tileFront, skin, generated, outMapping[y][x]);
		case TILE_FACE_FACING_RIGHT:
		case TILE_FACE_FACING_LEFT : rtrn ::gndGenerateFaceGeometryRight(x, y, gnd.TileScale, tile, tileRight, skin, generated, outMapping[y][x]);
		}
	});
}

::llc::err_t llc::blendGNDNormals(cnst SROGND & gnd, cnst grid<STileMapping> & tileMapping, view<SGeometryBuffers> modelNodes) {
	if(gnd.Dimensions.x < 2 || gnd.Dimensions.y < 2)
		rtrn 0;
	rtrn gnd.Tiles.enumerate([&](u2_t iTile, cnst SROGNDTile & tile0) -> err_t {
		cnst u2_t x = iTile % gnd.Dimensions.x;
		cnst u2_t y = iTile / gnd.Dimensions.x;
		if(x + 1 >= gnd.Dimensions.x || y + 1 >= gnd.Dimensions.y)
			rtrn 0;
		cnst SROGNDTile & tile1 = gnd.Tiles[iTile + 1];
		cnst SROGNDTile & tile2 = gnd.Tiles[iTile + gnd.Dimensions.x];
		cnst SROGNDTile & tile3 = gnd.Tiles[iTile + gnd.Dimensions.x + 1];
		cnst STileMapping & map0 = tileMapping[y][x];
		cnst STileMapping & map1 = tileMapping[y][x + 1];
		cnst STileMapping & map2 = tileMapping[y + 1][x];
		cnst STileMapping & map3 = tileMapping[y + 1][x + 1];
		cnst bool process0 = tile0.SkinIndexTop >= 0 && map0.SubsetIndexTop >= 0 && map0.VerticesTop[3] >= 0;
		cnst bool process1 = tile1.SkinIndexTop >= 0 && tile0.SkinIndexFront < 0 && map1.SubsetIndexTop >= 0 && map1.VerticesTop[2] >= 0;
		cnst bool process2 = tile2.SkinIndexTop >= 0 && tile0.SkinIndexRight < 0 && map2.SubsetIndexTop >= 0 && map2.VerticesTop[1] >= 0;
		cnst bool process3 = tile3.SkinIndexTop >= 0 && tile0.SkinIndexFront < 0 && tile0.SkinIndexRight < 0 && map3.SubsetIndexTop >= 0 && map3.VerticesTop[0] >= 0;
		cnst bool valid0 = process0 && map0.SubsetIndexTop < (s2_t)modelNodes.size() && map0.VerticesTop[3] < (s2_t)modelNodes[map0.SubsetIndexTop].Normals.size();
		cnst bool valid1 = process1 && map1.SubsetIndexTop < (s2_t)modelNodes.size() && map1.VerticesTop[2] < (s2_t)modelNodes[map1.SubsetIndexTop].Normals.size();
		cnst bool valid2 = process2 && map2.SubsetIndexTop < (s2_t)modelNodes.size() && map2.VerticesTop[1] < (s2_t)modelNodes[map2.SubsetIndexTop].Normals.size();
		cnst bool valid3 = process3 && map3.SubsetIndexTop < (s2_t)modelNodes.size() && map3.VerticesTop[0] < (s2_t)modelNodes[map3.SubsetIndexTop].Normals.size();
		n3f2_t normal = {};
		u2_t divisor = 0;
		if(valid0) { ++divisor; normal += modelNodes[map0.SubsetIndexTop].Normals[map0.VerticesTop[3]]; }
		if(valid1) { ++divisor; normal += modelNodes[map1.SubsetIndexTop].Normals[map1.VerticesTop[2]]; }
		if(valid2) { ++divisor; normal += modelNodes[map2.SubsetIndexTop].Normals[map2.VerticesTop[1]]; }
		if(valid3) { ++divisor; normal += modelNodes[map3.SubsetIndexTop].Normals[map3.VerticesTop[0]]; }
		if(0 == divisor)
			rtrn 0;
		(normal /= divisor).Normalize();
		if(valid0) modelNodes[map0.SubsetIndexTop].Normals[map0.VerticesTop[3]] = normal;
		if(valid1) modelNodes[map1.SubsetIndexTop].Normals[map1.VerticesTop[2]] = normal;
		if(valid2) modelNodes[map2.SubsetIndexTop].Normals[map2.VerticesTop[1]] = normal;
		if(valid3) modelNodes[map3.SubsetIndexTop].Normals[map3.VerticesTop[0]] = normal;
		rtrn 0;
	});
}

::llc::err_t llc::gndGenerateModel(cnst SROGND & gnd, SModelGND & model) {
	if_true_fef(gnd.Tiles.size() != gnd.Dimensions.Area(), "Tile count:%u. Dimensions:%ux%u.", gnd.Tiles.size(), gnd.Dimensions.x, gnd.Dimensions.y);
	if_fail_fe(model.TileMapping.resize(gnd.Dimensions));
	model.TileMapping.Texels.fill({});
	cnst u2_t textureCount = gnd.TextureNames.size();
	if_fail_fe(model.Nodes.resize(textureCount * TILE_FACE_FACING_COUNT));
	if_fail_fe(model.Nodes.for_each([](SGeometryBuffers & node) -> err_t { node = {}; rtrn 0; }));
	if(textureCount) {
		if_fail_fe(model.Nodes.enumerate([&](u2_t iNode, SGeometryBuffers & node) -> err_t {
			cnst TILE_FACE_FACING direction = (TILE_FACE_FACING)(iNode / textureCount);
			cnst s2_t textureIndex = (s2_t)(iNode % textureCount);
			rtrn gndGenerateFaceGeometry(gnd, direction, textureIndex, node, model.TileMapping.View);
		}));
	}
	rtrn blendGNDNormals(gnd, model.TileMapping.View, model.Nodes);
}

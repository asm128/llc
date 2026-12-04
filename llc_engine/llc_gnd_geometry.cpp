#include "llc_gnd_geometry.h"

sttc ::llc::err_t gndGenerateFaceGeometryRight
	( ::llc::u2_t baseX
	, ::llc::u2_t baseZ
	, ::llc::f2_t tileScale
	, cnst ::llc::SROGNDTile & tile
	, cnst ::llc::SROGNDTile * tileRight
	, cnst ::llc::SROGNDSkin & skin
	, ::llc::SGeometryBuffers & generated
	, ::llc::STileMappingGND & mapping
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
	, ::llc::STileMappingGND & mapping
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
	, ::llc::STileMappingGND & mapping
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
	, GND_FACE_FACING requestedDirection
	, s2_t textureIndex
	, SGeometryBuffers & generated
	, grid<STileMappingGND> & outMapping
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
		GND_FACE_FACING direction = requestedDirection;
		if(direction == GND_FACE_FACING_FRONT && tileFront && (tileFront->Height[0] > tile.Height[1] || tileFront->Height[2] > tile.Height[3])) direction = GND_FACE_FACING_BACK;
		if(direction == GND_FACE_FACING_BACK  && tileFront && (tileFront->Height[0] < tile.Height[1] || tileFront->Height[2] < tile.Height[3])) direction = GND_FACE_FACING_FRONT;
		if(direction == GND_FACE_FACING_RIGHT && tileRight && (tileRight->Height[0] > tile.Height[2] || tileRight->Height[1] > tile.Height[3])) direction = GND_FACE_FACING_LEFT;
		if(direction == GND_FACE_FACING_LEFT  && tileRight && (tileRight->Height[0] < tile.Height[2] || tileRight->Height[1] < tile.Height[3])) direction = GND_FACE_FACING_RIGHT;
		if(direction == GND_FACE_FACING_FRONT && 0 == tileFront && (0 > tile.Height[1] || 0 > tile.Height[3])) direction = GND_FACE_FACING_BACK;
		if(direction == GND_FACE_FACING_BACK  && 0 == tileFront && (0 < tile.Height[1] || 0 < tile.Height[3])) direction = GND_FACE_FACING_FRONT;
		if(direction == GND_FACE_FACING_RIGHT && 0 == tileRight && (0 > tile.Height[2] || 0 > tile.Height[3])) direction = GND_FACE_FACING_LEFT;
		if(direction == GND_FACE_FACING_LEFT  && 0 == tileRight && (0 < tile.Height[2] || 0 < tile.Height[3])) direction = GND_FACE_FACING_RIGHT;
		if(direction != requestedDirection)
			rtrn 0;

		s2_t skinIndex = -1;
		s2_t * subsetIndex = 0;
		switch(requestedDirection) {
		default: rtrn 0;
		case GND_FACE_FACING_TOP  : skinIndex = tile.SkinIndexTop  ; subsetIndex = &outMapping[y][x].SubsetIndexTop  ; break;
		case GND_FACE_FACING_FRONT:
		case GND_FACE_FACING_BACK : skinIndex = tile.SkinIndexFront; subsetIndex = &outMapping[y][x].SubsetIndexFront; break;
		case GND_FACE_FACING_RIGHT:
		case GND_FACE_FACING_LEFT : skinIndex = tile.SkinIndexRight; subsetIndex = &outMapping[y][x].SubsetIndexRight; break;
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
		case GND_FACE_FACING_TOP  : rtrn ::gndGenerateFaceGeometryTop  (x, y, gnd.TileScale, tile, skin, generated, outMapping[y][x]);
		case GND_FACE_FACING_FRONT:
		case GND_FACE_FACING_BACK : rtrn ::gndGenerateFaceGeometryFront(x, y, gnd.TileScale, tile, tileFront, skin, generated, outMapping[y][x]);
		case GND_FACE_FACING_RIGHT:
		case GND_FACE_FACING_LEFT : rtrn ::gndGenerateFaceGeometryRight(x, y, gnd.TileScale, tile, tileRight, skin, generated, outMapping[y][x]);
		}
	});
}

::llc::err_t llc::blendGNDNormals(cnst SROGND & gnd, cnst grid<STileMappingGND> & tileMapping, view<SGeometryBuffers> modelNodes) {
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
		cnst STileMappingGND & map0 = tileMapping[y][x];
		cnst STileMappingGND & map1 = tileMapping[y][x + 1];
		cnst STileMappingGND & map2 = tileMapping[y + 1][x];
		cnst STileMappingGND & map3 = tileMapping[y + 1][x + 1];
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

::llc::err_t llc::gndGenerateModel(cnst SROGND & gnd, SModelGeometryGND & model) {
	if_true_fef(gnd.Tiles.size() != gnd.Dimensions.Area(), "Tile count:%u. Dimensions:%ux%u.", gnd.Tiles.size(), gnd.Dimensions.x, gnd.Dimensions.y);
	if_fail_fe(model.TileMapping.resize(gnd.Dimensions));
	model.TileMapping.Texels.fill({});
	cnst u2_t textureCount = gnd.TextureNames.size();
	if_fail_fe(model.Nodes.resize(textureCount * GND_FACE_FACING_COUNT));
	if_fail_fe(model.Nodes.for_each([](SGeometryBuffers & node) -> err_t { node = {}; rtrn 0; }));
	if(textureCount) {
		if_fail_fe(model.Nodes.enumerate([&](u2_t iNode, SGeometryBuffers & node) -> err_t {
			cnst GND_FACE_FACING direction = (GND_FACE_FACING)(iNode / textureCount);
			cnst s2_t textureIndex = (s2_t)(iNode % textureCount);
			rtrn gndGenerateFaceGeometry(gnd, direction, textureIndex, node, model.TileMapping.View);
		}));
	}
	rtrn blendGNDNormals(gnd, model.TileMapping.View, model.Nodes);
}

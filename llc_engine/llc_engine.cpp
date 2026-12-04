#include "llc_engine.h"
#include "llc_voxel.h"
#include "llc_ascii_color.h"
#include "llc_geometry_lh.h"
#include "llc_engine_shader.h"
#include "llc_stl.h"
#include "llc_file.h"
#include "llc_path.h"
#include "llc_json.h"
#include "llc_stdstring.h"

#define llc_model_info_printf(...) // info_printf

// Same tokenization and numeric facilities as the retained OBJ reader.
tplt<tpnm TCallback>
sttc llc::err_t modelLines(llc::vcst_t text, const TCallback & callback) {
	llc::aobj<llc::vcst_t> lines, words, fields, parts;
	if_fail_fe(llc::split(text, '\n', lines));
	rtrn lines.for_each([&](llc::vcst_t line) -> llc::err_t {
		llc::trim(line);
		if(!line.size() || line[0] == '#') rtrn 0;
		if_fail_fe(llc::clear(words, fields));
		if_fail_fe(llc::split(line, ' ', words));
		if_fail_fe(words.for_each([&](llc::vcst_t word) -> llc::err_t {
			if_fail_fe(parts.clear());
			if_fail_fe(llc::split(word, '\t', parts));
			rtrn parts.for_each([&](llc::vcst_t part) -> llc::err_t {
				llc::trim(part);
				rtrn part.size() ? fields.push_back(part) : 0;
			});
		}));
		llc_model_info_printf("%.*s", LLC_VIEW_ARGS(line));
		rtrn fields.size() ? callback(fields) : 0;
	});
}

llc::err_t llc::SEngine::CreateEntityFromFile(vcst_t fileName) {
	if_true_fe(fileName.size() < 4);
	vcst_t suffix;
	if_fail_fe(fileName.slice(suffix, fileName.size() - 4));
	string extension = suffix;
	tolower(extension);
	if_true_fef(extension != ".stl" && extension != ".obj", "Unsupported model: %.*s", LLC_VIEW_ARGS(fileName));
	aobj<SGeometryBuffers> geometry;
	apod<bgra> colors;
	minmax<n3f2_t> bounds = {};
	auto triangleAdd = [&](const SSTLTriangle & triangle, bgra color) -> err_t {
		err_t group = colors.find(color);
		if(group < 0) {
			if_fail_fe(group = colors.push_back(color));
			if_fail_fe(geometry.push_back({}));
		}
		auto & mesh = geometry[group];
		const n3f2_t vertices[] = {triangle.Triangle.A, triangle.Triangle.C, triangle.Triangle.B};
		rtrn view<const n3f2_t>{vertices}.for_each([&](const n3f2_t & vertex) -> err_t {
			const n3f2_t position = {vertex.x, vertex.z, vertex.y};
			bounds.Min.x = min(bounds.Min.x, position.x); bounds.Max.x = max(bounds.Max.x, position.x);
			bounds.Min.y = min(bounds.Min.y, position.y); bounds.Max.y = max(bounds.Max.y, position.y);
			bounds.Min.z = min(bounds.Min.z, position.z); bounds.Max.z = max(bounds.Max.z, position.z);
			if_fail_fe(mesh.PositionIndices.push_back(mesh.Positions.size()));
			if_fail_fe(mesh.Positions.push_back(position));
			if_fail_fe(mesh.Normals.push_back({triangle.Normal.x, triangle.Normal.z, triangle.Normal.y}));
			rtrn mesh.TextureCoords.push_back({});
		});
	};
	if(extension == ".stl") {
		SSTLFile file;
		if_fail_fe(stlFileLoad(fileName, file));
		if_fail_fe(file.Triangles.for_each([&](const SSTLTriangle & triangle) { rtrn triangleAdd(triangle, bgra{0xFFC0C0C0}); }));
	}
	else {
		string raw;
		if_fail_fe(fileToMemory(fileName, raw));
		lmpod<vcst_t, bgra> materials;
		SJSONReader reader;
        SJSONParseOptions numberOptions = JSON_PARSE_LLC;
        numberOptions.Clear(JSON_PARSE_OPTION_BUILD_TREE);
		auto decimal = [&](vcst_t text, f2_t & value) -> err_t {
			if_fail_fe(reader.Reset());
			if_fail_fe(jsonParse(reader, text, numberOptions));
			rtrn jsonObjectGetDecimal(reader, 0, value);
		};
		auto vectorRead = [&](const aobj<vcst_t> & fields, n3f2_t & value) -> err_t {
			if_true_fe(fields.size() < 4);
			if_fail_fe(decimal(fields[1], value.x));
			if_fail_fe(decimal(fields[2], value.y));
			rtrn decimal(fields[3], value.z);
		};
		if_fail_fe(::modelLines(raw, [&](const aobj<vcst_t> & fields) -> err_t {
			if(fields[0] != "mtllib") rtrn 0;
			if_true_fe(fields.size() != 2);
			vcst_t folder; string materialPath, materialText;
			if_fail_fe(pathDirectory(fileName, folder));
			if_fail_fe(pathNameCompose(folder, fields[1], materialPath));
			if_fail_fe(fileToMemory(materialPath, materialText));
			err_t current = -1;
			rtrn ::modelLines(materialText, [&](const aobj<vcst_t> & values) -> err_t {
				if(values[0] == "newmtl") {
					if_true_fe(values.size() != 2);
					if_fail_fe(current = materials.push_back(label(values[1]), bgra{0xFFC0C0C0}));
				}
				else if(values[0] == "Kd") {
					if_fail_fe(current);
					n3f2_t color;
					if_fail_fe(vectorRead(values, color));
					materials.Values[current] = rgbaf{color.x, color.y, color.z, 1};
				}
				rtrn 0;
			});
		}));
		an3f2_t positions;
		bgra color = {0xFFC0C0C0};
		if_fail_fe(::modelLines(raw, [&](const aobj<vcst_t> & fields) -> err_t {
			if(fields[0] == "usemtl") {
				if_true_fe(fields.size() != 2);
				const err_t material = materials.Keys.find(fields[1]);
				if_fail_fe(material);
				color = materials.Values[material];
			}
			else if(fields[0] == "v") {
				n3f2_t position;
				if_fail_fe(vectorRead(fields, position));
				rtrn positions.push_back(position);
			}
			else if(fields[0] == "f") {
				if_true_fef(fields.size() != 4, "%s", "Only triangular OBJ faces are supported.");
				SSTLTriangle triangle;
				view<n3f2_t> vertices = {&triangle.Triangle.A, 3};
				if_fail_fe(vertices.enumerate([&](u2_t axis, n3f2_t & vertex) -> err_t {
					u2_t index;
					if_fail_fe(reader.Reset());
					if_fail_fe(jsonParse(reader, fields[1 + axis], numberOptions));
					if_fail_fe(jsonObjectGetInteger(reader, 0, index));
					if_true_fe(!index || index > positions.size());
					vertex = positions[index - 1];
					rtrn 0;
				}));
				triangle.Normal = (triangle.Triangle.B - triangle.Triangle.A).Cross(triangle.Triangle.C - triangle.Triangle.A);
				triangle.Normal.Normalize();
				rtrn triangleAdd(triangle, color);
			}
			rtrn 0;
		}));
	}
	if_true_fe(!geometry.size());
	const n3f2_t center = (bounds.Min + bounds.Max) * .5;
	const n3f2_t halfSizes = (bounds.Max - bounds.Min) * .5;
	err_t root;
	if_fail_fe(root = Entities.Create());
	Entities.Names[root] = label(fileName);
	lmpod<u2_t, u2_t> meshes;
	if_fail_fe(geometry.enumerate([&](u2_t group, SGeometryBuffers & mesh) -> err_t {
		if_fail_fe(mesh.Positions.for_each([&](n3f2_t & position) -> err_t { position -= center; rtrn 0; }));
		err_t entity;
		if_fail_fe(entity = CreateEntityFromGeometry(Entities.Names[root], halfSizes, true, group, meshes,
			[&](SGeometryBuffers & target) -> err_t {
				if_fail_fe(target.Positions.append(mesh.Positions));
				if_fail_fe(target.Normals.append(mesh.Normals));
				if_fail_fe(target.TextureCoords.append(mesh.TextureCoords));
				rtrn target.PositionIndices.append(mesh.PositionIndices);
			}));
		if_fail_fe(SetParent(entity, root));
		if_fail_fe(SetPhysicsActive(entity, false));
		if_fail_fe(SetColorDiffuse(entity, colors[group]));
		auto & skin = *Scene->Graphics->Skins[Scene->RenderNodes[GetRenderNode(entity)].Skin];
		auto & surface = *Scene->Graphics->Surfaces[skin.Textures[0]];
		g8bgra pixels = {(bgra*)surface.Data.begin(), surface.Desc.Dimensions.u2()};
		rtrn pixels.fill(colors[group]);
	}));
	rtrn root;
}



::llc::err_t			llc::updateEntityTransforms			
	( ::llc::u2_t								iEntity
	, const ::llc::SEntity			& entity
	, const ::llc::SVirtualEntityManager	& managedEntities	
	, ::llc::SRigidBodyIntegrator			& integrator		
	, ::llc::SRenderNodeManager				& renderNodes
	)
{
	const ::llc::pau2_t			& children				= managedEntities.Children[iEntity];
	if(-1 != entity.RenderNode) {
		::llc::SRenderNodeConstants	& transforms			= renderNodes.Transforms[entity.RenderNode];
		::llc::m4f2_t				& worldTransform		= transforms.Model;
		if(-1 == entity.RigidBody)
			worldTransform			= ::llc::m4f2_t::GetIdentity();
		else {
			integrator.GetTransform(entity.RigidBody, worldTransform);
		}

		if(-1 != entity.Parent) {
			const ::llc::SEntity	& entityParent			= managedEntities.Entities[entity.Parent];
			if(-1 != entityParent.RenderNode)
				worldTransform			= worldTransform * renderNodes.Transforms[entityParent.RenderNode].Model;
			else if(-1 != entityParent.RigidBody) {
				worldTransform			= worldTransform * integrator.TransformsLocal[entityParent.RigidBody];
			}
		}

		transforms.ModelInverse				= worldTransform.GetInverse();
		transforms.ModelInverseTranspose	= transforms.ModelInverse.GetTranspose();
	}
	else if(-1 != entity.RigidBody) {
		::llc::m4f2_t							& worldTransform				= integrator.TransformsLocal[entity.RigidBody];
		integrator.GetTransform(entity.RigidBody, worldTransform);
		if(-1 != entity.Parent) {
			const ::llc::SEntity				& entityParent					= managedEntities.Entities[entity.Parent];
			if(-1 != entityParent.RenderNode)
				worldTransform						= worldTransform * renderNodes.Transforms[entityParent.RenderNode].Model;
			else if(-1 != entityParent.RigidBody) {
				worldTransform						= worldTransform * integrator.TransformsLocal[entityParent.RigidBody];
			}
		}
	}
	if(children) {
		for(::llc::u2_t iChild = 0; iChild < children->size(); ++iChild) {
			const ::llc::u2_t								iChildEntity					= (*children)[iChild];
			::llc::updateEntityTransforms(iChildEntity, managedEntities.Entities[iChildEntity], managedEntities, integrator, renderNodes);
		}
	}

	return 0;
}

::llc::err_t			llc::SEngine::CreateLight(::llc::LIGHT_TYPE type) {
	int32_t							iEntity				= this->Entities.Create();
	::llc::SEntity			& entity			= Entities[iEntity];
	entity.RenderNode			= Scene->RenderNodes.Create();

	::llc::u1_t						indexLight			= (::llc::u1_t)-1;
	switch(type) {
	case ::llc::LIGHT_TYPE_Directional	: indexLight = (::llc::u1_t)Scene->RenderNodes.LightsDirectional	.push_back({}); break;
	case ::llc::LIGHT_TYPE_Point		: indexLight = (::llc::u1_t)Scene->RenderNodes.LightsPoint			.push_back({}); break;
	case ::llc::LIGHT_TYPE_Spot			: indexLight = (::llc::u1_t)Scene->RenderNodes.LightsSpot			.push_back({}); break;
	default:
		error_printf("Invalid light type: %i", (int)type);
		return -1;
	}
	Scene->RenderNodes.Lights		[entity.RenderNode]->push_back({type, indexLight});
	Scene->RenderNodes.Transforms	[entity.RenderNode] = {};
	return iEntity;
}

::llc::err_t			llc::SEngine::CreateCamera() {
	int32_t						iEntity						= this->Entities.Create();
	::llc::SEntity				& entity					= Entities[iEntity];
	entity.RenderNode		= Scene->RenderNodes.Create();
	entity.RigidBody		= this->Integrator.Create();

	::llc::SCamera				camera;
	camera.Front			= {1, 0, 0};
	camera.Up				= {0, 1, 0};
	camera.Right			= {0, 0, 1};
	camera.Angle			= .25 * ::llc::math_pi;

	Scene->RenderNodes.Cameras		[entity.RenderNode]->push_back(camera);
	Scene->RenderNodes.Transforms	[entity.RenderNode]		= {};

	int32_t						iSphere;
	if_fail_fe(iSphere = CreateSphere({}, "Camera reference"));
	if_fail_fe(Entities.SetParent(iSphere, iEntity));
	return iEntity;
}

::llc::err_t			llc::SEngine::CreateBox			(const ::llc::SParamsBox & params, ::llc::vcst_t entityName)	{
	return CreateEntityFromGeometry(entityName, params.HalfSizes, true, params, ParamsBox
		, [params](::llc::SGeometryBuffers & geometry) { 
			return ::llc::geometryBuildBox(geometry, params); 
		});
}

::llc::err_t			llc::SEngine::CreateCylinder		(const ::llc::SParamsCylinderWall & params, ::llc::vcst_t entityName)	{
	const float					radius							= ::llc::max(params.Radius.Min, params.Radius.Max);
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, params.Height * .5f, radius}, true, params, ParamsCylinder
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildCylinder(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateSphere		(const ::llc::SParamsSphere & params, ::llc::vcst_t entityName)	{ 
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{params.Radius, params.Radius, params.Radius}, true, params, ParamsSphere
		, [params](::llc::SGeometryBuffers & geometry) { 
			return ::llc::geometryBuildSphere(geometry, params); 
		});
}

::llc::err_t			llc::SEngine::CreateGrid		(const ::llc::SParamsGrid & params, ::llc::vcst_t entityName)	{ 
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{params.Size.x * .5f, 0, params.Size.y * .5f}, true, params, ParamsGrid
		, [params](::llc::SGeometryBuffers & geometry) {
			if_fail_fe(llc::geometryBuildGrid(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateHelixHalf	(const ::llc::SParamsHelix & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= ::llc::max(params.Radius.Min, params.Radius.Max);
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, params.Length * .5f, radius}, true, params, ParamsHelix
		, [params](::llc::SGeometryBuffers & geometry) {
			if_fail_fe(llc::geometryBuildHelixHalf(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateHelix		(const ::llc::SParamsHelix & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= ::llc::max(params.Radius.Min, params.Radius.Max);
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, params.Length * .5f, radius}, true, params, ParamsHelix
		, [params](::llc::SGeometryBuffers & geometry) {
			if_fail_fe(llc::geometryBuildHelix(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateFigure0		(const ::llc::SParamsHelix & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= ::llc::max(params.Radius.Min, params.Radius.Max);
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, params.Length * .5f, radius}, true, params, ParamsHelix
		, [params](::llc::SGeometryBuffers & geometry) {
			if_fail_fe(llc::geometryBuildHelix(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateCylinderWall(const ::llc::SParamsCylinderWall & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= ::llc::max(params.Radius.Min, params.Radius.Max);
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, params.Height * .5f, radius}, true, params, ParamsCylinderWall
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildCylinderWall(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateCircleSide		(const ::llc::SParamsCircle & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= params.Radius;
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, 0, radius}, true, params, ParamsCircleSide
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildCircleSide(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateDisc		(const ::llc::SParamsDisc & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= params.Radius;
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, 0, radius}, true, params, ParamsDisc
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildDisc(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateRingSide	(const ::llc::SParamsRingSide & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= params.Radius.Max;
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, radius, radius}, true, params, ParamsRingSide
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildRingSide(geometry, params));
			return 0;
		});
}
::llc::err_t			llc::SEngine::CreateRingFlat	(const ::llc::SParamsRingSide & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= params.Radius.Max;
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, radius, radius}, true, params, ParamsRingFlat
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildRingFlat(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateTube		(const ::llc::SParamsTube & params, ::llc::vcst_t entityName)	{ 
	const float					radius							= ::llc::max(params.RadiusYMax.Max, params.RadiusYMin.Max);
	return CreateEntityFromGeometry(entityName, ::llc::n3f2_t{radius, radius, radius}, true, params, ParamsTube
		, [params](::llc::SGeometryBuffers & geometry) { 
			if_fail_fe(llc::geometryBuildRing(geometry, params));
			return 0;
		});
}

::llc::err_t			llc::SEngine::CreateImageFromFile(const ::llc::vcst_t & fileFolder, const ::llc::vcst_t & fileName) {
	sc_t						filePath	[2048]				= {};
	if_fail_fe(sprintf_s(filePath, "%.*s/%.*s", (int)fileFolder.size(), fileFolder.begin(), (int)fileName.size(), fileName.begin()));
	int32_t						index							= Images.Keys.find(filePath);
	if(index != -1)
		return Images.Values[index];

	index					= Scene->Graphics->Surfaces.Create(::llc::label(filePath));
	::llc::pobj<::llc::SSurface>	& surface					= Scene->Graphics->Surfaces[index];
	if_fail_fe(llc::pngFileLoad(PNGCache, filePath, surface->Data));
	surface->Desc.Dimensions	= PNGCache.Header.Size.u1();
	surface->Desc.BitDepth		= PNGCache.Header.BitDepth;
	surface->Desc.ColorType		= PNGCache.Header.ColorType;
	return index; 
}

//
//	int32_t						iEntity					= CreateBox();
//	::llc::SEntity		& entity				= Entities[iEntity];
//	::llc::SRenderNode			& renderNode			= Scene->RenderNodes[entity.RenderNode];
//
//	::llc::u2_t					iMesh					= renderNode.Mesh;
//	::llc::pobj<::llc::SGeometryMesh>	& mesh			= Scene->Graphics->Meshes[iMesh];
//	Scene->Graphics->Skins[renderNode.Skin]->Material.Color.Diffuse.a = .25f;
//	mesh->GeometrySlices.resize(6);	// one per face
//
//	::llc::u2_t					offsetIndex				= 0;
//	for(::llc::u2_t iFace = 0; iFace < 6; ++iFace) {
//		::llc::u2_t					iSkin					= (::llc::u2_t)Scene->Graphics->Skins.Create();
//		::llc::pobj<::llc::SSkin>	& skin					= Scene->Graphics->Skins.Elements[iSkin];
//
//		::llc::u2_t					iSurface				= (::llc::u2_t)Scene->Graphics->Surfaces.Create();
//		::llc::pobj<::llc::SSurface>& surface				= Scene->Graphics->Surfaces[iSurface];
//		surface->Desc.ColorType				= ::llc::COLOR_TYPE_BGRA;
//		surface->Desc.MethodCompression		= 0;
//		surface->Desc.MethodFilter			= 0;
//		surface->Desc.MethodInterlace		= 0;
//		surface->Desc.Dimensions			= {1, 1};
//		surface->Data.resize(1 * sizeof(::llc::bgra));
//		*(::llc::bgra*)&surface->Data[0]	= ::llc::rgba{::llc::VOXEL_PALETTE[iFace]};
//		skin->Textures.push_back(iSurface);
//
//		skin->Material.Color.Ambient		= ::llc::bgra(::llc::ASCII_PALETTE[1 + iFace]);
//		skin->Material.Color.Diffuse		= ::llc::bgra(::llc::ASCII_PALETTE[1 + iFace]);
//		skin->Material.Color.Specular		= ::llc::WHITE;
//		skin->Material.SpecularPower		= 0.5f;
//
//		skin->Material.Color.Ambient		*= .1f;
//
//		::llc::SGeometrySlice		& slice					= mesh->GeometrySlices[iFace];
//		slice.Slice				= {offsetIndex, 6};
//		offsetIndex				+= slice.Slice.Count;
//
//		int32_t						iFaceEntity				= Entities.Create();
//		::llc::u2_t					iFaceRenderNode			= Scene->RenderNodes.Create();
//		::llc::SEntity		& faceEntity			= Entities[iFaceEntity];
//		::llc::SRenderNode			& faceRenderNode		= Scene->RenderNodes.RenderNodes[iFaceRenderNode];
//
//		faceRenderNode.Mesh		= iMesh;
//		faceRenderNode.Slice	= iFace;
//		faceRenderNode.Skin		= iSkin;
//		Scene->Graphics->Shaders[faceRenderNode.Shader = Scene->Graphics->Shaders.push_back({})].create(::llc::psSolid);
//		Scene->Graphics->Shaders.Names[faceRenderNode.Shader] = "psSolid";
//
//		//faceEntity.RigidBody				= Integrator.Create();
//		faceEntity.Parent					= iEntity;
//		faceEntity.RenderNode				= iFaceRenderNode;
//		this->Entities.Names	[iFaceEntity]	= ::llc::get_value_label((VOXEL_FACE)iFace);
//
//		this->Entities.Children[iEntity]->push_back(iFaceEntity);
//	}
//
//	return iEntity;
//}

#include "llc_component_scene.h"
#include "llc_file.h"
#include "llc_stdstring.h"
#include "llc_json.h"
#include "llc_label.h"
#include "llc_string_compose.h"


#define llc_scene_info_printf(...) // info_printf

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();
LLC_USING_N2();
LLC_USING_N3();

sttc	llc::err_t 		createFromSTL			(::llc::SComponentScene & scene, ::llc::SSTLFile & stlFile, ::llc::vcst_t componentName)  {
	::llc::SNodeRenderer						& renderer				= scene.Renderer;
	s2_t										indexNewNode			= renderer.Nodes.push_back(componentName, {});
	::llc::SComponentRenderNode							& newNode				= renderer.Nodes[indexNewNode];

	::llc::SNodeRenderer::TVertexBuffer			& bufferVertices		= renderer.Vertices			[newNode.Vertices		= renderer.Vertices			.push_back(componentName, {})];
	::llc::SNodeRenderer::TNormalBuffer			& bufferNormals			= renderer.Normals			[newNode.Normals		= renderer.Normals			.push_back(componentName, {})];
	::llc::SNodeRenderer::TVertexColorBuffer	& bufferVertexColors	= renderer.VertexColors		[newNode.VertexColor	= renderer.VertexColors		.push_back(componentName, {})];
	::llc::SMaterial							& material				= renderer.Materials		[newNode.Material		= renderer.Materials		.push_back(componentName, {})];
	::llc::SRenderNodeTransform					& transform				= renderer.Transforms		[newNode.Transform		= renderer.Transforms		.push_back(componentName, {})];
	::llc::SBodyVolumeOld						& boundingVolume		= renderer.BoundingVolumes	[newNode.BoundingVolume	= renderer.BoundingVolumes	.push_back(componentName, {})];

	transform.SetIdentity();

	material.Ambient						= ::llc::DARKGRAY * .5	;
	material.Diffuse						= ::llc::WHITE			;
	material.Specular						= ::llc::GRAY			;
	material.Emissive						= ::llc::BLACK			;
	material.SpecularFactor					= 10.0f					;

	bufferVertices		.resize(stlFile.Triangles.size() * 3);
	bufferNormals		.resize(stlFile.Triangles.size());
	bufferVertexColors	.resize(stlFile.Triangles.size());
	newNode.PerFaceColor					= 1;
	newNode.PerFaceNormal					= 1;
	for(u2_t iTriangle = 0; iTriangle < stlFile.Triangles.size(); ++iTriangle) {
		cnst ::llc::SSTLTriangle					triangle				= stlFile.Triangles[iTriangle];
		bufferVertices		[iTriangle * 3 + 0]	= {triangle.Triangle.A.x, triangle.Triangle.A.z, triangle.Triangle.A.y};
		bufferVertices		[iTriangle * 3 + 2]	= {triangle.Triangle.B.x, triangle.Triangle.B.z, triangle.Triangle.B.y};
		bufferVertices		[iTriangle * 3 + 1]	= {triangle.Triangle.C.x, triangle.Triangle.C.z, triangle.Triangle.C.y};
		bufferNormals		[iTriangle]			= {triangle.Normal.x, triangle.Normal.z, triangle.Normal.y};
		bufferVertexColors	[iTriangle].FromBGR16(triangle.Attribute);
		boundingVolume.Limits.Min.x				= ::llc::min(triangle.Triangle.A.x, ::llc::min(triangle.Triangle.B.x, ::llc::min(triangle.Triangle.C.x, boundingVolume.Limits.Min.x)));
		boundingVolume.Limits.Min.y				= ::llc::min(triangle.Triangle.A.z, ::llc::min(triangle.Triangle.B.z, ::llc::min(triangle.Triangle.C.z, boundingVolume.Limits.Min.y)));
		boundingVolume.Limits.Min.z				= ::llc::min(triangle.Triangle.A.y, ::llc::min(triangle.Triangle.B.y, ::llc::min(triangle.Triangle.C.y, boundingVolume.Limits.Min.z)));
		boundingVolume.Limits.Max.x				= ::llc::max(triangle.Triangle.A.x, ::llc::max(triangle.Triangle.B.x, ::llc::max(triangle.Triangle.C.x, boundingVolume.Limits.Max.x)));
		boundingVolume.Limits.Max.y				= ::llc::max(triangle.Triangle.A.z, ::llc::max(triangle.Triangle.B.z, ::llc::max(triangle.Triangle.C.z, boundingVolume.Limits.Max.y)));
		boundingVolume.Limits.Max.z				= ::llc::max(triangle.Triangle.A.y, ::llc::max(triangle.Triangle.B.y, ::llc::max(triangle.Triangle.C.y, boundingVolume.Limits.Max.z)));
	}
	boundingVolume.Center					= boundingVolume.Limits.Min + (boundingVolume.Limits.Max - boundingVolume.Limits.Min) / 2.0;
	boundingVolume.Radius					= ::llc::max(boundingVolume.Limits.Min.Length(), boundingVolume.Limits.Max.Length()) / 2;
	boundingVolume.Type						= ::llc::BOUNDINGPRIMITIVE_TYPE_SPHERE;
	for(u2_t iVertex = 0; iVertex < bufferVertices.size(); ++iVertex)
		bufferVertices[iVertex]					-= boundingVolume.Center;

	::llc::SComponentData						newComponentGroup		= {};
	newComponentGroup.Parent			= -1;
	newComponentGroup.RenderNodes.push_back(indexNewNode);
	return scene.Components.push_back(componentName, newComponentGroup);
}

sttc	llc::err_t createFromMTL			(::llc::SComponentScene & scene, ::llc::vcst_t filename, ::llc::SKeyedArrayPOD<s1_t> & indices)  {
	::llc::string				rawMat					= {};
	::llc::fileToMemory(filename, rawMat);

	::llc::SJSONReader			numberReader			= {};
	::llc::aobj<::llc::vcst_t>	matFileLines			= {};
	::llc::split(::llc::vcst_t{rawMat}, '\n', matFileLines);

	s2_t						countMaterials			= 0;
	::llc::string				materialPath			= {};
	::llc::label				materialName			= {};
	::llc::SMaterial			newMaterial				= {};
	for(u2_t iLine = 0; iLine < matFileLines.size(); ++iLine) {
		::llc::vcst_t & line = matFileLines[iLine];
		::llc::trim(line);
		if(0 == line.size() || line[0] == '#')
			continue;
		llc_scene_info_printf("Line %u: '%.*s'.", iLine, LLC_VIEW_ARGS(line));

		::llc::aobj<::llc::vcst_t>	lineValues				= {};
		::llc::aobj<::llc::vcst_t> words;
        if_fail_fe(::llc::split(line, ' ', words));
        if_fail_fe(words.for_each([&](::llc::vcst_t word) { rtrn ::llc::split(word, '\t', lineValues); }));
		for(u2_t iValue = 0; iValue < lineValues.size(); ++iValue) {
			::llc::vcst_t						& value					= lineValues[iValue];
			::llc::trim(value);
			if(0 == value.size())
				lineValues.remove(iValue--);
		}

		cnst ::llc::vcst_t							command					= lineValues[0];
		if(command == "newmtl") {
				 if(countMaterials) {
					materialPath = filename;
					if_fail_fe(::llc::append_strings(materialPath, '/', materialName));
					if_fail_fe(indices.push_back(materialName, (s1_t)scene.Renderer.Materials.push_back(::llc::label(materialPath), newMaterial)));
				 }
				 materialName = lineValues[1];
				 ++countMaterials;
			 }
		else if(command == "Ka") {
			for(u2_t iAxis = 0; iAxis < 3; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, (&newMaterial.Ambient.r)[iAxis])); }
			llc_scene_info_printf("Material Ambient: [%f, %f, %f].", newMaterial.Ambient.r, newMaterial.Ambient.g, newMaterial.Ambient.b);
		}
		else if(command == "Kd") {
			for(u2_t iAxis = 0; iAxis < 3; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, (&newMaterial.Diffuse.r)[iAxis])); }
			llc_scene_info_printf("Material Diffuse: [%f, %f, %f].", newMaterial.Diffuse.r, newMaterial.Diffuse.g, newMaterial.Diffuse.b);
		}
		else if(command == "Ks") {
			for(u2_t iAxis = 0; iAxis < 3; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, (&newMaterial.Diffuse.r)[iAxis])); }
			llc_scene_info_printf("Material Diffuse: [%f, %f, %f].", newMaterial.Diffuse.r, newMaterial.Diffuse.g, newMaterial.Diffuse.b);
		}
		else if(command == "d") {
			{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, newMaterial.Transparency)); }
			llc_scene_info_printf("Material Transparency: %f.", newMaterial.Transparency);
		}
		else if(command == "Ns") {
			{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, newMaterial.Transparency)); }
			llc_scene_info_printf("Material Specular factor: %f.", newMaterial.SpecularFactor);
		}
		else if(command == "illum") { }
	}
	if(countMaterials) {
		materialPath = filename;
		if_fail_fe(::llc::append_strings(materialPath, '/', materialName));
		indices.push_back(::llc::label(materialName), (s1_t)scene.Renderer.Materials.push_back(::llc::label(::llc::vcst_t{materialPath}), newMaterial));
	}
	return 0;
}

sttc	llc::err_t createFromOBJ			(::llc::SComponentScene & scene, ::llc::vcst_t filename)  {
	::llc::apod<::llc::n3f2_t> positions;
	::llc::apod<::llc::SSTLTriangle> triangles;
	::llc::apod<::llc::bgra> colors;
	::llc::bgra color = {0xFFC0C0C0};

	::llc::string							rawObj					= {};
	if_fail_fef(llc::fileToMemory(filename, rawObj), "Failed to load OBJ file: %.*s.", LLC_VIEW_ARGS(filename));

	::llc::SKeyedArrayPOD<s1_t>				materialIndices			= {};

	::llc::SComponentData						newObject				= {};
	::llc::SComponentData						newGroup				= {};
	u2_t									countObjects			= 0;
	u2_t									countGroups				= 0;
	::llc::apod<s1_t>						objectIndices			= {};
	::llc::string							objectPath				= {};
	::llc::label								objectName				= {};
	::llc::label								groupName				= {};
	::llc::string							groupPath				= {};


	::llc::aobj<::llc::vcst_t>						objFileLines			= {};
	::llc::split(::llc::vcst_t{rawObj}, '\n', objFileLines);
	::llc::SJSONReader							numberReader			= {};
	llc_scene_info_printf("%s", "Preloading materials...");
	for(u2_t iLine = 0; iLine < objFileLines.size(); ++iLine) {
		::llc::vcst_t						& line					= objFileLines[iLine];
		::llc::trim(line);
		if(0 == line.size() || line[0] == '#')
			continue;
		llc_scene_info_printf("Line %u: '%.*s'.", iLine, LLC_VIEW_ARGS(line));
		::llc::aobj<::llc::vcst_t>	lineValues				= {};
		::llc::aobj<::llc::vcst_t> words;
        if_fail_fe(::llc::split(line, ' ', words));
        if_fail_fe(words.for_each([&](::llc::vcst_t word) { rtrn ::llc::split(word, '\t', lineValues); }));

		for(u2_t iValue = 0; iValue < lineValues.size(); ++iValue) {
			::llc::vcst_t						& value					= lineValues[iValue];
			::llc::trim(value);
			if(0 == value.size())
				lineValues.remove(iValue--);
		}
		cnst ::llc::vcst_t							command					= lineValues[0];
		if(command == "mtllib") {
			::llc::string					matFilename				= {};
			s2_t										pathStop				= ::llc::rfind('/', filename);
			if(pathStop == -1) {
				if_fail_fe(::llc::append_strings(matFilename, "./", lineValues[1]));
			}
			else {
				::llc::vcst_t						filepath				= {};
				if_fail_fe(filename.slice(filepath, 0, pathStop));
				if_fail_fe(::llc::append_strings(matFilename, filepath, '/', lineValues[1]));
			}
			if_fail_ef(::createFromMTL(scene, matFilename, materialIndices), "Failed to load material file '.*s'.", LLC_VIEW_ARGS(matFilename));
		}
	}

	llc_scene_info_printf("%s", "Loading geometries...");
	for(u2_t iLine = 0; iLine < objFileLines.size(); ++iLine) {
		::llc::vcst_t						& line					= objFileLines[iLine];
		::llc::trim(line);
		if(0 == line.size() || line[0] == '#')
			continue;
		llc_scene_info_printf("Line %u: '%.*s'.", iLine, LLC_VIEW_ARGS(line));

		::llc::aobj<::llc::vcst_t>	lineValues				= {};
		::llc::aobj<::llc::vcst_t> words;
        if_fail_fe(::llc::split(line, ' ', words));
        if_fail_fe(words.for_each([&](::llc::vcst_t word) { rtrn ::llc::split(word, '\t', lineValues); }));
		for(u2_t iValue = 0; iValue < lineValues.size(); ++iValue) {
			::llc::vcst_t						& value					= lineValues[iValue];
			::llc::trim(value);
			if(0 == value.size())
				lineValues.remove(iValue--);
		}
		cnst ::llc::vcst_t							command					= lineValues[0];
		if(command == "o") {
			if(countObjects) {
				objectPath								= filename;
				if_fail_fe(::llc::append_strings(objectPath, '/', objectName));
				objectIndices.push_back((s1_t)scene.Components.push_back(::llc::label(objectPath), newObject));
			}
			objectName								= lineValues[1];
			++countObjects;
			llc_scene_info_printf("Object #%i found: '%.*s'.", countObjects, LLC_VIEW_ARGS(objectName));
		}
		else if(command == "g") {
			if(countGroups) {
				groupPath								= filename;
				if_fail_fe(::llc::append_strings(groupPath, '/', groupName));
				objectIndices.push_back((s1_t)scene.Components.push_back(::llc::label(::llc::vcst_t{groupPath}), newGroup));
			}
			groupName								= lineValues[1];
			
			++countGroups;
			llc_scene_info_printf("Group #%i found: '%.*s'.", countGroups, LLC_VIEW_ARGS(groupName));
		}
		else if(command == "usemtl") {
			::llc::vcst_t									materialName	= lineValues[1];
			llc_scene_info_printf("Setting material: %.*s", LLC_VIEW_ARGS(materialName));
			cnst ::llc::err_t iMaterial = materialIndices.Names.find(materialName);
			if(0 <= iMaterial) {
				llc_scene_info_printf("Setting material: %.*s", LLC_VIEW_ARGS(materialName));
				color = ::llc::bgra{scene.Renderer.Materials[materialIndices.Values[iMaterial]].Diffuse};
			}
		}
		else if(command == "v") {
			::llc::n3f2_t						vertex			= {};
			for(u2_t iAxis = 0; iAxis < 3; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, (&vertex.x)[iAxis])); }
			llc_scene_info_printf("Vertex found: [%f, %f, %f].", vertex.x, vertex.y, vertex.z);
			if_fail_fe(positions.push_back(vertex));
		}
		else if(command == "vt") {
			::llc::n2f2_t						texCoord		= {};
			for(u2_t iAxis = 0; iAxis < 2; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, (&texCoord.x)[iAxis])); }
			llc_scene_info_printf("TexCoord found: [%f, %f].", texCoord.x, texCoord.y);
		}
		else if(command == "vn") {
			::llc::n3f2_t						vertex			= {};
			for(u2_t iAxis = 0; iAxis < 3; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetDecimal(numberReader, 0, (&vertex.x)[iAxis])); }
			llc_scene_info_printf("Normal found: [%f, %f, %f].", vertex.x, vertex.y, vertex.z);
		}
		else if(command == "f") {
			if_true_fef(lineValues.size() != 4, "%s", "Only triangular OBJ faces are supported.");
			::llc::n3u2_t						indices			= {};
			for(u2_t iAxis = 0; iAxis < 3; ++iAxis)
				{ numberReader = {}; if_fail_e(::llc::jsonParse(numberReader, lineValues[1 + iAxis])); if_fail_e(::llc::jsonObjectGetInteger(numberReader, 0, (&indices.x)[iAxis])); }
			
            if_true_fef(indices.x <= 0 || indices.y <= 0 || indices.z <= 0 || indices.x > positions.size() || indices.y > positions.size() || indices.z > positions.size(), "%s", "OBJ face index outside vertex storage.");
            ::llc::SSTLTriangle triangle;
            triangle.Triangle = {positions[indices.x - 1], positions[indices.y - 1], positions[indices.z - 1]};
            triangle.Normal = (triangle.Triangle.B - triangle.Triangle.A).Cross(triangle.Triangle.C - triangle.Triangle.A);
            triangle.Normal.Normalize();
            if_fail_fe(triangles.push_back(triangle));
            if_fail_fe(colors.push_back(color));
		}
		else if(command == "vp") {

		}
	}
	if_true_fe(0 == triangles.size());
    ::llc::SSTLFile mesh;
    mesh.Triangles = triangles;
    cnst ::llc::err_t component = ::createFromSTL(scene, mesh, filename);
    if_fail_fe(component);
    scene.Renderer.VertexColors[scene.Renderer.Nodes[scene.Components[component].RenderNodes[0]].VertexColor] = colors;
    return component;
}

llc::err_t			llc::SComponentScene::CreateFromFile		(vcst_t filename)		{
	vcst_t				extension				= {};
	string				ext_lwr					= {};
	if_fail_fef(filename.slice(extension, filename.size() - 4, 4), "File extension not supported for file '%.*s'", LLC_VIEW_ARGS(filename));
	if_fail_fe(ext_lwr.append(extension));
	tolower(ext_lwr);
	stxp	vcst_c			str_stl			= ".stl";
	stxp	vcst_c			str_obj			= ".obj";
	if(ext_lwr == str_stl) {
		SSTLFile							stlFile					= {};
		if_fail_fef(stlFileLoad(filename, stlFile), "Failed to load file '%.*s'.", LLC_VIEW_ARGS(filename));
		return ::createFromSTL(*this, stlFile, filename);
	}
	else if(ext_lwr == str_obj) {
		return ::createFromOBJ(*this, filename);
	}
	else {
		error_printf("File format not supported for file '%.*s'", LLC_VIEW_ARGS(filename));
		return -1;
	}
	return 0;
}

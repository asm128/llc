#include "llc_component_scene.h"
#include "llc_raster_lh.h"

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();
LLC_USING_N2();
LLC_USING_N3();

sttc	llc::err_t drawOrderedVertices
	( ::llc::SNodeRenderer					& renderer
	, cnst ::llc::SComponentRenderNode				& nodeToDraw
	, ::llc::m4f2_t				matrixWVP
	, ::llc::g8bgra	target_image
	, ::llc::gu2_t				target_depth
	) {

	::llc::tri3f2_t							triangleTransformed		= {};
	::llc::tri2s1_t					triangleFinal			= {};
	::llc::bgra							nodeColor				= (nodeToDraw.Color >= 0) ? renderer.Colors[nodeToDraw.Color] : ::llc::bgra{0xFFFF00FF};
	if(nodeToDraw.PerFaceNormal) {
		if(nodeToDraw.VertexColor < 0) {
			::llc::drawTriangle(target_image, triangleFinal, nodeColor);
		}
		else if(nodeToDraw.PerFaceColor) {
			::llc::apod<::llc::n3f2_t>		& nodeVertices			= renderer.Vertices[nodeToDraw.Vertices];
			::llc::apod<::llc::n3f2_t>		& nodeNormals			= renderer.Normals [nodeToDraw.Normals];
			for(u2_t iTriangle = 0; iTriangle < nodeVertices.size() / 3; ++iTriangle) {
				::llc::bgra							triangleColor			= (nodeToDraw.VertexColor >= 0) ? renderer.VertexColors[nodeToDraw.VertexColor][iTriangle] : nodeColor;
				;
				triangleTransformed.A = nodeVertices[iTriangle * 3 + 0];
				triangleTransformed.B = nodeVertices[iTriangle * 3 + 1];
				triangleTransformed.C = nodeVertices[iTriangle * 3 + 2];
				::llc::transform(triangleTransformed, matrixWVP);

				::llc::m4f2_t						matrixViewport			= {};
				matrixViewport.ViewportLH(target_image.metrics().u1());
				::llc::transform(triangleTransformed, matrixViewport);

				::llc::clear(renderer.RenderCache.PixelCoordBuffer, renderer.RenderCache.TriangleWeightBuffer);
				if_true_vef(-1, ::llc::drawTriangle(target_image.metrics(), triangleTransformed, renderer.RenderCache.PixelCoordBuffer, renderer.RenderCache.TriangleWeightBuffer, target_depth), "%s", "Maybe the pixel caches weren't cleared properly");
				triangleColor							= triangleColor * nodeNormals[iTriangle].Dot(renderer.Lights[0].Direction);
				for(u2_t iPixelCoord = 0; iPixelCoord < renderer.RenderCache.PixelCoordBuffer.size(); ++iPixelCoord) {
					::llc::n2s1_c				pixelCoord				= renderer.RenderCache.PixelCoordBuffer[iPixelCoord];
					target_image[pixelCoord.y][pixelCoord.x]	= triangleColor;
				}
			}
		}
		else {
		}
	}
	else {
		if(nodeToDraw.VertexColor < 0) {}
		else if(nodeToDraw.PerFaceColor) {}
		else {}
	}
	return 0;
}

llc::err_t 		llc::nodeRendererDrawNode
	( ::llc::SNodeRenderer					& renderer
	, u2_t								iNode
	, cnst ::llc::m4f2_t			& view
	, cnst ::llc::m4f2_t			& projection
	, cnst ::llc::m4f2_t			& viewProjection
	, ::llc::g8bgra	target_image
	, ::llc::gu2_t				target_depth
	) {
	if(0 == target_image.size())
		return 1;
	cnst ::llc::SComponentRenderNode					& nodeToDraw			= renderer.Nodes[iNode];
	if_true_vwf(2, -1 == nodeToDraw.Vertices, "No vertices to draw for node %i. Better skip this call for invisible nodes.", iNode);

	cnst ::llc::m4f2_t				& matrixWorld			= (-1 == nodeToDraw.Transform) ? ::llc::m4f2_t::GetIdentity() : renderer.Transforms[nodeToDraw.Transform].Matrix;
	cnst ::llc::m4f2_t				& matrixWorldInverse	= (-1 == nodeToDraw.Transform) ? ::llc::m4f2_t::GetIdentity() : renderer.Transforms[nodeToDraw.Transform].MatrixInverse;
	::llc::m4f2_t						matrixWVP				= matrixWorld * viewProjection;
	if(nodeToDraw.Indices >= 0) { // draw indexed triangles

	}
	else { // draw ordered vertices
		::drawOrderedVertices(renderer, nodeToDraw, matrixWVP, target_image, target_depth);
	}
	(void)nodeToDraw		;
	(void)matrixWorld		;
	(void)matrixWorldInverse;
	(void)view				;
	(void)projection		;
	(void)target_depth		;
	return 0;
}

llc::err_t 		llc::nodeRendererDraw
	( ::llc::SNodeRenderer					& renderer
	, s2_t								iCamera
	, ::llc::g8bgra	target_image
	, ::llc::gu2_t				target_depth
	, b8_t									drawHidden
	) {
	if(0 == target_image.size())
		return 1;
	target_depth.fill(0xFFFFFFFFU);
	::llc::m4f2_t						matrixView				= ::llc::m4f2_t::GetIdentity();
	::llc::m4f2_t						matrixProjection		= ::llc::m4f2_t::GetIdentity();
	::llc::m4f2_t						matrixVP				= ::llc::m4f2_t::GetIdentity();
	cnst f3_t								aspectRatio				= target_image.metrics().x / (f3_t)target_image.metrics().y;
	::llc::SCamera								& camera				= renderer.Cameras[iCamera];
	matrixView.LookAt(camera.Position, camera.Target, camera.Up);
	matrixProjection.FieldOfView(camera.Angle, aspectRatio, camera.ClipPlanes.Min, camera.ClipPlanes.Max);
	renderer.RenderCache.NodesToRender.clear();
	matrixVP								= matrixView * matrixProjection;

	for(u2_t iNode = 0; iNode < renderer.Nodes.size(); ++iNode) {
		cnst ::llc::SComponentRenderNode					& nodeToRender			= renderer.Nodes[iNode];
		if(drawHidden || false == nodeToRender.Hidden) {
			renderer.RenderCache.NodesToRender.push_back(iNode);
			::llc::au2_t						& nodeLights			= renderer.RenderCache.NodeLights[renderer.RenderCache.NodeLights.push_back({})];
			::llc::n3f2_t						nodePosition			= (-1 == nodeToRender.Transform) ? ::llc::n3f2_t{} : renderer.Transforms[nodeToRender.Transform].Matrix.GetTranslation();
			for(u2_t iLight = 0; iLight < renderer.Lights.size(); ++iLight) {
				cnst ::llc::SLight							& light					= renderer.Lights[iLight];
				if(light.Type & ::llc::GLIGHT_STATE_ENABLED) {
					if((light.Position - nodePosition).LengthSquared() < light.RangeSquared) {
						nodeLights.push_back(iLight);
					}
				}
			}
		}
	}
	for(u2_t iNode = 0; iNode < renderer.RenderCache.NodesToRender.size(); ++iNode) {
		u2_c												indexNode				= renderer.RenderCache.NodesToRender[iNode];
		if_fail_ef(::llc::nodeRendererDrawNode(renderer, indexNode, matrixView, matrixProjection, matrixVP, target_image, target_depth), "Failed to render node %i", indexNode);
	}
	return 0;
}

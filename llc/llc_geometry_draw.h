#include "llc_geometry.h"

#include "llc_tri.h"
#include "llc_color.h"
#include "llc_matrix.h"
#include "llc_raster_lh.h"

#ifndef LLC_ENGINE_GEOMETRY_DRAW_H_23627
#define LLC_ENGINE_GEOMETRY_DRAW_H_23627

nmsp llc
{
	llc::err_t drawTriangle
		( g8bgra					targetPixels
		, cnst SGeometryBuffers	& geometry
		, u2_c				iTriangle
		, cnst m4f2_t				& matrixTransform
		, cnst m4f2_t				& matrixTransformView
		, cnst n3f2_t				& lightVector
		, cnst rgbaf				& lightColor
		, apod<n2s1_t>				& pixelCoords
		, apod<trif2_t>				& pixelVertexWeights
		, gc8bgra					textureImage
		, apod<SLight3>				& lightPoints
		, apod<rgbaf>				& lightColors
		, gu2_t					depthBuffer
		);
}

#endif // LLC_ENGINE_GEOMETRY_DRAW_H_23627

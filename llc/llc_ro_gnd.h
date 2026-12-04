#include "llc_ro_map.h"
#include "llc_geometry_buffers.h"
#include "llc_image.h"

#ifndef LLC_RO_GND_H
#define LLC_RO_GND_H

namespace llc {
	enum TILE_FACE_FACING : u0_t
		{ TILE_FACE_FACING_TOP
		, TILE_FACE_FACING_FRONT
		, TILE_FACE_FACING_RIGHT
		, TILE_FACE_FACING_BOTTOM
		, TILE_FACE_FACING_BACK
		, TILE_FACE_FACING_LEFT
		, TILE_FACE_FACING_COUNT
		};

	struct STileMapping {
		s2_t				nChunkIndex				= -1;
		s2_t				SubsetIndexTop			= -1;
		s2_t				SubsetIndexFront			= -1;
		s2_t				SubsetIndexRight			= -1;
		s2_t				VerticesTop		[4]		= {-1, -1, -1, -1};
		s2_t				VerticesFront		[4]		= {-1, -1, -1, -1};
		s2_t				VerticesRight		[4]		= {-1, -1, -1, -1};
	};

	struct SModelGND {
		aobj<SGeometryBuffers>	Nodes					= {};
		img<STileMapping>		TileMapping				= {};
	};

	err_t				gndGenerateFaceGeometry
		( cnst SROGND			& gnd
		, TILE_FACE_FACING		facingDirection
		, s2_t					textureIndex
		, SGeometryBuffers		& generated
		, grid<STileMapping>		& outMapping
		);

	err_t				blendGNDNormals
		( cnst SROGND			& gnd
		, cnst grid<STileMapping>	& tileMapping
		, view<SGeometryBuffers>	modelNodes
		);

	err_t				gndGenerateModel		(cnst SROGND & gnd, SModelGND & model);
}

#endif // LLC_RO_GND_H

#include "llc_ro_map.h"

#include "llc_geometry_buffers.h"
#include "llc_image.h"

#ifndef LLC_GND_GEOMETRY_H
#define LLC_GND_GEOMETRY_H

namespace llc {
	enum GND_FACE_FACING : u0_t
		{ GND_FACE_FACING_TOP
		, GND_FACE_FACING_FRONT
		, GND_FACE_FACING_RIGHT
		, GND_FACE_FACING_BOTTOM
		, GND_FACE_FACING_BACK
		, GND_FACE_FACING_LEFT
		, GND_FACE_FACING_COUNT
		};

	struct STileMappingGND {
		s2_t				nChunkIndex				= -1;
		s2_t				SubsetIndexTop			= -1;
		s2_t				SubsetIndexFront			= -1;
		s2_t				SubsetIndexRight			= -1;
		s2_t				VerticesTop		[4]		= {-1, -1, -1, -1};
		s2_t				VerticesFront	[4]		= {-1, -1, -1, -1};
		s2_t				VerticesRight	[4]		= {-1, -1, -1, -1};
	};

	struct SModelGeometryGND {
		aobj<SGeometryBuffers>	Nodes					= {};
		img<STileMappingGND>	TileMapping				= {};
	};

	err_t				gndGenerateFaceGeometry
		( cnst SROGND			& gnd
		, GND_FACE_FACING		facingDirection
		, s2_t					textureIndex
		, SGeometryBuffers		& generated
		, grid<STileMappingGND>	& outMapping
		);

	err_t				blendGNDNormals
		( cnst SROGND			& gnd
		, cnst grid<STileMappingGND>	& tileMapping
		, view<SGeometryBuffers>	modelNodes
		);

	err_t				gndGenerateModel		(cnst SROGND & gnd, SModelGeometryGND & model);
}

#endif // LLC_GND_GEOMETRY_H

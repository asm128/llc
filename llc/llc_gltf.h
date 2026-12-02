#include "llc_geometry_buffers.h"

#ifndef	LLC_GLTF_H_23627
#define	LLC_GLTF_H_23627

nmsp llc
{
	struct SGLTFHeader {
		u2_t				Magic			= {};
		u2_t				Version			= {};
		u2_t				Length			= {};
	};

	struct SGLTF {
		SGLTFHeader				Header			= {};
		::llc::SGeometryBuffers	Geometry;

	};

	llc::err_t 	gltfLoad		(::llc::SGeometryBuffers & geometry);
} // nmsp

#endif	// LLC_GLTF_H_23627

#include "llc_scene.h"

LLC_USING_TYPEINT();
LLC_USING_VIEW();
LLC_USING_APOD();

// Vertex coordinates for cube faces
stxp	cnst ::llc::tri3f2_t					geometryCubePositions			[12]						=
	{ {{1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}	// Right	- first
	, {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}}	// Right	- second
	, {{0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}	// Back		- first
	, {{0.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 0.0f}}	// Back		- second
	, {{1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f}}	// Bottom	- first
	, {{1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}}	// Bottom	- second
	, {{1.0f, 0.0f, 1.0f}, {0.0f, 1.0f, 1.0f}, {0.0f, 0.0f, 1.0f}}	// Left		- first
	, {{1.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 1.0f}}	// Left		- second
	, {{1.0f, 0.0f, 1.0f}, {1.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}	// Front	- first
	, {{1.0f, 0.0f, 1.0f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}}	// Front	- second
	, {{1.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}}	// Top		- first
	, {{1.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f, 1.0f}}	// Top		- second
	};

stxp	cnst ::llc::n3f2_t						geometryCubeNormalsTriangle		[12]						=
	{ {0.0f, 0.0f, -1.0f}	// Right	- first
	, {0.0f, 0.0f, -1.0f}	// Right	- second

	, {-1.0f, 0.0f, 0.0f}	// Back		- first
	, {-1.0f, 0.0f, 0.0f}	// Back		- second

	, {0.0f, -1.0f, 0.0f}	// Bottom	- first
	, {0.0f, -1.0f, 0.0f}	// Bottom	- second

	, {0.0f, 0.0f, 1.0f}	// Left		- first
	, {0.0f, 0.0f, 1.0f}	// Left		- second

	, {1.0f, 0.0f, 0.0f}	// Front	- first
	, {1.0f, 0.0f, 0.0f}	// Front	- second

	, {0.0f, 1.0f, 0.0f}	// Top		- first
	, {0.0f, 1.0f, 0.0f}	// Top		- second
	};

// -----------------------------------------------------
stxp	cnst ::llc::tri3f2_t					geometryCubeNormalsVertex		[12]						=
	{ { {0.0f, 0.0f, -1.0f}	, {0.0f, 0.0f, -1.0f}	, {0.0f, 0.0f, -1.0f}	} // Right	- first
	, { {0.0f, 0.0f, -1.0f}	, {0.0f, 0.0f, -1.0f}	, {0.0f, 0.0f, -1.0f}	} // Right	- second

	, { {-1.0f, 0.0f, 0.0f}	, {-1.0f, 0.0f, 0.0f}	, {-1.0f, 0.0f, 0.0f}	} // Back	- first
	, { {-1.0f, 0.0f, 0.0f}	, {-1.0f, 0.0f, 0.0f}	, {-1.0f, 0.0f, 0.0f}	} // Back	- second

	, { {0.0f, -1.0f, 0.0f}	, {0.0f, -1.0f, 0.0f}	, {0.0f, -1.0f, 0.0f}	} // Bottom	- first
	, { {0.0f, -1.0f, 0.0f}	, {0.0f, -1.0f, 0.0f}	, {0.0f, -1.0f, 0.0f}	} // Bottom	- second

	, { {0.0f, 0.0f, 1.0f}	, {0.0f, 0.0f, 1.0f}	, {0.0f, 0.0f, 1.0f}	} // Left	- first
	, { {0.0f, 0.0f, 1.0f}	, {0.0f, 0.0f, 1.0f}	, {0.0f, 0.0f, 1.0f}	} // Left	- second

	, { {1.0f, 0.0f, 0.0f}	, {1.0f, 0.0f, 0.0f}	, {1.0f, 0.0f, 0.0f}	} // Front	- first
	, { {1.0f, 0.0f, 0.0f}	, {1.0f, 0.0f, 0.0f}	, {1.0f, 0.0f, 0.0f}	} // Front	- second

	, { {0.0f, 1.0f, 0.0f}	, {0.0f, 1.0f, 0.0f}	, {0.0f, 1.0f, 0.0f}	} // Top	- first
	, { {0.0f, 1.0f, 0.0f}	, {0.0f, 1.0f, 0.0f}	, {0.0f, 1.0f, 0.0f}	} // Top	- second
	};

// Vertex coordinates for cube faces
stxp	cnst ::llc::tri2f2_t					geometryCubeUV					[12]						=
	{ {{1.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 1.0f}}	// Right	- first			?? I have no idea if this is correct lol
	, {{1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}}	// Right	- second

	, {{0.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}}	// Back		- first
	, {{0.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}}	// Back		- second

	, {{0.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}}	// Bottom	- first
	, {{0.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}}	// Bottom	- second

	, {{0.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}}	// Left		- first
	, {{0.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}}	// Left		- second

	, {{1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}}	// Front	- first
	, {{1.0f, 0.0f}, {0.0f, 0.0f}, {0.0f, 1.0f}}	// Front	- second

	, {{0.0f, 0.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}}	// Top		- first
	, {{0.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}}	// Top		- second
	};

llc::err_t 		llc::generateCubePositions							(::llc::apod<::llc::tri3f2_t>& out_Positions	) { out_Positions	= geometryCubePositions			; return 0; }
llc::err_t 		llc::generateCubeNormalsTriangle					(::llc::apod<::llc::n3f2_t  >& out_Normals	) { out_Normals		= geometryCubeNormalsTriangle	; return 0; }
llc::err_t 		llc::generateCubeNormalsVertex						(::llc::apod<::llc::tri3f2_t>& out_Normals	) { out_Normals		= geometryCubeNormalsVertex		; return 0; }
llc::err_t 		llc::generateCubeUV									(::llc::apod<::llc::tri2f2_t>& out_UV		) { out_UV			= geometryCubeUV				; return 0; }
llc::err_t 		llc::generateCubeGeometry
	( ::llc::apod<::llc::tri3f2_t> & out_Positions
	, ::llc::apod<::llc::n3f2_t  > & out_Normals
	, ::llc::apod<::llc::tri3f2_t> & out_NormalsVertex
	, ::llc::apod<::llc::tri2f2_t> & out_UV
	)
{
	if_fail_fef(llc::generateCubePositions			(out_Positions		), "%s", "Some nasty problem caused this to fail.");
	if_fail_fef(llc::generateCubeNormalsTriangle	(out_Normals		), "%s", "Some nasty problem caused this to fail.");
	if_fail_fef(llc::generateCubeNormalsVertex		(out_NormalsVertex	), "%s", "Some nasty problem caused this to fail.");
	if_fail_fef(llc::generateCubeUV				(out_UV				), "%s", "Some nasty problem caused this to fail.");
	return 0;
}


llc::err_t 		llc::generateGridPositions		(cnst ::llc::n2u1_t & gridMetrics, ::llc::apod<::llc::tri3	<f2_t>>& out_Positions	) {
	for(u2_t z = 0; z < gridMetrics.y; ++z)
		for(u2_t x = 0; x < gridMetrics.x; ++x) {
			out_Positions.push_back({{(f2_t)x, 0, (f2_t)z}, {(f2_t)x		, 0, (f2_t)z + 1}, {(f2_t)x + 1, 0, (f2_t)z + 1}});
			out_Positions.push_back({{(f2_t)x, 0, (f2_t)z}, {(f2_t)x + 1	, 0, (f2_t)z + 1}, {(f2_t)x + 1, 0, (f2_t)z}});
		}
	return 0;
}
llc::err_t 		llc::generateGridNormalsTriangle				(cnst ::llc::n2u1_t & gridMetrics, ::llc::apod<::llc::n3		<f2_t>>& out_Normals	) {
	for(u2_t z = 0; z < gridMetrics.y; ++z)
		for(u2_t x = 0; x < gridMetrics.x; ++x) {
			out_Normals.push_back({0, 1, 0});
			out_Normals.push_back({0, 1, 0});
		}
	return 0;
}
llc::err_t 		llc::generateGridNormalsVertex					(cnst ::llc::n2u1_t & gridMetrics, ::llc::apod<::llc::tri3	<f2_t>>& out_Normals	) {
	for(u2_t z = 0; z < gridMetrics.y; ++z)
		for(u2_t x = 0; x < gridMetrics.x; ++x) {
			out_Normals.push_back({{0, 1, 0}, {0, 1, 0}, {0, 1, 0}});
			out_Normals.push_back({{0, 1, 0}, {0, 1, 0}, {0, 1, 0}});
		}
	return 0;
}
llc::err_t 		llc::generateGridUV					(cnst ::llc::n2u1_t & gridMetrics, ::llc::apod<::llc::tri2	<f2_t>>& out_UV		) {
	cnst ::llc::n2f3_t				gridUnit							= {1.0 / gridMetrics.x, 1.0 / gridMetrics.y};
	cnst ::llc::n2f3_t				gridMetricsF						= gridMetrics.f3();
	for(u2_t z = 0; z < gridMetrics.y; ++z)
	for(u2_t x = 0; x < gridMetrics.x; ++x) {
		cnst ::llc::n2f3_t				gridCell							= {x / gridMetricsF.x, z / gridMetricsF.y};
		cnst ::llc::n2f3_t				gridCellFar							= gridCell + gridUnit;
		out_UV.push_back({{(f2_t)gridCell.x, (f2_t)gridCell.y}, {(f2_t)gridCell.x, (f2_t)gridCellFar.y}, gridCellFar.f2()});
		out_UV.push_back({{(f2_t)gridCell.x, (f2_t)gridCell.y}, gridCellFar.f2()	, {(f2_t)gridCellFar.x, (f2_t)gridCell.y}});
	}
	return 0;
}
llc::err_t 		llc::generateGridGeometry
	( cnst ::llc::n2u1_t			& gridMetrics
	, ::llc::apod<::llc::tri3f2_t>	& out_Positions
	, ::llc::apod<::llc::n3f2_t  >	& out_Normals
	, ::llc::apod<::llc::tri3f2_t>	& out_NormalsVertex
	, ::llc::apod<::llc::tri2f2_t>	& out_UV
	)
{
	if_fail_fef(llc::generateGridPositions			(gridMetrics, out_Positions		), "%s", "Some nasty problem caused this to fail.");
	if_fail_fef(llc::generateGridNormalsTriangle	(gridMetrics, out_Normals		), "%s", "Some nasty problem caused this to fail.");
	if_fail_fef(llc::generateGridNormalsVertex		(gridMetrics, out_NormalsVertex	), "%s", "Some nasty problem caused this to fail.");
	if_fail_fef(llc::generateGridUV				(gridMetrics, out_UV			), "%s", "Some nasty problem caused this to fail.");
	return 0;
}

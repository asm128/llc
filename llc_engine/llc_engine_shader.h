#include "llc_color.h"
#include "llc_engine_scene.h"
#include "llc_raster_lh.h"

#ifndef LLC_ENGINE_SHADER_FUNC_H_23627
#define LLC_ENGINE_SHADER_FUNC_H_23627

namespace llc
{
	::llc::rgbaf			lightCalcSpecular	(::llc::n3f2_t gEyePosW, float specularPower, ::llc::rgbaf specularLight, ::llc::rgbaf specularMaterial, ::llc::n3f2_t posW, ::llc::n3f2_t normalW, ::llc::n3f2_t lightVecW);
	::llc::rgbaf			lightCalcDiffuse	(::llc::rgbaf diffuseMaterial, ::llc::n3f2_t normalW, ::llc::n3f2_t lightVecW);

	::llc::err_t			psHidden			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psSolid				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psTerrestrial		(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);

	tplt<tpnm _tCoord>
	sttc	::llc::err_t	drawLine			(cnst ::llc::n2u1_t & targetMetrics, cnst ::llc::line3<_tCoord> & line, cnst ::llc::m4f2_t & mWVP, ::llc::apod<::llc::n3f2_t>& out_Points, ::llc::gu2_t depth) {
		::llc::n3<_tCoord>			vA					= mWVP.Transform(line.A); 
		::llc::n3<_tCoord>			vB					= mWVP.Transform(line.B);
		return ::llc::drawLine(targetMetrics, ::llc::line3<_tCoord>{vA, vB}, out_Points, depth);
	}

	::llc::err_t			psGrid				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psGridRuler			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psCylinderIn		(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psCylinder			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psSphereAxis		(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psSphereSolid		(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psSphereMeridian	(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psOrbit				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psGravityCenter		(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psSunfire			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psSun				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psEarth				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psGasGiant			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psIceGiant			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psDwarf				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psMassiveSolid		(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psCloud				(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psClouds			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);
	::llc::err_t			psBackgroundMilkyWay(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel);

}  // namespace


#endif // LLC_ENGINE_SHADER_FUNC_H_23627

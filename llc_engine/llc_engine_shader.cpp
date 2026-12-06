#include "llc_engine_shader.h"
#include "llc_noise.h"

sttc	float			shaderRand			(cnst ::llc::n2f2_t & uv);
sttc	::llc::rgbaf	shaderSampleNearest	(cnst ::llc::gc8bgra & surface, cnst ::llc::n2f2_t & uv);
sttc	::llc::rgbaf	shaderSample			(cnst ::llc::gc8bgra & surface, cnst ::llc::n2f2_t & uv);
sttc	::llc::rgbaf	shaderSampleNearest	(cnst ::llc::SPSIn & inPS, ::llc::u2_t iSurface, cnst ::llc::n2f2_t & uv);
sttc	::llc::rgbaf	shaderSample			(cnst ::llc::SPSIn & inPS, ::llc::u2_t iSurface, cnst ::llc::n2f2_t & uv);
sttc	::llc::rgbaf	shaderSample			(cnst ::llc::SPSIn & inPS, cnst ::llc::n2f2_t & uv);

::llc::rgbaf			llc::lightCalcSpecular	(::llc::n3f2_t gEyePosW, float specularPower, ::llc::rgbaf specularLight, ::llc::rgbaf specularMaterial, ::llc::n3f2_t posW, ::llc::n3f2_t normalW, ::llc::n3f2_t lightVecW) {
	cnst ::llc::n3f2_t			pointToEye				= (gEyePosW - posW).Normalize();
	cnst ::llc::n3f2_t			reflected				= normalW.Reflect(-lightVecW);
	cnst double				reflectedFactor			= ::llc::max(reflected.Dot(pointToEye), 0.0);
	if(0 == reflectedFactor)
		return ::llc::BLACK;

	cnst double				factor					= pow(reflectedFactor, specularPower);
	::llc::rgbaf				result					= specularMaterial * specularLight * factor;
	result.a					= specularMaterial.a;
	return result;
}

::llc::rgbaf			llc::lightCalcDiffuse	(::llc::rgbaf diffuserMaterial, ::llc::n3f2_t normalW, ::llc::n3f2_t lightVecW) {
	double						lightFactor				= ::llc::max(0.0, normalW.Dot(lightVecW));
	return lightFactor ? diffuserMaterial * (float)lightFactor : ::llc::BLACK;
}

llc::err_t   llc::psSolid
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	cnst ::llc::rgbaf			vDiffuse				= ::shaderSample(inPS, inPS.WeightedUV);
	cnst float					lighting				= ::llc::clamped((float)constants.LightDirection.Normalized().Dot(inPS.WeightedNormal.Normalized()), .1f, .5f);
	::llc::rgbaf				result					= vDiffuse * lighting;
	result.a				= inPS.Material.Color.Diffuse.a * vDiffuse.a;
	outputPixel				= result.Clamp();
	return 0;
}

llc::err_t   llc::psHidden
	( cnst ::llc::SEngineSceneConstants	& /*constants*/
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	cnst ::llc::rgbaf			vDiffuse				= ::shaderSample(inPS, inPS.WeightedUV);
	cnst float					lighting				= ::llc::max((float)::llc::n3f2_t{-.5f, -1, 0}.Normalized().Dot(inPS.WeightedNormal), .1f);
	outputPixel				= (vDiffuse * lighting).Clamp();
	return 0;
}

llc::err_t   llc::psGrid
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	cnst ::llc::n3f2_t			lightVecW				= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst float					diffuseFactor			= (float)::llc::max(lightVecW.Dot(inPS.WeightedNormal.Normalized()), 0.0);
	cnst ::llc::rgbaf			materialColor			= (inPS.WeightedUV.x > .2485f && inPS.WeightedUV.x < .2515f) ? ::llc::rgbaf{::llc::WHITE.rgb(), inPS.Material.Color.Diffuse.a} : inPS.Material.Color.Diffuse;
	::llc::rgbaf				diffuse					= diffuseFactor ? ::llc::rgbaf{((materialColor * diffuseFactor) * ::llc::max(.65f, ::shaderRand(inPS.WeightedUV))).rgb(), materialColor.a} : ::llc::rgbaf{0, 0, 0, materialColor.a};
	cnst ::llc::n2f2_t			scaledUV				= {inPS.WeightedUV.x * 2, inPS.WeightedUV.y};
	if( .0025f > scaledUV.LengthSquared()
	 || .0025f > (scaledUV - ::llc::n2f2_t{1, 1}).LengthSquared()
	 || .0025f > (scaledUV - ::llc::n2f2_t{1, 0}).LengthSquared()
	 || .0025f > (scaledUV - ::llc::n2f2_t{2, 1}).LengthSquared()
	 || .0025f > (scaledUV - ::llc::n2f2_t{2, 0}).LengthSquared()
	 || .0025f > (scaledUV - ::llc::n2f2_t{0, 1}).LengthSquared())
		return 0;
	outputPixel				= diffuse.Clamp();
	return 0;
}

llc::err_t   llc::psGridRuler
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	::llc::n2f2_t				scaledUV				= {inPS.WeightedUV.x * inPS.NodeConstants.NodeSize.x, inPS.WeightedUV.y * inPS.NodeConstants.NodeSize.z};
	if( 0.0025f > (scaledUV - ::llc::n2f2_t{0, 0}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x, 0}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{0, inPS.NodeConstants.NodeSize.z}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x, inPS.NodeConstants.NodeSize.z}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x * .5f, inPS.NodeConstants.NodeSize.z}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x * .5f, 0}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x, inPS.NodeConstants.NodeSize.z * .5f}).LengthSquared()
	 || 0.0025f > (scaledUV - ::llc::n2f2_t{0, inPS.NodeConstants.NodeSize.z * .5f}).LengthSquared()
	) {
		return 0;
	}
	else {
		::llc::n3f2_t				lightVecW				= (constants.LightPosition - inPS.WeightedPosition).Normalize();
		double						diffuseFactor			= ::llc::max(lightVecW.Dot(inPS.WeightedNormal.Normalized()), 0.0);
		::llc::rgbaf				materialColor			=
			 ( (scaledUV.x > inPS.NodeConstants.NodeSize.x * .5 - .005 && scaledUV.x < inPS.NodeConstants.NodeSize.x * .5 + .005)
			|| (scaledUV.y > inPS.NodeConstants.NodeSize.z * .5 - .005 && scaledUV.y < inPS.NodeConstants.NodeSize.z * .5 + .005)
			)	? ::llc::rgbaf(::llc::WHITE.rgb(), inPS.Material.Color.Diffuse.a)
				: inPS.Material.Color.Diffuse
				;
		::llc::rgbaf				diffuse					= diffuseFactor ? ::llc::rgbaf(((materialColor * (double)diffuseFactor) * ::llc::max(.65f, ::shaderRand(inPS.WeightedUV))).rgb(), materialColor.a) : ::llc::rgbaf{0, 0, 0, materialColor.a};
		return outputPixel		= diffuse.Clamp();
	}
}

llc::err_t   llc::psCylinderIn
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	cnst ::llc::n3f2_t			lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst float					diffuseFactor				= (float)::llc::max(lightVecW.Dot(inPS.WeightedNormal.Normalized()), 0.0);
	::llc::rgbaf				diffuse						= diffuseFactor ? ::llc::rgbaf{((inPS.Material.Color.Diffuse * diffuseFactor) * ::llc::max(.65f, ::shaderRand(inPS.WeightedUV))).rgb(), inPS.Material.Color.Diffuse.a} : ::llc::rgbaf{0, 0, 0, 1};
	outputPixel				= diffuse.Clamp();
	return 0;
}

stxp	float			LIGHT_FACTOR_AMBIENT		= .025f;
stxp	float			LIGHT_FACTOR_SPECULAR_POWER	= 30.0f;
stxp	::llc::bgra8	PIXEL_BLACK_NUMBER			= ::llc::bgra{0, 0, 0, 255};

sttc	float			shaderRand				(cnst ::llc::n2f2_t & uv) {
	cnst double				value					= ::sin(uv.Dot({12.9898f, 78.233f})) * 43758.5453123;
	return (float)(value - ::floor(value));
}

sttc	::llc::rgbaf	shaderSampleNearest	(cnst ::llc::gc8bgra & surface, cnst ::llc::n2f2_t & uv) {
	cnst ::llc::n2u2_t		metrics					= surface.metrics();
	if(0 == metrics.x || 0 == metrics.y)
		return {};
	cnst auto				wrap						= [](::llc::s2_t coord, ::llc::u2_t size) { cnst ::llc::s2_t wrapped = coord % (::llc::s2_t)size; return (::llc::u2_t)(wrapped < 0 ? wrapped + size : wrapped); };
	return ::llc::rgbaf{surface[wrap((::llc::s2_t)(uv.y * metrics.y), metrics.y)][wrap((::llc::s2_t)(uv.x * metrics.x), metrics.x)]};
}

sttc	::llc::rgbaf	shaderSample			(cnst ::llc::gc8bgra & surface, cnst ::llc::n2f2_t & uv) {
	cnst ::llc::n2u2_t		metrics					= surface.metrics();
	if(0 == metrics.x || 0 == metrics.y)
		return {};
	cnst ::llc::n2f2_t		texel					= {uv.x * metrics.x - .5f, uv.y * metrics.y - .5f};
	cnst ::llc::s2_t				x0						= (::llc::s2_t)::floor(texel.x);
	cnst ::llc::s2_t				y0						= (::llc::s2_t)::floor(texel.y);
	cnst float				factorX					= texel.x - x0;
	cnst float				factorY					= texel.y - y0;
	cnst auto				wrap						= [](::llc::s2_t coord, ::llc::u2_t size) { cnst ::llc::s2_t wrapped = coord % (::llc::s2_t)size; return (::llc::u2_t)(wrapped < 0 ? wrapped + size : wrapped); };
	cnst ::llc::u2_t			x[2]						= {wrap(x0, metrics.x), wrap(x0 + 1, metrics.x)};
	cnst ::llc::u2_t			y[2]						= {wrap(y0, metrics.y), wrap(y0 + 1, metrics.y)};
	cnst ::llc::rgbaf		row[2]						=
		{ ::llc::interpolate_linear(::llc::rgbaf{surface[y[0]][x[0]]}, ::llc::rgbaf{surface[y[0]][x[1]]}, factorX)
		, ::llc::interpolate_linear(::llc::rgbaf{surface[y[1]][x[0]]}, ::llc::rgbaf{surface[y[1]][x[1]]}, factorX)
		};
	return ::llc::interpolate_linear(row[0], row[1], factorY);
}

sttc	::llc::rgbaf	shaderSampleNearest	(cnst ::llc::SPSIn & inPS, ::llc::u2_t iSurface, cnst ::llc::n2f2_t & uv) {
	return iSurface < inPS.Surfaces.size() ? ::shaderSampleNearest(inPS.Surfaces[iSurface], uv) : ::llc::WHITE;
}

sttc	::llc::rgbaf	shaderSample			(cnst ::llc::SPSIn & inPS, ::llc::u2_t iSurface, cnst ::llc::n2f2_t & uv) {
	return iSurface < inPS.Surfaces.size() ? ::shaderSample(inPS.Surfaces[iSurface], uv) : ::llc::WHITE;
}

sttc	::llc::rgbaf	shaderSample			(cnst ::llc::SPSIn & inPS, cnst ::llc::n2f2_t & uv) {
	return ::shaderSample(inPS, 0, uv);
}

sttc	::llc::rgbaf	shaderPlanet			(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS) {
	::llc::n2f2_t			relativeToCenter			= inPS.WeightedUV - ::llc::n2f2_t{.5f, .5f};
	relativeToCenter.x		*= 2;
	::llc::rgbaf			materialColor				= ::shaderSample(inPS, inPS.WeightedUV);
	bool					shade						= false;
	float					ambientFactor				= ::LIGHT_FACTOR_AMBIENT;
	cnst ::llc::n3f2_t		lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::llc::n3f2_t		normal						= inPS.WeightedNormal.Normalized();
	cnst float				diffuseFactor				= (float)normal.Dot(lightVecW);
	if(relativeToCenter.LengthSquared() >= .030625f) {
		shade				= true;
		ambientFactor		= .35f;
	}
	else {
		cnst ::llc::rgbaf		surfaceColor				= ::shaderSample(inPS, {relativeToCenter.x * 2.f + .5f, relativeToCenter.y * 2.f + .5f});
		if(0 != surfaceColor.r + surfaceColor.g + surfaceColor.b) {
			shade			= 0 != ((::llc::u2_t)(::shaderRand(inPS.WeightedUV * diffuseFactor) * 10) % 2);
			ambientFactor	= .35f;
		}
		else {
			materialColor	= ::llc::BLACK;
			shade			= true;
		}
	}
	if(shade) {
		if(diffuseFactor < 0) {
			ambientFactor	+= ::shaderRand(inPS.WeightedUV * diffuseFactor) * diffuseFactor * -.25f;
			materialColor	= (materialColor * ambientFactor).Clamp();
		}
		else {
			cnst ::llc::rgbaf	specular				= ::llc::lightCalcSpecular(constants.CameraPosition, ::LIGHT_FACTOR_SPECULAR_POWER, ::llc::WHITE, ::llc::WHITE, inPS.WeightedPosition, normal, lightVecW);
			cnst ::llc::rgbaf	diffuse					= materialColor * ::llc::max(0.0f, diffuseFactor);
			cnst ::llc::rgbaf	ambient					= materialColor * ambientFactor;
			materialColor	= ::llc::rgbaf(ambient + diffuse + specular).Clamp();
		}
	}
	materialColor.a			= inPS.Material.Color.Diffuse.a;
	return materialColor;
}

llc::err_t   llc::psCylinder
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	::llc::rgbaf				materialcolor				= ::llc::BROWN + (::llc::ORANGE * .5f);
	cnst ::llc::n3f2_t			lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::llc::rgbaf			diffuse						= ::llc::lightCalcDiffuse(materialcolor, inPS.WeightedNormal, lightVecW);
	cnst ::llc::rgbaf			ambient						= materialcolor * ::LIGHT_FACTOR_AMBIENT;

	outputPixel				= ::llc::rgbaf(ambient + diffuse).Clamp();
	return 0;
}

llc::err_t   llc::psSphereAxis
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	::llc::n2f2_t				relativeToCenter			= ::llc::n2f2_t{inPS.WeightedUV.x, inPS.WeightedUV.y} - ::llc::n2f2_t{.5f, .5f};
	relativeToCenter.x		*= 2;

	cnst ::llc::bgra			surfacecolor
		= ((::llc::n2f2_t{ 0.0f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::llc::RED
		: ((::llc::n2f2_t{ 1.0f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::llc::RED
		: ((::llc::n2f2_t{-1.0f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::llc::RED
		: ((::llc::n2f2_t{ 0.5f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::llc::RED
		: ((::llc::n2f2_t{-0.5f, 0.0f} - relativeToCenter).LengthSquared() < .0025f) ? ::llc::RED
		: (( 0.5f - relativeToCenter.y) <  .05f) ? ::llc::RED
		: ((-0.5f - relativeToCenter.y) > -.05f) ? ::llc::RED
		: ::llc::WHITE;
	::llc::rgbaf				materialcolor				= surfacecolor;
	cnst ::llc::n3f2_t			lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::llc::rgbaf			specular					= ::llc::lightCalcSpecular(constants.CameraPosition, ::LIGHT_FACTOR_SPECULAR_POWER, llc::WHITE, ::llc::WHITE, inPS.WeightedPosition, inPS.WeightedNormal, lightVecW);
	cnst ::llc::rgbaf			diffuse						= ::llc::lightCalcDiffuse(materialcolor, inPS.WeightedNormal, lightVecW);
	cnst ::llc::rgbaf			ambient						= materialcolor * ::LIGHT_FACTOR_AMBIENT;

	outputPixel				= (0 == surfacecolor.g) ? ::llc::RED : ::llc::rgbaf(ambient + diffuse + specular).Clamp();
	return 0;
}

llc::err_t   llc::psSphereSolid
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	outputPixel				= ::shaderPlanet(constants, inPS);
	return 0;
}

llc::err_t   llc::psSphereMeridian
	( cnst ::llc::SEngineSceneConstants	& constants
	, cnst ::llc::SPSIn					& inPS
	, ::llc::bgra							& outputPixel
	) {
	::llc::n2f2_t				relativeToCenter		= ::llc::n2f2_t{inPS.WeightedUV.x, inPS.WeightedUV.y} - ::llc::n2f2_t{.5f, .5f};
	relativeToCenter.x		*= 2;

	::llc::rgbaf				materialColor			= inPS.Material.Color.Diffuse;
	bool						shade					= false;
	float						ambientFactor			= ::LIGHT_FACTOR_AMBIENT;
	cnst ::llc::n3f2_t			lightVecW				= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst ::llc::n3f2_t			normal					= inPS.WeightedNormal.Normalized();
	cnst float					diffuseFactor			= (float)normal.Dot(lightVecW);
	if(relativeToCenter.LengthSquared() >= .030625f) {
		materialColor
			= (relativeToCenter.y >  .20f) ? ::llc::WHITE
			: (relativeToCenter.y < -.20f) ? ::llc::WHITE
			: inPS.Material.Color.Diffuse
			;
		shade				= true;
	}
	else {
		cnst ::llc::rgbaf			surfaceColor			= ::shaderSample(inPS, {relativeToCenter.x * 2.f + .5f, relativeToCenter.y * 2.f + .5f});
		if(0 != surfaceColor.r + surfaceColor.g + surfaceColor.b) {
			materialColor		= ::llc::WHITE;
			shade				= 0 != ((::llc::u2_t)(::shaderRand(inPS.WeightedUV * diffuseFactor) * 10) % 2);
			ambientFactor		= .35f;
		}
		else {
			materialColor		= ::llc::BLACK;
			shade				= true;
		}
	}
	if(shade) {
		if(diffuseFactor < 0) {
			ambientFactor			+= ::shaderRand(inPS.WeightedUV * diffuseFactor) * diffuseFactor * -.25f;
			materialColor			= (materialColor * ambientFactor).Clamp();
		}
		else {
			cnst ::llc::rgbaf			specular				= ::llc::lightCalcSpecular(constants.CameraPosition, ::LIGHT_FACTOR_SPECULAR_POWER, llc::WHITE, ::llc::WHITE, inPS.WeightedPosition, normal, lightVecW);
			cnst ::llc::rgbaf			diffuse					= materialColor * ::llc::max(0.0f, diffuseFactor);
			cnst ::llc::rgbaf			ambient					= materialColor * ambientFactor;
			materialColor			= ::llc::rgbaf(ambient + diffuse + specular).Clamp();
		}
	}
	materialColor.a			= inPS.Material.Color.Diffuse.a;
	outputPixel				= materialColor;
	return 0;
}

llc::err_t   llc::psOrbit
	( cnst ::llc::SEngineSceneConstants & constants
	, cnst ::llc::SPSIn & inPS
	, ::llc::bgra & outputPixel
	) {
	stxp float			margin						= .00025f;
	cnst float				u							= inPS.WeightedUV.x;
	cnst bool				markCenter					= (u > 0 && u < margin) || ::abs(u - .25f) < margin || ::abs(u - .5f) < margin || ::abs(u - .75f) < margin || (u > 1 - margin && u < 1);
	cnst float				diffuseFactor				= ::llc::max(0.0f, (float)::sin(inPS.WeightedPosition.Length() * 1200 + constants.Time * 10));
	cnst ::llc::n2f2_t		scaledUV					= {u * inPS.NodeConstants.NodeSize.x, inPS.WeightedUV.y * inPS.NodeConstants.NodeSize.z};
	cnst float				nodeZ						= inPS.NodeConstants.NodeSize.z ? inPS.NodeConstants.NodeSize.z : 1;
	cnst float				randFactor					= ::llc::max(0.0f, (float)::sin(((scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x * .5f, nodeZ * .5f}).Length() - constants.Time * (.005f / nodeZ)) * ::llc::math_pi * 100));
	cnst ::llc::rgbaf		diffuse						= inPS.Material.Color.Diffuse;
	::llc::rgbaf			materialColor				= diffuse * 2.0f;
	if(markCenter)
		materialColor		= {materialColor.r + ::llc::max(0.0f, diffuse.b * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.g * randFactor), materialColor.g + ::llc::max(0.0f, diffuse.r * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.b * randFactor), materialColor.b + ::llc::max(0.0f, diffuse.g * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.r * randFactor), ::llc::max(diffuse.a * diffuseFactor * 4, .25f)};
	else
		materialColor.a	= diffuse.a * diffuseFactor * (1.0f - ::abs(inPS.WeightedUV.y - .5f) * 2);
	materialColor			+= materialColor * randFactor;
	outputPixel				= materialColor.Clamp();
	return 0;
}

llc::err_t   llc::psSunfire
	( cnst ::llc::SEngineSceneConstants & constants
	, cnst ::llc::SPSIn & inPS
	, ::llc::bgra & outputPixel
	) {
	cnst ::llc::n2f2_t		scaledUV					= {inPS.WeightedUV.x * inPS.NodeConstants.NodeSize.x, inPS.WeightedUV.y * inPS.NodeConstants.NodeSize.z};
	cnst float				diffuseFactor				= ::llc::max(0.0f, (float)::sin(::llc::n2f2_t{inPS.WeightedPosition.x * 10, inPS.WeightedPosition.z * 10}.Length() * 1200 + constants.Time * 20));
	cnst ::llc::n3f2_t		fromCenter					= inPS.WeightedPosition * 10 - inPS.NodeConstants.NodeSize * .5f;
	cnst float				nodeZ						= inPS.NodeConstants.NodeSize.z ? inPS.NodeConstants.NodeSize.z : 1;
	cnst float				randFactor					= ::llc::max(0.0f, (float)::sin((fromCenter.Length() * 1000 - constants.Time * (.005f / nodeZ)) * ::llc::math_pi * 1000));
	cnst ::llc::rgbaf		diffuse						= inPS.Material.Color.Diffuse;
	::llc::rgbaf			materialColor				= diffuse * 2.0f;
	materialColor			= {materialColor.r + ::llc::max(0.0f, diffuse.b * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.g * randFactor), materialColor.g + ::llc::max(0.0f, diffuse.r * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.b * randFactor), materialColor.b + ::llc::max(0.0f, diffuse.g * diffuseFactor * .1f), ::llc::max(diffuse.a * diffuseFactor * 2, .125f)};
	materialColor			+= materialColor * randFactor;
	outputPixel				= materialColor.Clamp();
	(void)scaledUV;
	return 0;
}

llc::err_t   llc::psGravityCenter
	( cnst ::llc::SEngineSceneConstants & constants
	, cnst ::llc::SPSIn & inPS
	, ::llc::bgra & outputPixel
	) {
	stxp float			margin						= .00025f;
	cnst float				u							= inPS.WeightedUV.x;
	cnst bool				markCenter					= (u > 0 && u < margin) || ::abs(u - .25f) < margin || ::abs(u - .5f) < margin || ::abs(u - .75f) < margin || (u > 1 - margin && u < 1);
	float					diffuseFactor				= ::llc::max(0.0f, (float)::sin(::llc::n2f2_t{inPS.WeightedPosition.x, inPS.WeightedPosition.z}.Length() * 1200 + constants.Time * 10));
	diffuseFactor			*= ::llc::max(0.0f, (float)::sin(::llc::n2f2_t{inPS.WeightedPosition.x, inPS.WeightedPosition.y}.Length() * 1200 + constants.Time * 10));
	cnst float				nodeZ						= inPS.NodeConstants.NodeSize.z ? inPS.NodeConstants.NodeSize.z : 1;
	cnst float				randFactor					= ::llc::max(0.0f, (float)::sin(((inPS.WeightedPosition - inPS.NodeConstants.NodeSize * .5f).Length() - constants.Time * (.005f / nodeZ)) * ::llc::math_pi * 100));
	cnst ::llc::rgbaf		diffuse						= inPS.Material.Color.Diffuse;
	::llc::rgbaf			materialColor				= diffuse * 2.0f;
	if(markCenter)
		materialColor		= {materialColor.r + ::llc::max(0.0f, diffuse.b * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.g * randFactor), materialColor.g + ::llc::max(0.0f, diffuse.r * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.b * randFactor), materialColor.b + ::llc::max(0.0f, diffuse.g * diffuseFactor * 2) + ::llc::max(0.0f, diffuse.r * randFactor), ::llc::max(diffuse.a * diffuseFactor * 4, .25f)};
	else
		materialColor.a	= diffuse.a * diffuseFactor * (1.0f - ::abs(inPS.WeightedUV.y - .5f) * 2);
	materialColor			+= materialColor * randFactor;
	outputPixel				= materialColor.Clamp();
	return 0;
}

llc::err_t   llc::psSun
	( cnst ::llc::SEngineSceneConstants & constants
	, cnst ::llc::SPSIn & inPS
	, ::llc::bgra & outputPixel
	) {
	::llc::n2f2_t			relativeToCenter			= inPS.WeightedUV - ::llc::n2f2_t{.5f, .5f};
	relativeToCenter.x		*= 2;
	cnst float				weightUV					= ::abs(::shaderRand(inPS.WeightedUV) * .75f) + ::abs((float)::sin(constants.Time) * .25f);
	cnst float				weightCenter				= ::abs(::shaderRand(relativeToCenter) * .75f) + ::abs((float)::sin(constants.Time) * .25f);
	cnst float				colorFactor				= ::abs(::shaderRand(inPS.WeightedUV * (float)::sin(constants.Time * 2))) + .5f;
	cnst ::llc::rgbaf		sampleColor				= ::shaderSample(inPS, inPS.WeightedUV * weightUV);
	cnst ::llc::rgbaf		randColor					= {1, .5f * weightCenter + .5f, .15f * weightCenter, 1};
	::llc::rgbaf			colorBody					= {sampleColor.r * .25f + sampleColor.r * ::abs((float)::sin(constants.Time)) + randColor.r, sampleColor.g * .25f + sampleColor.g * .25f * ::abs((float)::sin(constants.Time)) + randColor.g, sampleColor.b * .25f + randColor.b, inPS.Material.Color.Diffuse.a};
	cnst float				randWeight					= weightCenter * .25f;
	cnst float				markerRadius				= .05f;
	cnst bool				markY						= markerRadius >= .5f - relativeToCenter.y || markerRadius <= -.5f - relativeToCenter.y;
	cnst bool				markX						= relativeToCenter.LengthSquared() <= markerRadius * markerRadius || (relativeToCenter - ::llc::n2f2_t{1, 0}).LengthSquared() <= markerRadius * markerRadius || (relativeToCenter - ::llc::n2f2_t{-1, 0}).LengthSquared() <= markerRadius * markerRadius;
	cnst bool				markZ						= (relativeToCenter - ::llc::n2f2_t{.5f, 0}).LengthSquared() <= markerRadius * markerRadius || (relativeToCenter - ::llc::n2f2_t{-.5f, 0}).LengthSquared() <= markerRadius * markerRadius;
	::llc::rgbaf			surfaceColor				= markX ? ::llc::rgbaf{1, randWeight, randWeight, colorBody.a} : markY ? ::llc::rgbaf{randWeight, 1, randWeight, colorBody.a} : markZ ? ::llc::rgbaf{randWeight, randWeight, 1, colorBody.a} : colorBody;
	surfaceColor			*= colorFactor;
	surfaceColor.a			= inPS.Material.Color.Diffuse.a;
	outputPixel				= surfaceColor.Clamp();
	return 0;
}

::llc::err_t llc::psTerrestrial(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) { outputPixel = ::shaderPlanet(constants, inPS); return 0; }
::llc::err_t llc::psEarth(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) {
	cnst ::llc::n3f2_t		lightVecW					= (constants.LightPosition - inPS.WeightedPosition).Normalize();
	cnst float				lightFactor					= (float)inPS.WeightedNormal.Normalized().Dot(lightVecW);
	cnst ::llc::rgbaf		dayTexture					= ::shaderSampleNearest(inPS, 0, inPS.WeightedUV);
	cnst ::llc::rgbaf		nightTexture				= ::shaderSampleNearest(inPS, 1, inPS.WeightedUV);
	cnst ::llc::rgbaf		dayColor					= dayTexture * ::llc::max(lightFactor, 0.0f);
	cnst float				nightFactor					= ::llc::max(-lightFactor, 0.0f);
	::llc::rgbaf			finalColor					= ::llc::interpolate_linear(dayColor, nightTexture, nightFactor);
	finalColor.a			= inPS.Material.Color.Diffuse.a;
	outputPixel				= finalColor.Clamp();
	return 0;
}
::llc::err_t llc::psGasGiant  (cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) { outputPixel = ::shaderPlanet(constants, inPS); return 0; }
::llc::err_t llc::psIceGiant  (cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) { outputPixel = ::shaderPlanet(constants, inPS); return 0; }
::llc::err_t llc::psDwarf     (cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) { outputPixel = ::shaderPlanet(constants, inPS); return 0; }
::llc::err_t llc::psMassiveSolid(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) { outputPixel = ::shaderPlanet(constants, inPS); return 0; }

::llc::err_t llc::psCloud(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) {
	cnst ::llc::rgbaf		cloudColor					= ::shaderSampleNearest(inPS, 0, inPS.WeightedUV);
	cnst ::llc::rgbaf		cloudMask					= ::shaderSampleNearest(inPS, 1, inPS.WeightedUV);
	cnst ::llc::n3f2_t		lightDelta					= constants.LightPosition - inPS.WeightedPosition;
	cnst double				lightDistance				= lightDelta.Length();
	cnst ::llc::n3f2_t		lightVecW					= lightDelta.Normalized();
	cnst float				diffuseFactor				= ::llc::max(0.0f, (float)inPS.WeightedNormal.Normalized().Dot(lightVecW));
	cnst double				attenuation					= 1.0 + .001 * lightDistance + .001 * lightDistance * lightDistance;
	cnst ::llc::rgbaf		ambientLight				= {.05f, .05f, .07f, 1};
	::llc::rgbaf			finalColor					= cloudColor * (ambientLight + ::llc::rgbaf{1, 1, 1, 1} * (diffuseFactor / attenuation));
	finalColor.a			= (1.0f - cloudMask.r) * inPS.Material.Color.Diffuse.a;
	outputPixel				= finalColor.Clamp();
	return 0;
}
::llc::err_t llc::psClouds(cnst ::llc::SEngineSceneConstants & constants, cnst ::llc::SPSIn & inPS, ::llc::bgra & outputPixel) {
	return ::llc::psCloud(constants, inPS, outputPixel);
}

llc::err_t   llc::psBackgroundMilkyWay
	( cnst ::llc::SEngineSceneConstants & constants
	, cnst ::llc::SPSIn & inPS
	, ::llc::bgra & outputPixel
	) {
	cnst ::llc::rgbaf		materialColor				= ::shaderSample(inPS, inPS.WeightedUV);
	cnst ::llc::rgbaf		cubicColor					= materialColor * materialColor * materialColor * materialColor;
	cnst float				randWeight					= .5f + .5f * ::shaderRand(inPS.WeightedUV);
	cnst float				randWaveR					= .5f + .5f * ::shaderRand(inPS.WeightedUV * (float)::sin(constants.Time));
	cnst float				randWaveG					= .5f + .5f * ::shaderRand(inPS.WeightedUV * (float)::sin(constants.Time) * 2);
	cnst float				randWaveB					= .5f + .5f * ::shaderRand(inPS.WeightedUV * (float)::sin(constants.Time) * 3);
	cnst float				colorFactor				= ::abs(randWaveR - randWeight);
	if(colorFactor > .2f)
		return 0;
	cnst float				nodeZ						= inPS.NodeConstants.NodeSize.z ? inPS.NodeConstants.NodeSize.z : 1;
	cnst ::llc::n2f2_t		scaledUV					= {inPS.WeightedUV.x * inPS.NodeConstants.NodeSize.x, inPS.WeightedUV.y * nodeZ};
	cnst float				randFactor					= .25f + ::llc::max(0.0f, (float)::sin(((scaledUV - ::llc::n2f2_t{inPS.NodeConstants.NodeSize.x * .5f, nodeZ * .5f}).Length() - constants.Time * (.005f / nodeZ)) * ::llc::math_pi * 100));
	cnst ::llc::rgbaf		randWaveColor				= {::llc::max(0.0f, randWaveR * .95f), ::llc::max(0.0f, randWaveG * .50f), ::llc::max(0.0f, randWaveB * .125f), 1};
	::llc::rgbaf			finalColor					= cubicColor * cubicColor * randWaveColor * randFactor * 4.0f + cubicColor * colorFactor;
	finalColor.a			= ::llc::max(finalColor.r, ::llc::max(finalColor.g, finalColor.b)) * inPS.Material.Color.Diffuse.a;
	outputPixel				= finalColor.Clamp();
	return 0;
}

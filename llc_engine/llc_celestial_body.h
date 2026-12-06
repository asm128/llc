#include "llc_json.h"
#include "llc_orbit.h"

#ifndef LLC_CELESTIAL_BODY_2379
#define LLC_CELESTIAL_BODY_2379

namespace llc
{
#pragma pack(push, 1)
	GDEFINE_ENUM_TYPE(CELESTIAL_BODY, ::llc::u0_t);
	GDEFINE_ENUM_VALUE(CELESTIAL_BODY, System	, 0);
	GDEFINE_ENUM_VALUE(CELESTIAL_BODY, Orbit	, 1);
	GDEFINE_ENUM_VALUE(CELESTIAL_BODY, Star		, 2);
	GDEFINE_ENUM_VALUE(CELESTIAL_BODY, Planet	, 3);
	GDEFINE_ENUM_VALUE(CELESTIAL_BODY, Moon		, 4);
	//GDEFINE_ENUM_VALUE(CELESTIAL_BODY, Asteroid	, 5);
	//GDEFINE_ENUM_VALUE(CELESTIAL_BODY, Comet		, 6);

	GDEFINE_ENUM_TYPE (PLANET_TYPE, ::llc::u0_t);
	GDEFINE_ENUM_VALUE(PLANET_TYPE, Dwarf		, 0);
	GDEFINE_ENUM_VALUE(PLANET_TYPE, Terrestrial	, 1);
	GDEFINE_ENUM_VALUE(PLANET_TYPE, GasGiant	, 2);
	GDEFINE_ENUM_VALUE(PLANET_TYPE, IceGiant	, 3);
	GDEFINE_ENUM_VALUE(PLANET_TYPE, MassiveSolid, 4);

	stct SDetailStar {
		float			SurfaceGravity			= {};	// 274.0		// (eq.) (m/s2)		// 5
		float			CentralPressure			= {};	// 2.477		// x 1011	bar		// 15
		float			CentralDensity			= {};	// 1.622		// x 105	kg/m3	// 17
		float			Luminosity				= {};	// 382.8		// (1024 J/s)		// 11
		float			SurfaceEmission			= {};	// 62.94		// (106 J/m2s)		//
		::llc::u2_t		MeanDensity				= {};	// 1408		// (kg/m3)			//
		::llc::u2_t		Gm						= {};	// 132712		// (x 106 km3/s2)	// 1
		::llc::u2_t		Volume					= {};	// 1412000	// (1012 km3)		//
		::llc::u2_t		VolumetricMeanRadius	= {};	// 695700		// (km)				// 3
		float			Ellipticity				= {};	// 0.00005						// 7
		float			MomentOfInertia			= {};	// 0.070		// (I/MR2)			//
		float			VisualMagnitude			= {};	// -26.74		// V(1,0)			// 9
		float			AbsoluteMagnitude		= {};	// 4.83							//
		::llc::u2_t		MassConversionRate		= {};	// 4260		// (106 kg/s)		//
		float			MeanEnergyProduction	= {};	// 0.1925		// (10-3 J/kg s)	// 13
		float			CentralTemperature		= {};	// 1.571		// x 107	K		//
	};

	stct SDetailPlanet {
		float			Gravity					= {};	// 3.7		// (m/s^2)		// 3
		::llc::u2_t		SurfacePressure			= {};	// 0			// (Bars)		//
		::llc::u2_t		Density					= {};	// 5427		// (kg/m3)		//
		::llc::u2_t		MeanTemperature			= {};	// 167		// (Celsius)	// 15
		::llc::u2_t		NumberOfMoons			= {};	// 0			// 				// 17
		float			RadiusPolar				= {};	// (km)						//
		float			RadiusEquatorial		= {};	// (km)						// 21
		float			Perihelion				= {};	// 46.0		// (10^6 km)	//
		float			Aphelion				= {};	// 69.8		// (10^6 km)	// 9
		float			LengthOfDay				= {};	//
		bool			RingSystem				= {};	// false						//
		bool			GlobalMagneticField		= {};	// true						// 19
		PLANET_TYPE		Subtype					= {};
	};

	stct SCelestialBody : public SOrbiter {
		float			Mass					= {}; // 0.330		// (10^24 kg)	//
		::llc::u2_t		Diameter				= {}; // 4879		// (km)			// 1
		float			OrbitalVelocity			= {}; // 47.4		// (km/s)		// 11
		float			OrbitalEccentricity		= {}; // 0.205						// 13
		float			EscapeVelocity			= {}; // 4.3		// (km/s)		//
		union UBody {
			SDetailPlanet	Planet	;
			SDetailStar		Star	;
		}				Detail					= {};
	};
#pragma pack(pop)

	stxp	size_t	s0						= sizeof(SDetailPlanet);
	stxp	size_t	s1						= sizeof(SDetailStar);

	::llc::err_t	loadStar				(::llc::SDetailStar    & body, cnst ::llc::SJSONReader & jsonData, ::llc::s2_t jsonIndexStellarBody);
	::llc::err_t	loadPlanet				(::llc::SDetailPlanet  & body, cnst ::llc::SJSONReader & jsonData, ::llc::s2_t jsonIndexStellarBody);
	::llc::err_t	loadCelestialBody		(::llc::SCelestialBody & body, ::llc::CELESTIAL_BODY type, cnst ::llc::SJSONReader & jsonData, ::llc::s2_t jsonIndexStellarBody);
	::llc::err_t	printStar				(cnst ::llc::SDetailStar    & body);
	::llc::err_t	printPlanet				(cnst ::llc::SDetailPlanet  & body);
	::llc::err_t	printCelestialBody		(cnst ::llc::SCelestialBody & body, ::llc::CELESTIAL_BODY type);

	CELESTIAL_BODY	bodyTypeFromString		(::llc::vcst_t bodyType);
	PLANET_TYPE		bodySubtypeFromString	(::llc::vcst_t bodyType);
} // namespace

#endif // LLC_CELESTIAL_BODY
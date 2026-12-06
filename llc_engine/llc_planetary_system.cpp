#include "llc_planetary_system.h"

llc::err_t   llc::planetarySystemSetup	(::llc::SPlanetarySystem & planetarySystem, ::llc::vcst_t jsonFilePath) { 
	::llc::SJSONFile			jsonFile					= {};
	if_fail_fe(llc::jsonFileRead(jsonFile, jsonFilePath));
	return ::llc::planetarySystemSetup(planetarySystem, jsonFile.Reader);
}

llc::err_t   llc::planetarySystemSetup	(::llc::SPlanetarySystem & solarSystem, cnst ::llc::SJSONReader & jsonData) {
	::llc::aobj<vcst_t>				stellarBodyNames			= {};
	::llc::as2_t					stellarBodyIndices;
	if_fail_fe(llc::jsonObjectKeyList(jsonData, 0, stellarBodyIndices, stellarBodyNames));
	cnst ::llc::view<vcst_c>		jsonView					= jsonData.Reader.View;
	::llc::aobj<vcst_t>				bodyParentNames;

	::llc::s2_t							iFurthest					= 0;
	float							fFurthest					= 0;

	for(::llc::u2_t iPlanet = 0; iPlanet < stellarBodyIndices.size(); ++iPlanet) {
		cnst ::llc::s2_t				jsonIndexStellarBody		= stellarBodyIndices[iPlanet];
		::llc::s2_t						indexProperty;
		cnst auto					loadStringProperty			= [&jsonData, &jsonView, jsonIndexStellarBody](::llc::aobj<::llc::vcst_t> & values, ::llc::vcst_t propertyName) -> ::llc::err_t {
			::llc::s2_t					indexValue;
			if_failed(indexValue = ::llc::jsonObjectValueGet(jsonData, jsonIndexStellarBody + 2, propertyName))
				return values.push_back({});
			return values.push_back(::llc::label(jsonView[indexValue]));
		};

		if_failed(indexProperty = ::llc::jsonObjectValueGet(jsonData, jsonIndexStellarBody + 2, "parent")) {
			if_fail_fe(bodyParentNames.push_back({}));
		}
		else
			if_fail_fe(bodyParentNames.push_back(::llc::label(jsonView[indexProperty])));
		
		// Load planet properties.
		if_fail_cw(indexProperty = ::llc::jsonObjectValueGet(jsonData, jsonIndexStellarBody + 2, "type")); // ?? no type? shouldn't happen

		cnst ::llc::vcst_t			strType						= jsonData.Reader.View[indexProperty]; 
		cnst ::llc::CELESTIAL_BODY	bodyType					= ::llc::bodyTypeFromString(strType);
		::llc::SCelestialBody		bodyProperties				= {};
		if_fail_cw(::llc::loadCelestialBody(bodyProperties, bodyType, jsonData, jsonIndexStellarBody + 2));
		if(fFurthest < bodyProperties.Orbit.Radius) {
			fFurthest				= bodyProperties.Orbit.Radius;
			iFurthest				= iPlanet;
		}
		if_fail_fe(solarSystem.Type.push_back(bodyType));
		if_fail_fe(solarSystem.Body.push_back(::llc::label(stellarBodyNames[iPlanet]), bodyProperties));
		if_fail_fe(loadStringProperty(solarSystem.ImageColor		, "image_color"));
		if_fail_fe(loadStringProperty(solarSystem.ImageLight		, "image_light"));
		if_fail_fe(loadStringProperty(solarSystem.ImageCloudColor	, "image_cloud_color"));
		if_fail_fe(loadStringProperty(solarSystem.ImageCloudAlpha	, "image_cloud_alpha"));
		if_fail_fe(loadStringProperty(solarSystem.Shader			, "shader"));
	}

	for(::llc::u2_t iPlanet = 0; iPlanet < solarSystem.Body.Keys.size(); ++iPlanet)
		if_fail_fe(solarSystem.Parent.push_back(solarSystem.Body.Keys.find(bodyParentNames[iPlanet])));

	return iFurthest;
}

#include "llc_raster_lh.h"

#ifndef LLC_ATMEL

#include <algorithm>

llc::err_t   llc::pixelBlend			(::llc::g8bgra pixels, ::llc::n2s1_t position, ::llc::bgra color)	{
	if( (position.x >= 0 && position.x < (::llc::s2_t)pixels.metrics().x)
	 && (position.y >= 0 && position.y < (::llc::s2_t)pixels.metrics().y)
	) {
		::llc::bgra					& targetPixel	= pixels[position.y][position.x];
		::llc::rgbaf				srcPixel		= targetPixel;
		targetPixel				= ::llc::interpolate_linear(srcPixel, ::llc::rgbaf(color), color.a / 255.0f);
		return 1;
	}
	return 0;
}

llc::err_t   llc::setPixel			(::llc::g8bgra pixels, ::llc::n2s1_t position, ::llc::bgra color)	{
	if( (position.x >= 0 && position.x < (::llc::s2_t)pixels.metrics().x)
	 && (position.y >= 0 && position.y < (::llc::s2_t)pixels.metrics().y)
	) {
		::llc::bgra					& targetPixel = pixels[position.y][position.x];
		targetPixel				= {color.b, color.g, color.r, (u0_t)::llc::clamped(targetPixel.a + (::llc::u2_t)color.a, 0U, 255U)};
		return 1;
	}
	return 0;
}

llc::err_t   llc::drawRectangle		(::llc::g8bgra pixels, ::llc::rect2<::llc::s1_t> rectangle, ::llc::bgra color)	{
	::llc::s2_t						countPixels				= 0;
	for(::llc::s1_t y = 0; y < (::llc::s1_t)rectangle.Size.y; ++y)
	for(::llc::s1_t x = 0; x < (::llc::s1_t)rectangle.Size.x; ++x)
		countPixels += ::llc::setPixel(pixels, {(::llc::s1_t)(rectangle.Offset.x + x), (::llc::s1_t)(rectangle.Offset.y + y)}, color);
	return countPixels;
}

llc::err_t   llc::drawCircle			(::llc::g8bgra pixels, ::llc::circle<::llc::s1_t> circle, ::llc::bgra color)	{
	::llc::s2_t						countPixels				= 0;
	for(::llc::s1_t y = (::llc::s1_t)-circle.Radius; y < (::llc::s1_t)circle.Radius; ++y)
	for(::llc::s1_t x = (::llc::s1_t)-circle.Radius; x < (::llc::s1_t)circle.Radius; ++x) {
		::llc::n2s1_t				position			= {x, y};
		if(position.Length() <= circle.Radius)
			countPixels += ::llc::setPixel(pixels, {::llc::s1_t(circle.Center.x + x), ::llc::s1_t(circle.Center.y + y)}, color);
	}
	return countPixels;
}

// https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm
llc::err_t   llc::drawLine       	(::llc::g8bgra pixels, ::llc::line2s1_t line, ::llc::bgra color)	{
	::llc::s2_t						countPixels				= 0;
	::llc::s2_t						dx						= (::llc::s2_t)fabs(line.B.x - line.A.x);
	::llc::s2_t						sx						= (::llc::s2_t)line.A.x < line.B.x ? 1 : -1;
	::llc::s2_t						dy						= (::llc::s2_t)-fabs(line.B.y - line.A.y);
	::llc::s2_t						sy						= (::llc::s2_t)line.A.y < line.B.y ? 1 : -1;
	::llc::s2_t						err						= dx + dy;  /* error value e_xy */
	while (true) {   /* loop */
		if (line.A.x == line.B.x && line.A.y == line.B.y)
			break;
		::llc::s2_t						e2						= 2 * err;
		if (e2 >= dy) {
			err						+= dy; /* e_xy+e_x > 0 */
			line.A.x				+= (::llc::s1_t)sx;
			countPixels += setPixel(pixels, {line.A.x, line.A.y}, color);
		}
		if (e2 <= dx) { /* e_xy+e_y < 0 */
			err						+= dx;
			line.A.y				+= (::llc::s1_t)sy;
			countPixels += setPixel(pixels, {line.A.x, line.A.y}, color);
		}

	}
	return countPixels;
}


// https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm
llc::err_t   llc::drawLine       	(cnst ::llc::n2u1_t offscreenMetrics, ::llc::line2s1_t line, ::llc::apod<::llc::n2s1_t> & pixelCoords)	{
	::llc::s2_t						dx						= (::llc::s2_t)fabs(line.B.x - line.A.x);
	::llc::s2_t						sx						= (::llc::s2_t)line.A.x < line.B.x ? 1 : -1;
	::llc::s2_t						dy						= (::llc::s2_t)-fabs(line.B.y - line.A.y );
	::llc::s2_t						sy						= (::llc::s2_t)line.A.y < line.B.y ? 1 : -1;
	::llc::s2_t						err						= dx + dy;  /* error value e_xy */
	pixelCoords.push_back({line.A.x, line.A.y});
	while (true) {   /* loop */
		if (line.A.x == line.B.x && line.A.y == line.B.y)
			break;
		::llc::s2_t						e2						= 2 * err;
		if (e2 >= dy) {
			err						+= dy; /* e_xy+e_x > 0 */
			line.A.x				+= (::llc::s1_t)sx;
			if( line.A.x >= 0 && line.A.x < (::llc::s2_t)offscreenMetrics.x
			 && line.A.y >= 0 && line.A.y < (::llc::s2_t)offscreenMetrics.y
			)
				pixelCoords.push_back({line.A.x, line.A.y});

		}
		if (e2 <= dx) { /* e_xy+e_y < 0 */
			err						+= dx;
			line.A.y				+= (::llc::s1_t)sy;
			if( line.A.x >= 0 && line.A.x < (::llc::s2_t)offscreenMetrics.x
			 && line.A.y >= 0 && line.A.y < (::llc::s2_t)offscreenMetrics.y
			)
				pixelCoords.push_back({line.A.x, line.A.y});
		}

	}
	return 0;
}


// https://en.wikipedia.org/wiki/Bresenham%27s_line_algorithm
llc::err_t   llc::drawLine
	( cnst ::llc::n2u1_t		offscreenMetrics
	, cnst ::llc::line3f2_t		& lineFloat
	, ::llc::apod<::llc::n3f2_t>	& pixelCoords
	, ::llc::grid<::llc::u2_t>	depthBuffer
	) {
	::llc::line2s2_t				line					= {{(::llc::s2_t)lineFloat.A.x, (::llc::s2_t)lineFloat.A.y}, {(::llc::s2_t)lineFloat.B.x, (::llc::s2_t)lineFloat.B.y}};
	::llc::s2_t						xDiff					= (::llc::s2_t)fabs(line.B.x - line.A.x);
	::llc::s2_t						yDiff					= (::llc::s2_t)-fabs(line.B.y - line.A.y);
	::llc::s2_t						sx						= (::llc::s2_t)line.A.x < line.B.x ? 1 : -1;
	::llc::s2_t						sy						= (::llc::s2_t)line.A.y < line.B.y ? 1 : -1;
	::llc::s2_t						err						= xDiff + yDiff;  /* error value e_xy */

	bool						yAxis					= fabs(yDiff) > xDiff;
	::llc::vu2_t					depthBufferRow			= {};
	if( line.A.x >= 0 && line.A.x < (::llc::s2_t)offscreenMetrics.x
	 && line.A.y >= 0 && line.A.y < (::llc::s2_t)offscreenMetrics.y
	 && lineFloat.A.z >= 0 && lineFloat.A.z <= 1
	) {
		depthBufferRow			= depthBuffer[line.A.y];
		::llc::u2_t					& depthCell				= depthBufferRow[line.A.x];
		::llc::u2_t					intZ					= ::llc::u2_t((double)0xFFFFFFFU * lineFloat.A.z);
		if( depthCell > intZ ) {
			depthCell				= intZ;
			//pixelCoords.push_back({(::llc::s2_t)line.A.x, (::llc::s2_t)line.A.y});
			pixelCoords.push_back(lineFloat.A);
		}
	}

	//bool								outside				= true;
	cnst double				factorUnit				= 1.0 / (yAxis ? fabs(yDiff) : xDiff);
	while (true) {   /* loop */
		if (line.A.x == line.B.x && line.A.y == line.B.y)
			break;
		::llc::s2_t						e2						= 2 * err;
		if (e2 >= yDiff) {
			err						+= yDiff; /* e_xy+e_x > 0 */
			line.A.x				+= sx;
			if( line.A.x >= 0 && line.A.x < (::llc::s2_t)offscreenMetrics.x
			 && line.A.y >= 0 && line.A.y < (::llc::s2_t)offscreenMetrics.y
			) {
				depthBufferRow			= depthBuffer[line.A.y];
				cnst double				factor					= 1.0 / (yAxis ? factorUnit * line.A.y : factorUnit * line.A.x);
				cnst double				finalZ					= ::llc::interpolate_linear(lineFloat.A.z, lineFloat.B.z, factor);// lineFloat.B.z * factor + (lineFloat.A.z * (1.0 - factor));
				if (finalZ <= 0 || finalZ >= 1)
					continue;
				cnst ::llc::u2_t				intZ					= ::llc::u2_t(0xFFFFFFFU * finalZ);
				::llc::u2_t					& depthCell				= depthBufferRow[line.A.x];
				if(depthCell <= intZ)
					continue;

				depthCell				= intZ;
				pixelCoords.push_back({(float)line.A.x, (float)line.A.y, (float)finalZ});
			}
			//else
			//	outside							= true;
		}
		if (e2 <= xDiff) { /* e_xy+e_y < 0 */
			err						+= xDiff;
			line.A.y				+= sy;
			if( line.A.x >= 0 && line.A.x < (::llc::s2_t)offscreenMetrics.x
			 && line.A.y >= 0 && line.A.y < (::llc::s2_t)offscreenMetrics.y
			) {
				depthBufferRow					= depthBuffer[line.A.y];
				cnst double				factor					= 1.0 / (yAxis ? factorUnit * line.A.y : factorUnit * line.A.x);
				cnst double				finalZ					= ::llc::interpolate_linear(lineFloat.A.z, lineFloat.B.z, factor);// lineFloat.B.z * factor + (lineFloat.A.z * (1.0 - factor));
				if (finalZ <= 0 || finalZ >= 1)
					continue;
				cnst ::llc::u2_t				intZ					= ::llc::u2_t(0xFFFFFFFU * finalZ);
				::llc::u2_t					& depthCell				= depthBufferRow[line.A.x];
				if(depthCell <= intZ)
					continue;

				depthCell				= intZ;
				pixelCoords.push_back({(float)line.A.x, (float)line.A.y, (float)finalZ});
			}
			//else
			//	outside					= true;
		}

	}
	return 0;
}

//https://fgiesen.wordpress.com/2013/02/08/triangle-rasterization-in-practice/
sttc	double		orient2d		(cnst ::llc::line2s1_t & segment, cnst ::llc::n2s1_t & point)	{ return (segment.B.x - segment.A.x) * (point.y - (double)segment.A.y) - (segment.B.y - segment.A.y) * (point.x - (double)segment.A.x); }
//sttc	double		orient2d		(cnst ::llc::line3s1_t & segment, cnst ::llc::n2s1_t & point)	{ return (segment.B.x - segment.A.x) * (point.y - (double)segment.A.y) - (segment.B.y - segment.A.y) * (point.x - (double)segment.A.x); }
//sttc	double		orient2d		(cnst ::llc::line3f2_t & segment, cnst ::llc::n2s1_t & point)	{ return (segment.B.x - segment.A.x) * (point.y - (double)segment.A.y) - (segment.B.y - segment.A.y) * (point.x - (double)segment.A.x); }
sttc	double		orient2d		(cnst ::llc::line2f2_t & segment, cnst ::llc::n2s1_t & point)	{ return (segment.B.x - segment.A.x) * (point.y - (double)segment.A.y) - (segment.B.y - segment.A.y) * (point.x - (double)segment.A.x); }
sttc	double		orient2d		(cnst ::llc::n3f2_t & start, cnst ::llc::n2f2_t & edge, cnst ::llc::n2s1_t & point)	{ return edge.x * (point.y - (double)start.y) - edge.y * (point.x - (double)start.x); }

tplt <tpnm _tValue>	_tValue	max3		(_tValue & a, _tValue & b, _tValue & c)			{ return ::std::max(::std::max(a, b), c); }
tplt <tpnm _tValue>	_tValue	min3		(_tValue & a, _tValue & b, _tValue & c)			{ return ::std::min(::std::min(a, b), c); }

llc::err_t   llc::drawTriangle		(::llc::g8bgra pixels, cnst ::llc::tri2<::llc::s1_t> & triangle, ::llc::bgra color){
	// Compute triangle bounding box
	::llc::s1_t						minX					= ::min3(triangle.A.x, triangle.B.x, triangle.C.x);
	::llc::s1_t						minY					= ::min3(triangle.A.y, triangle.B.y, triangle.C.y);
	::llc::s1_t						maxX					= ::max3(triangle.A.x, triangle.B.x, triangle.C.x);
	::llc::s1_t						maxY					= ::max3(triangle.A.y, triangle.B.y, triangle.C.y);

	// Clip against screen bounds
	minX							= ::std::max(minX, (::llc::s1_t)0);
	minY							= ::std::max(minY, (::llc::s1_t)0);
	maxX							= ::std::min(maxX, ::llc::s1_t(::llc::s1_t(pixels.metrics().x)	- 1));
	maxY							= ::std::min(maxY, ::llc::s1_t(::llc::s1_t(pixels.metrics().y)	- 1));

	// Rasterize
	::llc::s2_t						countPixels				= 0;
	::llc::n2s1_t				p;
	for (p.y = minY; p.y <= maxY; ++p.y) 
	for (p.x = minX; p.x <= maxX; ++p.x) {
		// Determine barycentric coordinates
		double						w0						= ::orient2d({triangle.B, triangle.C}, p);
		double						w1						= ::orient2d({triangle.C, triangle.A}, p);
		double						w2						= ::orient2d({triangle.A, triangle.B}, p);
		// If p is on or inside all edges, render pixel.
		if (w0 < 0 || w1 < 0 || w2 < 0)
			continue;
		countPixels += ::llc::setPixel(pixels, p, color);
	}
	return countPixels;
}

llc::err_t   llc::drawTriangle
	( cnst ::llc::n2u2_t			targetSize
	, cnst ::llc::tri3f2_t			& triangle
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& proportions
	, ::llc::grid<::llc::u2_t>		depthBuffer
	)	{
	// Compute triangle bounding box
	::llc::s1_t						minX					= (::llc::s1_t)::min3(triangle.A.x, triangle.B.x, triangle.C.x);
	::llc::s1_t						minY					= (::llc::s1_t)::min3(triangle.A.y, triangle.B.y, triangle.C.y);
	::llc::s1_t						maxX					= (::llc::s1_t)::max3(triangle.A.x, triangle.B.x, triangle.C.x);
	::llc::s1_t						maxY					= (::llc::s1_t)::max3(triangle.A.y, triangle.B.y, triangle.C.y);

	// Clip against screen bounds
	minX					= ::std::max(minX, (::llc::s1_t)0);
	minY					= ::std::max(minY, (::llc::s1_t)0);
	maxX					= ::std::min(maxX, (::llc::s1_t)((::llc::s2_t)targetSize.x - 1));
	maxY					= ::std::min(maxY, (::llc::s1_t)((::llc::s2_t)targetSize.y - 1));

	// Rasterize
	cnst ::llc::n2f2_t			edgeBC					= {triangle.C.x - triangle.B.x, triangle.C.y - triangle.B.y};
	cnst ::llc::n2f2_t			edgeCA					= {triangle.A.x - triangle.C.x, triangle.A.y - triangle.C.y};
	cnst ::llc::n2f2_t			edgeAB					= {triangle.B.x - triangle.A.x, triangle.B.y - triangle.A.y};
	::llc::n2s1_t				p;
	for (p.y = minY; p.y <= maxY; ++p.y)
	for (p.x = minX; p.x <= maxX; ++p.x) {
		// Determine barycentric coordinates
		double						w0						= ::orient2d(triangle.B, edgeBC, p);
		double						w1						= ::orient2d(triangle.C, edgeCA, p);
		double						w2						= ::orient2d(triangle.A, edgeAB, p);
		// If p is on or inside all edges, render pixel.
		if (w0 < 0 || w1 < 0 || w2 < 0)
			continue;

		double						proportionABC			= w0 + w1 + w2;
		if(proportionABC == 0)
			continue;
		double						proportionA				= w0 / proportionABC;
		double						proportionB				= w1 / proportionABC;
		double						proportionC				= 1.0 - (proportionA + proportionB);

		// Calculate interpolated depth
		double						finalZ					= triangle.A.z * proportionA;
		finalZ					+= triangle.B.z * proportionB;
		finalZ					+= triangle.C.z * proportionC;
		if(finalZ >= 1.0 || finalZ <= 0)
			continue;

		::llc::u2_t					intZ					= ::llc::u2_t(0xFFFFFFFU * finalZ);
		::llc::u2_t					& currentDepth			= depthBuffer[p.y][p.x];
		if(currentDepth <= intZ)
			continue;

		currentDepth			= intZ;
		pixelCoords.push_back(p.s1());
		proportions.push_back({(float)proportionA, (float)proportionB, (float)proportionC});

	}
	return 0;
}

llc::err_t   llc::drawTriangle
	( cnst ::llc::n2u2_t			targetSize
	, cnst ::llc::tri2f2_t			& triangle
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& proportions
	)	{
	// Compute triangle bounding box
	::llc::s1_t						minX					= (::llc::s1_t)::min3(triangle.A.x, triangle.B.x, triangle.C.x);
	::llc::s1_t						minY					= (::llc::s1_t)::min3(triangle.A.y, triangle.B.y, triangle.C.y);
	::llc::s1_t						maxX					= (::llc::s1_t)::max3(triangle.A.x, triangle.B.x, triangle.C.x);
	::llc::s1_t						maxY					= (::llc::s1_t)::max3(triangle.A.y, triangle.B.y, triangle.C.y);

	// Clip against screen bounds
	minX					= ::std::max(minX, (::llc::s1_t)0);
	minY					= ::std::max(minY, (::llc::s1_t)0);
	maxX					= ::std::min(maxX, (::llc::s1_t)((::llc::s2_t)targetSize.x - 1));
	maxY					= ::std::min(maxY, (::llc::s1_t)((::llc::s2_t)targetSize.y - 1));

	// Rasterize
	::llc::n2s1_t p;
	for (p.y = minY; p.y <= maxY; ++p.y)
	for (p.x = minX; p.x <= maxX; ++p.x) {
		// Determine barycentric coordinates
		double						w0						= ::orient2d({triangle.B, triangle.C}, p);
		double						w1						= ::orient2d({triangle.C, triangle.A}, p);
		double						w2						= ::orient2d({triangle.A, triangle.B}, p);
		// If p is on or inside all edges, render pixel.
		if (w0 < 0 || w1 < 0 || w2 < 0)
			continue;

		double						proportionABC			= w0 + w1 + w2;
		if(proportionABC == 0)
			continue;
		double						proportionA				= w0 / proportionABC;
		double						proportionB				= w1 / proportionABC;
		double						proportionC				= 1.0 - (proportionA + proportionB);

		pixelCoords.push_back(p.s1());
		proportions.push_back({(float)proportionA, (float)proportionB, (float)proportionC});

	}
	return 0;
}

llc::err_t   llc::drawPixels
	( ::llc::g8bgra		targetPixels
	, cnst ::llc::tri3f2_t				& triangleWorld
	, cnst ::llc::n3f2_t				& normal
	, cnst ::llc::tri2f2_t				& triangleTexCoords
	, cnst ::llc::n3f2_t				& lightVector
	, ::llc::apod<::llc::n2s1_t>			& pixelCoords
	, ::llc::apod<::llc::trif2_t>		& pixelVertexWeights
	, ::llc::gc8bgra					textureImage
	, ::llc::apod<::llc::n3f2_t>			& lightPoints
	, ::llc::a8bgra			& lightColors
	, cnst ::llc::function<::llc::err_t(::llc::g8bgra targetPixels, cnst ::llc::n2s1_t & pixelCoord, cnst ::llc::bgra & color)> & funcSetPixel
	) {
	cnst ::llc::n2f2_t			imageUnit				= {textureImage.metrics().x - 0.000001f, textureImage.metrics().y - 0.000001f};
	double						lightFactorDirectional	= normal.Dot(lightVector);
	(void)lightFactorDirectional;
	::llc::s2_t						countPixels				= 0;
	for(::llc::u2_t iPixelCoord = 0; iPixelCoord < pixelCoords.size(); ++iPixelCoord) {
		::llc::n2s1_t				pixelCoord				= pixelCoords		[iPixelCoord];
		cnst ::llc::trif2_t			& vertexWeights			= pixelVertexWeights[iPixelCoord];
		cnst ::llc::n2f2_t			texCoord				= ::llc::triangleWeight(vertexWeights, triangleTexCoords);
		cnst ::llc::n3f2_t			position				= ::llc::triangleWeight(vertexWeights, triangleWorld);
		cnst ::llc::rgbaf			texelColor				= textureImage.size() ? textureImage[(::llc::u2_t)(texCoord.y * imageUnit.y) % textureImage.metrics().y][(::llc::u2_t)(texCoord.x * imageUnit.x) % textureImage.metrics().x] : ::llc::bgra{::llc::GRAY};
		cnst ::llc::u2_t				countLights				= lightPoints.size();
		cnst ::llc::rgbaf			ambientPerLight			= countLights ? texelColor / (10.0 * countLights) : ::llc::rgbaf{};
		::llc::rgbaf				fragmentColor			= {};
		stxp	double				rangeLight				= 10.0;
		stxp	double				rangeLightSquared		= rangeLight * rangeLight;
		stxp	double				rangeUnit				= 1.0 / rangeLightSquared;
		for(::llc::u2_t iLight = 0; iLight < countLights; ++iLight) {
			cnst ::llc::n3f2_t			lightToPoint			= lightPoints[iLight] - position;
			cnst double				distanceToLight			= lightToPoint.LengthSquared();
			if(distanceToLight > rangeLightSquared)
				continue;
			fragmentColor			+= ambientPerLight;
			cnst double				lightFactor				= lightToPoint.Dot(normal);
			if(lightFactor <= 0)
				continue;
			cnst double				invAttenuation			= ::std::max(0.0, 1.0 - (distanceToLight * rangeUnit));
			fragmentColor			+= (texelColor * lightColors[iLight]) * (invAttenuation);
		}
		countPixels += funcSetPixel(targetPixels, pixelCoord, (texelColor * .2 + (texelColor * lightFactorDirectional).Clamp() + fragmentColor.Clamp()).Clamp());
	}
	return countPixels;
}

llc::err_t   llc::drawPixels
	( ::llc::g8bgra	targetPixels
	, cnst ::llc::tri3f2_t			& triangleWorld
	, cnst ::llc::n3f2_t			& normal
	, cnst ::llc::tri2f2_t			& triangleTexCoords
	, cnst ::llc::n3f2_t			& lightVector
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::gc8bgra	textureImage
	, ::llc::apod<::llc::n3f2_t>		& lightPoints
	, ::llc::a8bgra		& lightColors
	) {

	return llc::drawPixels(targetPixels, triangleWorld, normal, triangleTexCoords, lightVector, pixelCoords, pixelVertexWeights, textureImage, lightPoints, lightColors, setPixel);
}

llc::err_t   llc::drawQuadTriangle
	( cnst ::llc::n2u2_t			& targetSize
	, cnst ::llc::tri3f2_t		& triangleScreen
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::grid<::llc::u2_t>		depthBuffer
	) {
	return ::llc::drawTriangle(targetSize, triangleScreen, pixelCoords, pixelVertexWeights, depthBuffer);
}

llc::err_t   llc::drawQuadTriangle
	( cnst ::llc::n2u2_t			& targetSize
	, ::llc::tri3f2_t				triangle
	, cnst ::llc::m4f2_t			& matrixTransformVP
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::grid<::llc::u2_t>		depthBuffer
	) {
	::llc::transform(triangle, matrixTransformVP);
	if( triangle.A.z <= 0 || triangle.A.z >= 1
	 || triangle.B.z <= 0 || triangle.B.z >= 1
	 || triangle.C.z <= 0 || triangle.C.z >= 1
	)
		return 0;
	return ::llc::drawQuadTriangle(targetSize, triangle, pixelCoords, pixelVertexWeights, depthBuffer);
}

llc::err_t   llc::drawQuadTriangle
	( ::llc::g8bgra	targetPixels
	, cnst ::llc::SGeometryQuads	& geometry
	, cnst int						iTriangle
	, cnst ::llc::m4f2_t			& matrixTransform
	, cnst ::llc::m4f2_t			& matrixTransformVP
	, cnst ::llc::n3f2_t			& lightVector
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::gc8bgra	textureImage
	, ::llc::apod<::llc::n3f2_t>		& lightPoints
	, ::llc::a8bgra		& lightColors
	, ::llc::grid<::llc::u2_t>		depthBuffer
	) {
	return ::llc::drawQuadTriangle(targetPixels, geometry, iTriangle, matrixTransform, matrixTransformVP, lightVector, pixelCoords, pixelVertexWeights, textureImage, lightPoints, lightColors, depthBuffer, setPixel);
}

llc::err_t   llc::drawQuadTriangle
	( ::llc::g8bgra	targetPixels
	, cnst ::llc::SGeometryQuads	& geometry
	, cnst int						iTriangle
	, cnst ::llc::m4f2_t			& matrixTransform
	, cnst ::llc::m4f2_t			& matrixTransformVP
	, cnst ::llc::n3f2_t			& lightVector
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::gc8bgra	textureImage
	, ::llc::apod<::llc::n3f2_t>		& lightPoints
	, ::llc::a8bgra		& lightColors
	, ::llc::grid<::llc::u2_t>		depthBuffer
	, cnst ::llc::function<::llc::err_t(::llc::g8bgra targetPixels, cnst ::llc::n2s1_t & pixelCoord, cnst ::llc::bgra & color)> & funcSetPixel
	) {
	cnst ::llc::tri3f2_t		& triangle			= geometry.Triangles	[iTriangle];;
	cnst ::llc::tri2f2_t		& triangleTexCoords	= geometry.TextureCoords[iTriangle];
	cnst ::llc::n3f2_t			& normal			= geometry.Normals		[iTriangle / 2];
	::llc::drawQuadTriangle(targetPixels.metrics(), triangle, matrixTransformVP, pixelCoords, pixelVertexWeights, depthBuffer);
	cnst ::llc::n3f2_t			xnormal				= matrixTransform.TransformDirection(normal).Normalize();
	::llc::tri3f2_t				triangleWorld		= triangle;
	::llc::transform(triangleWorld, matrixTransform);
	return ::llc::drawPixels(targetPixels, triangleWorld, xnormal, triangleTexCoords, lightVector, pixelCoords, pixelVertexWeights, textureImage, lightPoints, lightColors, funcSetPixel);
}

llc::err_t   llc::drawQuadTriangle
	( ::llc::g8bgra	targetPixels
	, cnst ::llc::SGeometryQuads	& geometry
	, cnst int						iTriangle
	, cnst ::llc::m4f2_t			& matrixTransform
	, cnst ::llc::m4f2_t			& matrixTransformView
	, cnst ::llc::n3f2_t			& lightVector
	, cnst ::llc::bgra				color
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::grid<::llc::u2_t>		depthBuffer
	) {
	::llc::tri3f2_t				triangle			= geometry.Triangles	[iTriangle];
	::llc::n3f2_t				normal				= geometry.Normals		[iTriangle / 2];
	normal					= matrixTransform.TransformDirection(normal).Normalize();
	::llc::transform(triangle, matrixTransformView);
	if( triangle.A.z <= 0 || triangle.A.z >= 1
	 || triangle.B.z <= 0 || triangle.B.z >= 1
	 || triangle.C.z <= 0 || triangle.C.z >= 1
	)
		return 0;

	double						lightFactor			= normal.Dot(lightVector);

	::llc::s2_t						countPixels			= 0;
	::llc::drawTriangle(targetPixels.metrics(), triangle, pixelCoords, pixelVertexWeights, depthBuffer);
	for(::llc::u2_t iPixelCoord = 0; iPixelCoord < pixelCoords.size(); ++iPixelCoord) {
		::llc::n2s1_t				pixelCoord			= pixelCoords[iPixelCoord];
		countPixels += ::llc::setPixel(targetPixels, pixelCoord, (color * 0.1) + color * lightFactor);
	}
	return countPixels;
}

llc::err_t   llc::drawTriangle
	( ::llc::g8bgra	targetPixels
	, cnst ::llc::SGeometryTriangles	& geometry
	, cnst int						iTriangle
	, cnst ::llc::m4f2_t			& matrixTransform
	, cnst ::llc::m4f2_t			& matrixTransformView
	, cnst ::llc::n3f2_t			& lightVector
	, cnst ::llc::bgra				color
	, ::llc::apod<::llc::n2s1_t>		& pixelCoords
	, ::llc::apod<::llc::trif2_t>	& pixelVertexWeights
	, ::llc::grid<::llc::u2_t>		depthBuffer
	) {
	::llc::tri3f2_t				triangle			= geometry.Triangles	[iTriangle];
	cnst ::llc::tri3f2_t		& triangleNormals	= geometry.Normals		[iTriangle];
	::llc::transform(triangle, matrixTransformView);
	if( triangle.A.z <= 0 || triangle.A.z >= 1
	 || triangle.B.z <= 0 || triangle.B.z >= 1
	 || triangle.C.z <= 0 || triangle.C.z >= 1
	)
		return 0;

	::llc::drawTriangle(targetPixels.metrics(), triangle, pixelCoords, pixelVertexWeights, depthBuffer);
	::llc::s2_t						countPixels				= 0;
	for(::llc::u2_t iPixelCoord = 0; iPixelCoord < pixelCoords.size(); ++iPixelCoord) {
		cnst ::llc::n2s1_t			pixelCoord				= pixelCoords		[iPixelCoord];
		cnst ::llc::trif2_t			& vertexWeights			= pixelVertexWeights[iPixelCoord];
		::llc::n3f2_t				normal					= ::llc::triangleWeight(vertexWeights, triangleNormals);
		normal					= matrixTransform.TransformDirection(normal).Normalize();
		double						lightFactor				= normal.Dot(lightVector);
		countPixels += ::llc::setPixel(targetPixels, pixelCoord, color * lightFactor);
	}
	return countPixels;
}

llc::err_t   llc::drawTriangle
	( cnst ::llc::g8bgra	targetPixels
	, cnst ::llc::SGeometryTriangles	& geometry
	, cnst int							iTriangle
	, cnst ::llc::m4f2_t				& matrixTransform
	, cnst ::llc::m4f2_t				& matrixTransformView
	, cnst ::llc::n3f2_t				& lightVector
	, ::llc::apod<::llc::n2s1_t>			& pixelCoords
	, ::llc::apod<::llc::trif2_t>		& pixelVertexWeights
	, ::llc::gc8bgra	textureImage
	, ::llc::grid<::llc::u2_t>			depthBuffer
	) {
	::llc::tri3f2_t				triangle			= geometry.Triangles		[iTriangle];
	cnst ::llc::tri3f2_t		& triangleNormals	= geometry.Normals			[iTriangle];
	cnst ::llc::tri2f2_t		& triangleTexCoords	= geometry.TextureCoords	[iTriangle];
	::llc::transform(triangle, matrixTransformView);
	if( triangle.A.z <= 0 || triangle.A.z >= 1
	 || triangle.B.z <= 0 || triangle.B.z >= 1
	 || triangle.C.z <= 0 || triangle.C.z >= 1
	)
		return 0;

	::llc::s2_t						countPixels				= 0;
	::llc::drawTriangle(targetPixels.metrics(), triangle, pixelCoords, pixelVertexWeights, depthBuffer);
	cnst ::llc::n2f2_t			imageUnit				= {textureImage.metrics().x - 0.000001f, textureImage.metrics().y - 0.000001f};
	for(::llc::u2_t iPixelCoord = 0; iPixelCoord < pixelCoords.size(); ++iPixelCoord) {
		cnst ::llc::n2s1_t			pixelCoord				= pixelCoords		[iPixelCoord];
		cnst ::llc::trif2_t			& vertexWeights			= pixelVertexWeights[iPixelCoord];
		::llc::n3f2_t				normal					= ::llc::triangleWeight(vertexWeights, triangleNormals);
		normal					= matrixTransform.TransformDirection(normal).Normalize();

		double						lightFactor				= normal.Dot(lightVector);

		::llc::n2f2_t				texCoord				= triangleTexCoords.A * vertexWeights.A;
		texCoord				+= triangleTexCoords.B * vertexWeights.B;
		texCoord				+= triangleTexCoords.C * vertexWeights.C;
		::llc::bgra					texelColor				= textureImage[(::llc::u2_t)(texCoord.y * imageUnit.y)][(::llc::u2_t)(texCoord.x * imageUnit.x)];
		countPixels += ::llc::setPixel(targetPixels, pixelCoord, (::llc::rgbaf(texelColor) * .3 + ::llc::rgbaf(texelColor) * lightFactor).Clamp());
	}
	return countPixels;
}

llc::err_t   llc::drawTriangle
	( cnst ::llc::g8bgra	targetPixels
	, cnst ::llc::SGeometryTriangles	& geometry
	, cnst int							iTriangle
	, cnst ::llc::m4f2_t				& matrixTransform
	, cnst ::llc::m4f2_t				& matrixTransformView
	, cnst ::llc::n3f2_t				& lightVector
	, cnst ::llc::rgbaf				& lightColor
	, ::llc::apod<::llc::n2s1_t>			& pixelCoords
	, ::llc::apod<::llc::trif2_t>		& pixelVertexWeights
	, ::llc::gc8bgra	textureImage
	, ::llc::apod<::llc::SLight3>		& lightPoints
	, ::llc::a8bgra			& lightColors
	, ::llc::grid<::llc::u2_t>			depthBuffer
	) {
	::llc::tri3f2_t				triangleWorld			= geometry.Triangles		[iTriangle];
	::llc::tri3f2_t				triangle				= triangleWorld;
	::llc::transform(triangle, matrixTransformView);
	if( triangle.A.z < 0 || triangle.A.z >= 1
	 || triangle.B.z < 0 || triangle.B.z >= 1
	 || triangle.C.z < 0 || triangle.C.z >= 1
	)
		return 0;

	::llc::s2_t						countPixels				= 0;
	::llc::transform(triangleWorld, matrixTransform);
	::llc::drawTriangle(targetPixels.metrics(), triangle, pixelCoords, pixelVertexWeights, depthBuffer);

	cnst ::llc::tri3f2_t		& triangleNormals		= geometry.Normals			[iTriangle];
	cnst ::llc::tri2f2_t		& triangleTexCoords		= geometry.TextureCoords	[iTriangle];
	cnst ::llc::n2f2_t			imageUnit				= {textureImage.metrics().x - 0.000001f, textureImage.metrics().y - 0.000001f};
	for(::llc::u2_t iPixelCoord = 0; iPixelCoord < pixelCoords.size(); ++iPixelCoord) {
		cnst ::llc::n2s1_t			pixelCoord				= pixelCoords		[iPixelCoord];
		cnst ::llc::trif2_t			& vertexWeights			= pixelVertexWeights[iPixelCoord];

		::llc::n3f2_t				normal					= ::llc::triangleWeight(vertexWeights, triangleNormals);
		normal					= matrixTransform.TransformDirection(normal).Normalize();
		double						lightFactorDirectional	= normal.Dot(lightVector);
		::llc::n3f2_t				position				= ::llc::triangleWeight(vertexWeights, triangleWorld);
		::llc::n2f2_t				texCoord				= ::llc::triangleWeight(vertexWeights, triangleTexCoords);
		::llc::rgbaf				texelColor				= textureImage[(::llc::u2_t)(texCoord.y * imageUnit.y) % textureImage.metrics().y][(::llc::u2_t)(texCoord.x * imageUnit.x) % textureImage.metrics().x];
		::llc::rgbaf				fragmentColor			= {};

		for(::llc::u2_t iLight = 0; iLight < lightPoints.size(); ++iLight) {
			cnst ::llc::SLight3		& light					= lightPoints[iLight];

			::llc::n3f2_t				lightToPoint			= light.Position - position;
			::llc::n3f2_t				vectorToLight			= lightToPoint;
			vectorToLight.Normalize();
			double						lightFactorPoint		= vectorToLight.Dot(normal);
			if(lightToPoint.Length() > light.Range || lightFactorPoint <= 0)
				continue;
			double						invAttenuation			= ::std::max(0.0, 1.0 - (lightToPoint.Length() / light.Range));
			fragmentColor			+= ::llc::rgbaf{texelColor * lightColors[iLight] * invAttenuation * .5}.Clamp();
		}
		 (void)lightColor;
		 (void)lightFactorDirectional;

		countPixels				+= ::llc::setPixel(targetPixels, pixelCoord, ((texelColor * .1) + texelColor * lightColor * lightFactorDirectional + fragmentColor).Clamp());
	}
	return countPixels;
}

#endif

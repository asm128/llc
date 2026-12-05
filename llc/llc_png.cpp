#include "llc_png.h"

#include "llc_view_bit.h"
#include "llc_view_serialize.h"
#include "llc_adam7.h"
#include "llc_file.h"
#include "llc_bit.h"
#include "llc_deflate.h"

#include "llc_view_color.h"

LLC_USING_TYPEINT();
using ::llc::be2le;

sttc	u2_t	g_crc_table[256]		= {};
sttc	s2_t	g_crc_table_computed	= 0;

sttc	s2_t	make_crc_table	() {
	u2_t n = {}, k = {};
	for(n = 0; n < 256; ++n) {
		u2_t c = n;
		for(k = 0; k < 8; ++k)
			c = (c & 1) ? 0xedb88320L ^ (c >> 1) : c >> 1;
		g_crc_table[n] = c;
	}
	rtrn g_crc_table_computed = 1;
}

u2_t llc::update_crc(cnst ::llc::vcu0_t & buffer, u2_t crc) {
	if(0 == g_crc_table_computed) {
		cnst s2_t initialized = make_crc_table();
		(void)initialized;
		info_printf("Initialized PNG CRC table: %i.", initialized);
	}
	for(u2_t iByte = 0; iByte < buffer.size(); ++iByte)
		crc = g_crc_table[(crc ^ buffer[iByte]) & 0xff] ^ (crc >> 8);
	rtrn crc;
}

#ifdef abs
#	undef abs
#endif

sttc	::llc::err_t	scanLineSizeFromFormat	(s2_t colorType, s2_t bitDepth, s2_t imageWidth)	{
	s2_t																		scanLineWidth									= imageWidth;
	switch(bitDepth) {
	default	  : return -1; // ?? Corrupt file?
	case	 1: { scanLineWidth /= 8;	if(colorType == 2) { scanLineWidth *= 3; } else if(colorType == 4) { error_printf("Unsupported color type/bit depth combination: %i, %i.", colorType, bitDepth); } else if(colorType == 6) { error_printf("Unsupported color type/bit depth combination: %i, %i.", colorType, bitDepth); }	} break;
	case	 2: { scanLineWidth /= 4;	if(colorType == 2) { scanLineWidth *= 3; } else if(colorType == 4) { error_printf("Unsupported color type/bit depth combination: %i, %i.", colorType, bitDepth); } else if(colorType == 6) { error_printf("Unsupported color type/bit depth combination: %i, %i.", colorType, bitDepth); }	} break;
	case	 4: { scanLineWidth /= 2;	if(colorType == 2) { scanLineWidth *= 3; } else if(colorType == 4) { error_printf("Unsupported color type/bit depth combination: %i, %i.", colorType, bitDepth); } else if(colorType == 6) { error_printf("Unsupported color type/bit depth combination: %i, %i.", colorType, bitDepth); }	} break;
	case	 8: {						if(colorType == 2) { scanLineWidth *= 3; } else if(colorType == 4) { scanLineWidth *= 2; } else if(colorType == 6) { scanLineWidth *= 4; }			} break;
	case	16: { scanLineWidth *= 2;	if(colorType == 2) { scanLineWidth *= 3; } else if(colorType == 4) { scanLineWidth *= 2; } else if(colorType == 6) { scanLineWidth *= 4; }			} break;
	}

	switch(bitDepth) {
	default	  : return scanLineWidth;
	case	 1: return scanLineWidth + ((imageWidth % 8) ? 1 : 0);
	case	 2: return scanLineWidth + ((imageWidth % 4) ? 1 : 0);
	case	 4: return scanLineWidth + ((imageWidth % 2) ? 1 : 0);
	}
}

sttc	::llc::err_t	pngScanlineDecode_2_8	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t					& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgb8>		viewPixels										= {(::llc::crgb8*)scanline.begin(), scanline.size() / 3};
		::llc::view<::llc::bgra>			scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::bgra							& pixelOutput									= scanlineOut[iPixel];
			::llc::crgb8						& pixelInput									= viewPixels[iPixel];
			pixelOutput						= {pixelInput.b, pixelInput.g, pixelInput.r, 255};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_2_8	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t										& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgb8>					viewPixels										= {(::llc::crgb8*)scanline.begin(), scanline.size() / 3};
		::llc::vu1_t												scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::crgb8										& pixelInput									= viewPixels[iPixel];
			scanlineOut[iPixel]									= ::llc::SColorBGR{pixelInput.b, pixelInput.g, pixelInput.r};
		}
	}
	return 0;
}

sttc	u0_t			toGrayscale8			(::llc::bgra color)	{ return u0_t (.3f / 255 * color.r + .59f / 255 * color.g + .11f / 255 * color.b) *   255; }
sttc	u0_t			toGrayscale8			(::llc::bgr  color)	{ return u0_t (.3f / 255 * color.r + .59f / 255 * color.g + .11f / 255 * color.b) *   255; }

sttc	::llc::err_t	pngScanlineDecode_2_8	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgb8>					viewPixels										= {(::llc::crgb8*)scanline.begin(), scanline.size() / 3};
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::crgb8												& pixelInput									= viewPixels[iPixel];
			scanlineOut[iPixel]														= ::toGrayscale8(::llc::SColorBGR{pixelInput.b, pixelInput.g, pixelInput.r});
		}
	}
	return 0;
}

// grayscale 8
sttc	::llc::err_t	pngScanlineDecode_0_8	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < scanline.size(); ++iPixel) {
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			u0_t																		pixelInput										= scanline[iPixel];
			pixelOutput																= {pixelInput, pixelInput, pixelInput, 255};
		}
	}
	return 0;
}

// grayscale 8
sttc	::llc::err_t	pngScanlineDecode_0_8	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < scanline.size(); ++iPixel) {
			scanlineOut[iPixel]														= scanline[iPixel];
		}
	}
	return 0;
}

// grayscale 8
sttc	::llc::err_t	pngScanlineDecode_0_8	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 255 * 65535;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < scanline.size(); ++iPixel) {
			scanlineOut[iPixel]														= (u1_t)(unitChannel * scanline[iPixel]);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_2_16	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgb16>					viewPixels										= {(::llc::crgb16*)scanline.begin(), scanline.size() / 6};
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::rgb16													pixelInput										= viewPixels[iPixel];
			be2le(pixelInput.b);
			be2le(pixelInput.g);
			be2le(pixelInput.r);
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			pixelOutput.b															= (u0_t)(unitChannel * pixelInput.b);
			pixelOutput.g															= (u0_t)(unitChannel * pixelInput.g);
			pixelOutput.r															= (u0_t)(unitChannel * pixelInput.r);
			pixelOutput.a															= 255;
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_2_16	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgb16>					viewPixels										= {(::llc::crgb16*)scanline.begin(), scanline.size() / 6};
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::rgb16													pixelInput										= viewPixels[iPixel];
			be2le(pixelInput.b);
			be2le(pixelInput.g);
			be2le(pixelInput.r);
			::llc::bgra															pixelOutput									= 
			{ (u0_t)(unitChannel * pixelInput.b)
			, (u0_t)(unitChannel * pixelInput.g)
			, (u0_t)(unitChannel * pixelInput.r)
			, 255
			};
			scanlineOut[iPixel]														= ::llc::SColor16(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_2_16	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgb16>					viewPixels										= {(::llc::crgb16*)scanline.begin(), scanline.size() / 6};
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::rgb16													pixelInput										= viewPixels[iPixel];
			be2le(pixelInput.b);
			be2le(pixelInput.g);
			be2le(pixelInput.r);
			::llc::bgra															pixelOutput									= 
				{ (u0_t)(unitChannel * pixelInput.b)
				, (u0_t)(unitChannel * pixelInput.g)
				, (u0_t)(unitChannel * pixelInput.r)
				, 255
				};
			scanlineOut[iPixel]														= ::toGrayscale8(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_0_16	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	const double									unitChannel										= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t										& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::vcu1_t										viewPixels										= {(const u1_t*)scanline.begin(), scanline.size() / 2};
		::llc::view<::llc::bgra>								scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			u1_t												toReverse										= viewPixels[iPixel];
			be2le(toReverse);
			u0_t													largeValue										= (u0_t)(unitChannel * toReverse);
			::llc::bgra												& pixelOutput									= scanlineOut[iPixel];
			pixelOutput											= {largeValue, largeValue, largeValue, 255};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_0_16	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline				= scanlines[iScanline];
		if(0 == scanline.size())	
			continue;
		const ::llc::vcu1_t			viewPixels				= {(const u1_t*)scanline.begin(), scanline.size() / 2};
		::llc::vu1_t					scanlineOut				= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			u1_t					toReverse				= viewPixels[iPixel];
			be2le(toReverse);
			scanlineOut[iPixel]		= toReverse;
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_0_16	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 255 * 65535;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::vcu1_t			viewPixels										= {(const u1_t*)scanline.begin(), scanline.size() / 2};
		::llc::vu0_t					scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			u1_t					toReverse										= viewPixels[iPixel];
			be2le(toReverse);
			scanlineOut[iPixel]		= u0_t(toReverse * unitChannel);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_6_8	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline				= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::vc8rgba		viewPixels				= {(const ::llc::rgba*)scanline.begin(), scanline.size() / 4};
		::llc::v8bgra				scanlineOut				= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			const ::llc::rgba8											& pixelInput									= viewPixels[iPixel];
			pixelOutput																= {pixelInput.b, pixelInput.g, pixelInput.r, pixelInput.a};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_6_8	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<const ::llc::rgba8>					viewPixels										= {(const ::llc::rgba8*)scanline.begin(), scanline.size() / 4};
		::llc::vu1_t					scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const ::llc::rgba8											& pixelInput									= viewPixels[iPixel];
			scanlineOut[iPixel]														= ::llc::SColorBGR{pixelInput.b, pixelInput.g, pixelInput.r};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_6_8	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgba8>					viewPixels										= {(::llc::crgba8*)scanline.begin(), scanline.size() / 4};
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const ::llc::rgba8											& pixelInput									= viewPixels[iPixel];
			scanlineOut[iPixel]														= ::toGrayscale8(::llc::SColorBGR{pixelInput.b, pixelInput.g, pixelInput.r});
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_6_16	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<::llc::crgba16>					viewPixels										= {(::llc::crgba16*)scanline.begin(), scanline.size() / 8};
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::color_rgba<u1_t>													colorReversed									= viewPixels[iPixel];
			be2le(colorReversed.b);
			be2le(colorReversed.g);
			be2le(colorReversed.r);
			be2le(colorReversed.a);
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			pixelOutput.b															= (u0_t)(unitChannel * colorReversed.b);
			pixelOutput.g															= (u0_t)(unitChannel * colorReversed.g);
			pixelOutput.r															= (u0_t)(unitChannel * colorReversed.r);
			pixelOutput.a															= (u0_t)(unitChannel * colorReversed.a);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_6_16	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitChannel										= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view<const ::llc::color_rgba<u1_t>>					viewPixels										= {(const ::llc::color_rgba<u1_t>*)scanline.begin(), scanline.size() / 8};
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::color_rgba<u1_t>													colorReversed									= viewPixels[iPixel];
			be2le(colorReversed.b);
			be2le(colorReversed.g);
			be2le(colorReversed.r);
			be2le(colorReversed.a);
			::llc::bgra															pixelOutput									= 
				{ (u0_t)(unitChannel * colorReversed.b)
				, (u0_t)(unitChannel * colorReversed.g)
				, (u0_t)(unitChannel * colorReversed.r)
				, (u0_t)(unitChannel * colorReversed.a)
				};
			scanlineOut[iPixel]														= ::llc::SColor16(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_6_16	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	const double		unitChannel				= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline				= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::v1<const ::llc::rgba16>	viewPixels			= {(const ::llc::rgba16*)scanline.begin(), scanline.size() / 8};
		::llc::vu0_t					scanlineOut				= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			::llc::color_rgba<u1_t>	colorReversed			= viewPixels[iPixel];
			be2le(colorReversed.b);
			be2le(colorReversed.g);
			be2le(colorReversed.r);
			be2le(colorReversed.a);
			::llc::bgra					pixelOutput				= 
				{ (u0_t)(unitChannel * colorReversed.b)
				, (u0_t)(unitChannel * colorReversed.g)
				, (u0_t)(unitChannel * colorReversed.r)
				, (u0_t)(unitChannel * colorReversed.a)
				};
			scanlineOut[iPixel]		= ::toGrayscale8(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_4_8	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline				= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::vcu1_t			viewPixels				= {(const u1_t*)scanline.begin(), scanline.size() / 2};
		::llc::view<::llc::bgra>	scanlineOut				= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const u1_t				valueInput				= viewPixels[iPixel];
			u0_c				valueGrayscale			= valueInput & 0xFFU;
			::llc::bgra					& pixelOutput			= scanlineOut[iPixel];
			pixelOutput				= {valueGrayscale, valueGrayscale, valueGrayscale, (u0_t)((valueInput & 0xFF00U) >> 8)};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_4_8	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline				= scanlines[iScanline];
		if(0 == scanline.size())
			continue;

		const ::llc::vcu1_t			viewPixels				= {(const u1_t*)scanline.begin(), scanline.size() / 2};
		::llc::vu1_t					scanlineOut				= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel)
			scanlineOut[iPixel]		= viewPixels[iPixel];
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_4_8	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t			& scanline				= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::vcu1_t			viewPixels				= {(const u1_t*)scanline.begin(), scanline.size() / 2};
		::llc::vu0_t					scanlineOut				= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const u1_t				valueInput				= viewPixels[iPixel];
			u0_c				valueGrayscale			= valueInput & 0xFFU;
			scanlineOut[iPixel]		= u0_t(valueGrayscale / 255.0 * 15) | u0_t(((valueInput & 0xFF00U) >> 8) / 255.0 * 15);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_4_16	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitGreyscale									= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::view<u2_t>													viewPixels										= {(u2_t*)scanline.begin(), scanline.size() / 4};
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const u2_t																packedValues									= viewPixels[iPixel];
			u1_t																	valueGrayscale									= (packedValues & 0xFFFFU);
			u1_t																	valueAlpha										= (packedValues & 0xFFFF0000U) >> 16;
			be2le(valueGrayscale	);
			be2le(valueAlpha		);
			u0_c																greyFinal										= (u0_t)(unitGreyscale * valueGrayscale);
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			pixelOutput																= {greyFinal, greyFinal, greyFinal, (u0_t)(unitGreyscale * valueAlpha)};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_4_16	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitGreyscale									= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::view<u2_t>													viewPixels										= {(u2_t*)scanline.begin(), scanline.size() / 4};
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const u2_t																packedValues									= viewPixels[iPixel];
			u1_t																	valueGrayscale									= (packedValues & 0xFFFFU);
			u1_t																	valueAlpha										= (packedValues & 0xFFFF0000U) >> 16;
			be2le(valueGrayscale	);
			be2le(valueAlpha		);
			u0_c																greyFinal										= (u0_t)(unitGreyscale * valueGrayscale);
			scanlineOut[iPixel]														= u0_t(greyFinal) | (u0_t)(unitGreyscale * valueAlpha);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_4_16	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines)		{
	stxp	double				unitGreyscale									= 1.0 / 65535 * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::view<u2_t>													viewPixels										= {(u2_t*)scanline.begin(), scanline.size() / 4};
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < viewPixels.size(); ++iPixel) {
			const u2_t																packedValues									= viewPixels[iPixel];
			u1_t																	valueGrayscale									= (packedValues & 0xFFFFU);
			u1_t																	valueAlpha										= (packedValues & 0xFFFF0000U) >> 16;
			be2le(valueGrayscale	);
			be2le(valueAlpha		);
			u0_c																greyFinal										= (u0_t)(unitGreyscale * valueGrayscale);
			scanlineOut[iPixel]														= u0_t(greyFinal / 255.0 * 15) | (u0_t)(unitGreyscale * valueAlpha / 255.0 * 15);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_3_8	(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, const ::llc::view<::llc::bgr>& palette)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < scanline.size(); ++iPixel) {
			u0_t																		paletteIndex									= scanline[iPixel];
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			const ::llc::bgr												& pixelInput									= palette[paletteIndex];
			pixelOutput																= {pixelInput.b, pixelInput.g, pixelInput.r, 255};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_3_8	(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, const ::llc::vbgr & palette)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < scanline.size(); ++iPixel) {
			u0_t																		paletteIndex									= scanline[iPixel];
			const ::llc::bgr												& pixelInput									= palette[paletteIndex];
			::llc::SColorBGR															pixelOutput										= {pixelInput.b, pixelInput.g, pixelInput.r};
			scanlineOut[iPixel]														= ::llc::SColor16{pixelOutput};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_3_8	(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, const ::llc::vbgr & palette)		{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < scanline.size(); ++iPixel) {
			u0_t																		paletteIndex									= scanline[iPixel];
			const ::llc::bgr												& pixelInput									= palette[paletteIndex];
			::llc::SColorBGR															pixelOutput										= {pixelInput.b, pixelInput.g, pixelInput.r};
			scanlineOut[iPixel]														= ::toGrayscale8(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_3_bits(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, const ::llc::vbgr & palette, u2_t bitDepth)	{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view_bit<u0_c>										viewPixels										= ::llc::view_bit<u0_c>{scanline.begin(), out_View.metrics().x * bitDepth};
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < out_View.metrics().x; ++iPixel) {
			u0_t																		indexPalette									= 0;
			::llc::view_bit<u0_t>													indexPaletteBits								= {&indexPalette, (u2_t)8};
			for(u2_t i=0; i < bitDepth; ++i)
				indexPaletteBits[i]														= viewPixels[bitDepth * iPixel + i];

			const ::llc::bgr												& pixelInput									= (indexPalette >= palette.size()) ? ::llc::bgr{} : palette[indexPalette];
			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			pixelOutput																= {pixelInput.b, pixelInput.g, pixelInput.r, 255};
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_3_bits(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, const ::llc::vbgr & palette, u2_t bitDepth)	{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view_bit<u0_c>										viewPixels										= ::llc::view_bit<u0_c>{scanline.begin(), out_View.metrics().x * bitDepth};
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < out_View.metrics().x; ++iPixel) {
			u0_t																		indexPalette									= 0;
			::llc::view_bit<u0_t>													indexPaletteBits								= {&indexPalette, (u2_t)8};
			for(u2_t i=0; i < bitDepth; ++i)
				indexPaletteBits[i]														= viewPixels[bitDepth * iPixel + i];

			const ::llc::bgr												& pixelInput									= (indexPalette >= palette.size()) ? ::llc::bgr{} : palette[indexPalette];
			::llc::SColorBGR															pixelOutput									= {pixelInput.b, pixelInput.g, pixelInput.r};
			scanlineOut[iPixel]														= ::llc::SColor16(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_3_bits(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, const ::llc::vbgr & palette, u2_t bitDepth)	{
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view_bit<u0_c>										viewPixels										= ::llc::view_bit<u0_c>{scanline.begin(), out_View.metrics().x * bitDepth};
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < out_View.metrics().x; ++iPixel) {
			u0_t																		indexPalette									= 0;
			::llc::view_bit<u0_t>													indexPaletteBits								= {&indexPalette, (u2_t)8};
			for(u2_t i=0; i < bitDepth; ++i)
				indexPaletteBits[i]														= viewPixels[bitDepth * iPixel + i];

			const ::llc::bgr												& pixelInput									= (indexPalette >= palette.size()) ? ::llc::bgr{} : palette[indexPalette];
			::llc::SColorBGR															pixelOutput									= {pixelInput.b, pixelInput.g, pixelInput.r};
			scanlineOut[iPixel]														= ::toGrayscale8(pixelOutput);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_0_bits(::llc::g8bgra & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, u2_t bitDepth)	{
	double																		unitGrayscale									= 1.0 / ((1 << bitDepth) - 1) * 255;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view_bit<u0_c>										viewPixels										= ::llc::view_bit<u0_c>{scanline.begin(), out_View.metrics().x * bitDepth};
		::llc::view<::llc::bgra>										scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < out_View.metrics().x; ++iPixel) {
			u3_t																	valueGrayscale								= 0;
			::llc::view_bit<u3_t>													valueGrayscaleBits							= {&valueGrayscale, (u2_t)64};
			for(u2_t i = 0; i < bitDepth; ++i)
				valueGrayscaleBits[i]													= viewPixels[bitDepth * iPixel + i];

			::llc::bgra															& pixelOutput									= scanlineOut[iPixel];
			pixelOutput.r															=
			pixelOutput.g															=
			pixelOutput.b															= (1 == bitDepth) ? (u0_t)(valueGrayscale * 255) : (u0_t)(valueGrayscale * unitGrayscale);
			pixelOutput.a															= 255;
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_0_bits(::llc::gu1_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, u2_t bitDepth)	{
	double																		unitGrayscale									= 1.0 / ((1 << bitDepth) - 1) * 65535;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view_bit<u0_c>										viewPixels										= ::llc::view_bit<u0_c>{scanline.begin(), out_View.metrics().x * bitDepth};
		::llc::vu1_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < out_View.metrics().x; ++iPixel) {
			u3_t																	valueGrayscale								= 0;
			::llc::view_bit<u3_t>													valueGrayscaleBits							= {&valueGrayscale, (u2_t)64};
			for(u2_t i = 0; i < bitDepth; ++i)
				valueGrayscaleBits[i]													= viewPixels[bitDepth * iPixel + i];

			scanlineOut[iPixel]														= (1 == bitDepth) ? (u1_t)valueGrayscale : (u1_t)(valueGrayscale * unitGrayscale);
		}
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDecode_0_bits(::llc::gu0_t & out_View, const ::llc::view<const ::llc::au0_t> & scanlines, u2_t bitDepth)	{
	double																		unitGrayscale									= 1.0 / ((1 << bitDepth) - 1) * 65535;
	for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
		const ::llc::au0_t												& scanline										= scanlines[iScanline];
		if(0 == scanline.size())
			continue;
		const ::llc::view_bit<u0_c>										viewPixels										= ::llc::view_bit<u0_c>{scanline.begin(), out_View.metrics().x * bitDepth};
		::llc::vu0_t													scanlineOut										= out_View[iScanline];
		for(u2_t iPixel = 0; iPixel < out_View.metrics().x; ++iPixel) {
			u3_t																	valueGrayscale								= 0;
			::llc::view_bit<u3_t>													valueGrayscaleBits							= {&valueGrayscale, (u2_t)64};
			for(u2_t i = 0; i < bitDepth; ++i)
				valueGrayscaleBits[i]													= viewPixels[bitDepth * iPixel + i];

			scanlineOut[iPixel]														= (1 == bitDepth) ? (u0_t)valueGrayscale : (u0_t)(valueGrayscale * unitGrayscale);
		}
	}
	return 0;
}

// const llc::function & pngScanlineDecode_2_8;
// const llc::function & pngScanlineDecode_4_8;
// const llc::function & pngScanlineDecode_6_8;
// const llc::function & pngScanlineDecode_3_8;

tplt<tpnm _tPixel>
sttc	::llc::err_t	pngDecode
	( const s2_t							bitDepth
	, const s2_t							colorType
	, const ::llc::view<const ::llc::au0_t>	& scanlines
	, const ::llc::vbgr						& palette
	, ::llc::grid<_tPixel>				& out_View
	) {
	switch(colorType) {
	default: error_printf("Invalid color type: %u.", colorType); return -1;
	case  2: if_true_fef(bitDepth != 8 && bitDepth != 16, "Invalid bit depth: %u.", bitDepth);									return (bitDepth == 8) ? ::pngScanlineDecode_2_8(out_View, scanlines)			: ::pngScanlineDecode_2_16  (out_View, scanlines);
	case  4: if_true_fef(bitDepth != 8 && bitDepth != 16, "Invalid bit depth: %u.", bitDepth);									return (bitDepth == 8) ? ::pngScanlineDecode_4_8(out_View, scanlines)			: ::pngScanlineDecode_4_16  (out_View, scanlines);
	case  6: if_true_fef(bitDepth != 8 && bitDepth != 16, "Invalid bit depth: %u.", bitDepth);									return (bitDepth == 8) ? ::pngScanlineDecode_6_8(out_View, scanlines)			: ::pngScanlineDecode_6_16  (out_View, scanlines);
	case  3: if_true_fef(bitDepth != 1 && bitDepth != 2 && bitDepth != 4 && bitDepth != 8, "Invalid bit depth: %u.", bitDepth);	return (bitDepth == 8) ? ::pngScanlineDecode_3_8(out_View, scanlines, palette)	: ::pngScanlineDecode_3_bits(out_View, scanlines, palette, bitDepth);
	case  0: if_true_fef(bitDepth != 1 && bitDepth != 2 && bitDepth != 4 && bitDepth != 8 && bitDepth != 16, "Invalid bit depth: %u.", bitDepth);
		 if(bitDepth == 8)
			return ::pngScanlineDecode_0_8(out_View, scanlines);
		else
			return (bitDepth == 16) ? ::pngScanlineDecode_0_16(out_View, scanlines) : ::pngScanlineDecode_0_bits(out_View, scanlines, bitDepth);
	} // switch(colorType
}

tplt<tpnm _tPixel>
sttc	::llc::err_t	pngDecodeInterlaced
	( const s2_t							bitDepth
	, const s2_t							colorType
	, const ::llc::view<const ::llc::au0_t>	& scanlines
	, const ::llc::vbgr						& palette
	, const ::llc::view<const ::llc::n2u2_t>	& imageSizes
	, ::llc::grid<_tPixel>				& out_View
	) {
	::llc::img<_tPixel>			adam7			[7]		= {};
	u2_t					offsetScanline			= 0;
	for(u2_t iImage = 0; iImage < imageSizes.size(); ++iImage) {
		const ::llc::n2u2_t			currentImageSize		= imageSizes[iImage];
		adam7[iImage].resize(currentImageSize);
		if(0 == adam7[iImage].Texels.size())
			continue;
		const ::llc::view<const::llc::au0_t>	currentScanlineSet	= {&scanlines[offsetScanline], currentImageSize.y};
		switch(colorType) {
		case 0: // grayscale
			 if(bitDepth == 8) {
				 if_fail_fe(::pngScanlineDecode_0_8(adam7[iImage].View, currentScanlineSet));
			 }
			else if(bitDepth == 16) {
				if_fail_fe(::pngScanlineDecode_0_16(adam7[iImage].View, currentScanlineSet));
			}
			else  if(bitDepth == 4 || bitDepth == 2 || bitDepth == 1) {
				if_fail_fe(::pngScanlineDecode_0_bits(adam7[iImage].View, currentScanlineSet, bitDepth));
			}
			break;
		case 2: // RGB
			if(bitDepth == 8) {
				if_fail_fe(::pngScanlineDecode_2_8(adam7[iImage].View, currentScanlineSet));
			}
			else if(bitDepth == 16) {
				if_fail_fe(::pngScanlineDecode_2_16(adam7[iImage].View, currentScanlineSet));
			}
			break;
		case 3: // Palette
			if(bitDepth == 8) {
				if_fail_fe(::pngScanlineDecode_3_8(adam7[iImage].View, currentScanlineSet, palette));
			}
			else if(bitDepth == 4 || bitDepth == 2 || bitDepth == 1) {
				if_fail_fe(::pngScanlineDecode_3_bits(adam7[iImage].View, currentScanlineSet, palette, bitDepth));
			}
			break;
		case 4: // Grayscale + Alpha
			if(bitDepth == 8) {
				if_fail_fe(::pngScanlineDecode_4_8(adam7[iImage].View, currentScanlineSet));
			}
			else if(bitDepth == 16) {
				if_fail_fe(::pngScanlineDecode_4_16(adam7[iImage].View, currentScanlineSet));
			}
			break;
		case 6: // RGBA
			if(bitDepth == 8) {
				if_fail_fe(::pngScanlineDecode_6_8(adam7[iImage].View, currentScanlineSet));
			}
			else if(bitDepth == 16) {
				if_fail_fe(::pngScanlineDecode_6_16(adam7[iImage].View, currentScanlineSet));
			}
			break;
		} // switch(colorType)
		offsetScanline			+= currentImageSize.y;
	}
	return ::llc::adam7Interlace(::llc::view<::llc::img<_tPixel>>{adam7}, out_View);
}


sttc	::llc::err_t	scanlineBitDecodeOrder
	( const s2_t				bitDepth
	, ::llc::view<::llc::au0_t>	scanlines
	) {
	if(bitDepth <= 4)
		for(u2_t iScanline = 0; iScanline < scanlines.size(); ++iScanline) {
			::llc::au0_t				& scanline					= scanlines[iScanline];
			for(u2_t iByte = 0; iByte < scanline.size(); ++iByte) {
				u0_t					& pixel						= scanline[iByte];
				pixel				= ::llc::reverse_bitfield(pixel, bitDepth);
			}
		}
	return 0;
}

sttc	::llc::err_t	pngActualFileLoad		(const ::llc::vcu0_t & source, ::llc::SPNGData & pngData, ::llc::au2_t & indicesIDAT)	{
	::llc::view<::llc::s2_t>{pngData.Feature.begin(), pngData.Feature.size()}.fill(-1);
	memset(pngData.Signature, 0, ::llc::size(pngData.Signature));
	::llc::clear
		( pngData.Deflated
		, pngData.Inflated
		, pngData.Filters
		, pngData.Chunks
		, pngData.Palette
		);
	memset(pngData.Adam7Sizes, 0, ::llc::size(pngData.Adam7Sizes) * sizeof(::llc::n2u2_t));
	pngData.Header			= {};

	::llc::vcu0_t pngStream = source;
	if_fail_fef(::llc::loadPOD(pngStream, pngData.Signature), "%s", "Failed to read PNG signature.");
	cnst ::llc::vcst_t signature = {pngData.Signature, ::llc::size(pngData.Signature)};
	if_true_fef(signature != "\x89PNG\r\n\x1A\n", "%s", "Invalid PNG signature.");
	while(pngStream.size()) {
		::llc::SPNGChunk			chunkRead				= {};
		u2_t					sizeChunk				= 0;
		if_fail_fef(::llc::loadPOD(pngStream, sizeChunk), "%s", "Failed to read PNG chunk size.");
		cnst ::llc::vcu0_t			crcData					= pngStream;
		if_fail_fef(::llc::loadPOD(pngStream, chunkRead.Type), "%s", "Failed to read PNG chunk type.");
		be2le(sizeChunk);
		if_true_fef(sizeChunk > (0x7FFFFFFF >> 2), "%s", "Chunk too large! Corrupt file?");
		if_true_fef(pngStream.size() < sizeChunk + 4U, "Chunk size:%u, remaining bytes:%u.", sizeChunk, pngStream.size());
		if_fail_fef(chunkRead.Data.append({pngStream.begin(), sizeChunk}), "Out of memory? Chunk size: %u.", sizeChunk);
		if_fail_fe(pngStream.slice(pngStream, sizeChunk));
		if_fail_fef(::llc::loadPOD(pngStream, chunkRead.CRC), "%s", "Failed to read PNG chunk CRC.");
		be2le(chunkRead.CRC);
		u2_t					crcGenerated			= ::llc::get_crc({crcData.begin(), sizeChunk + 4});
		if_true_ef(crcGenerated != chunkRead.CRC, "Invalid CRC: File: %X, Generated: %X.", chunkRead.CRC, crcGenerated);
		if_fail_fe(pngData.Chunks.push_back(chunkRead));
		cnst ::llc::vcst_t chunkType = {(sc_c*)chunkRead.Type, ::llc::size(chunkRead.Type)};
		if_true_bef(chunkType == "IEND", "%s", "Found IEND chunk (image end).");
	}

	::llc::SPNGIHDR						& imageHeader	= pngData.Header;
	::llc::a8bgr						& palette		= pngData.Palette;
	cnst ::llc::enum_definition<::llc::PNG_TAG> & tags = ::llc::get_enum<::llc::PNG_TAG>();
	if_fail_fe(pngData.Chunks.enumerate([&](u2_t iChunk, cnst ::llc::SPNGChunk & newChunk) -> ::llc::err_t {
		cnst ::llc::vcst_t chunkType = {(sc_c*)newChunk.Type, ::llc::size(newChunk.Type)};
		verbose_printf("Found chunk of type: %c%c%c%c. Data size: %u.", newChunk.Type[0], newChunk.Type[1], newChunk.Type[2], newChunk.Type[3], (u2_t)newChunk.Data.size());
			 if(chunkType == "IDAT") { if_fail_fe(indicesIDAT.push_back(iChunk)); }
		else if(chunkType == "IHDR") {
			::llc::vcu0_t chunkData = newChunk.Data;
			if_fail_fe(::llc::loadPOD(chunkData, imageHeader));
			be2le(imageHeader.Size.x);
			be2le(imageHeader.Size.y);
		}
		else if(chunkType == "PLTE") {
			cnst ::llc::view<cnst ::llc::rgb> pngPalette = newChunk.Data.as<cnst ::llc::rgb>();
			verbose_printf("Loading palette of %u colors.", pngPalette.size());
			if_fail_fe(palette.resize(pngPalette.size()));
			if_fail_fe(pngPalette.enumerate([&](u2_t iColor, cnst ::llc::rgb & color) -> ::llc::err_t { palette[iColor] = {color.b, color.g, color.r}; rtrn 0; }));
		}
		else {
			cnst ::llc::err_t iTag = tags.Names.find(chunkType);
			if(0 <= iTag && tags.Values[iTag] < ::llc::PNG_TAG_COUNT && -1 == pngData.Feature[tags.Values[iTag]])
				pngData.Feature[tags.Values[iTag]] = iChunk;
			if(chunkType == "tEXt") {
				cnst ::llc::vcu0_t text = newChunk.Data;
				cnst ::llc::err_t separator = text.find((u0_t)0);
				if_fail_fef(separator, "%s", "PNG tEXt chunk has no key/value separator.");
				cnst ::llc::vcst_t key = {(sc_c*)text.begin(), (u2_t)separator};
				cnst ::llc::vcst_t value = {(sc_c*)text.begin() + (u2_t)separator + 1, text.size() - (u2_t)separator - 1};
				verbose_printf("Text Key: %.*s.", LLC_VIEW_ARGS(key));
				verbose_printf("Text: %.*s.", LLC_VIEW_ARGS(value));
			}
			else if(chunkType == "acTL")
				verbose_printf("%s", "This is an animated PNG.");
		}
		rtrn 0;
	}));
	return 0;
}

sttc	::llc::err_t	pngDefilterSub			(::llc::vu0_t & scanline, u2_t bpp)										{ for(u2_t iByte = bpp	; iByte < scanline.size(); ++iByte) scanline[iByte] += scanline[iByte - bpp];	return 0; }
sttc	::llc::err_t	pngDefilterUp			(::llc::vu0_t & scanline, const ::llc::vcu0_t & scanlinePrevious)				{ for(u2_t iByte = 0	; iByte < scanline.size(); ++iByte) scanline[iByte] += scanlinePrevious[iByte];	return 0; }
sttc	::llc::err_t	pngDefilterAverage		(::llc::vu0_t & scanline, const ::llc::vcu0_t & scanlinePrevious, u2_t bpp)	{
	if(scanlinePrevious.size()) {
		for(u2_t iByte = 0; iByte < bpp; ++iByte)
			scanline[iByte]			+= ((u2_t)scanlinePrevious[iByte] / 2) & 0xFFU;
		for(u2_t iByte = bpp; iByte < scanline.size(); ++iByte)
			scanline[iByte]			+= (((u2_t)scanline[iByte - bpp] + scanlinePrevious[iByte]) / 2) & 0xFFU;
	} else {
		for(u2_t iByte = bpp; iByte < scanline.size(); ++iByte)
			scanline[iByte]			+= ((u2_t)scanline[iByte - bpp] / 2) & 0xFFU;
	}
	return 0;
}

sttc	::llc::err_t	paethPredictor			(s2_t left, s2_t above, s2_t upperleft)	{
	s2_t						p						= left + above - upperleft;	// initial estimate
	s2_t						pa						= ::llc::abs(int(p - left		)); // distances to a, b, c
	s2_t						pb						= ::llc::abs(int(p - above		)); // a = left, b = above, c = upper left
	s2_t						pc						= ::llc::abs(int(p - upperleft	)); //
	if (pa <= pb && pa <= pc)	// return nearest of a,b,c, breaking ties in order a,b,c.
		return left;
	return (pb <= pc) ? above : upperleft;
}

sttc	::llc::err_t	pngDefilterPaeth		(::llc::vu0_t & scanline, const ::llc::vcu0_t & scanlinePrevious, u2_t bpp) {
	if(scanlinePrevious.size()) {
		for(u2_t iByte = 0; iByte < bpp; ++iByte)
			scanline[iByte]			+= ::paethPredictor(0, scanlinePrevious[iByte], 0) & 0xFFU;
		for(u2_t iByte = bpp; iByte < scanline.size(); ++iByte)
			scanline[iByte]			+= ::paethPredictor(scanline[iByte - bpp], scanlinePrevious[iByte], scanlinePrevious[iByte - bpp]) & 0xFFU;
	} else {
		for(u2_t iByte = bpp; iByte < scanline.size(); ++iByte)
			scanline[iByte]			+= ::paethPredictor(scanline[iByte - bpp], 0, 0) & 0xFFU;
	}
	return 0;
}

sttc	::llc::err_t	pngScanlineDefilter		(const ::llc::vcu0_t & scanlineFilters, const ::llc::n2u2_t & imageSize, u2_t bytesPerPixel, ::llc::view<::llc::au0_t> scanlines) {
	::llc::apod<bool>			filteredScanlines;
	filteredScanlines.resize(scanlineFilters.size(), false);
	if(scanlineFilters.size())
		switch(scanlineFilters[0]) {
		case 1: ::pngDefilterSub	(scanlines[0], bytesPerPixel);		filteredScanlines[0] = true; break;
		case 2: /* nothing to do when there is no "up" scanline */		filteredScanlines[0] = true; break;
		case 3: ::pngDefilterAverage(scanlines[0], {}, bytesPerPixel);	filteredScanlines[0] = true; break;
		case 4: ::pngDefilterPaeth	(scanlines[0], {}, bytesPerPixel);	filteredScanlines[0] = true; break;
		}

	for(u2_t iScanline = 0; iScanline < filteredScanlines.size(); ++iScanline)
		if(scanlineFilters[iScanline] == 0)
			filteredScanlines[iScanline]	= true;

	for(u2_t y = 1; y < imageSize.y; ++y)
		if(scanlineFilters[y] == 1) {
			::pngDefilterSub(scanlines[y], bytesPerPixel);
			filteredScanlines[y]	= true;
		}

	u2_t					countPasses				= 0;
	while(true) {
		bool						filterPass				= false;
		for(u2_t iScanline = 0; iScanline < filteredScanlines.size(); ++iScanline)
			if(false == filteredScanlines[iScanline]) {
				filterPass				= true;
				break;
			}
		if(false == filterPass)
			break;

		++countPasses;
		for(u2_t y = 1; y < imageSize.y; ++y) {
			if(false == filteredScanlines[y] && filteredScanlines[y - 1]) {
					 if(scanlineFilters[y] == 2) { ::pngDefilterUp		(scanlines[y], scanlines[y - 1]);					filteredScanlines[y] = true; }
				else if(scanlineFilters[y] == 3) { ::pngDefilterAverage	(scanlines[y], scanlines[y - 1], bytesPerPixel);	filteredScanlines[y] = true; }
				else if(scanlineFilters[y] == 4) { ::pngDefilterPaeth	(scanlines[y], scanlines[y - 1], bytesPerPixel);	filteredScanlines[y] = true; }
				else
					if_true_fef(scanlineFilters[y] > 4, "Invalid filter: %u! Corrupt png file?", (u2_t)scanlineFilters[y]);
			}
		}
	}
	if_true_ef(countPasses > 1, "Decoding passess executed: %u.", countPasses);
	return 0;
}

sttc	::llc::err_t	pngBytesPerPixel			(s2_t colorType, s2_t bitDepth)					{
	switch(colorType) {
	default: return -1;					
	case  3: return 1;							// palette 8-bit 
	case  0: return (bitDepth == 16) ? 2 : 1;	// grayscale 8 or 16 bit per channel
	case  2: return (bitDepth == 16) ? 6 : 3;	// rgb 8 or 16 bit per channel
	case  4: return (bitDepth == 16) ? 4 : 2;	// grayscale w/alpha 8 or 16 bit per channel
	case  6: return (bitDepth == 16) ? 8 : 4;	// rgba 8 or 16 bit per channel
	}
}

sttc	::llc::err_t	defilterInterlaced			(::llc::SPNGData & pngData)									{
	const ::llc::SPNGIHDR		& imageHeader				= pngData.Header;
	const ::llc::n2u2_t			& imageSize					= imageHeader.Size;
	::llc::aobj<::llc::au0_t>		& scanlines					= pngData.Scanlines;
	::llc::view<::llc::n2u2_t>	imageSizes					= pngData.Adam7Sizes;
	::llc::adam7Sizes(imageSizes, imageSize);

	u2_t					totalScanlines				= 0;
	for(u2_t iImage = 0; iImage < 7; ++iImage)
		totalScanlines			+= imageSizes[iImage].y;
	if_fail_fe(scanlines.resize(totalScanlines)			);
	if_fail_fe(pngData.Filters.resize(scanlines.size())	);
	u2_t					offsetByte					= 0;
	u2_t					offsetScanline				= 0;
	const u2_t				bytesPerPixel				= ::pngBytesPerPixel(imageHeader.ColorType, imageHeader.BitDepth);
	if_true_fef(::llc::failed(bytesPerPixel), "Invalid format! ColorType: %u. Bit Depth: %u.", bytesPerPixel);
	for(u2_t iImage = 0; iImage < 7; ++iImage) {
		u2_t					widthScanlineCurrent		= ::scanLineSizeFromFormat(imageHeader.ColorType, imageHeader.BitDepth, imageSizes[iImage].x);
		verbose_printf("Image: %u. Scanline size: %u.", iImage, widthScanlineCurrent);
		const ::llc::n2u2_t			currentImageSize			= imageSizes[iImage];
		for(u2_t y = 0; y < currentImageSize.y; ++y) {
			const s2_t				currentScanline				= offsetScanline + y;
			pngData.Filters[currentScanline]	= pngData.Inflated[offsetByte + y * widthScanlineCurrent + y];
			verbose_printf("Filter for scanline %u: %u", y, (u2_t)pngData.Filters[currentScanline]);
			if_fail_fe	(scanlines[currentScanline].resize(widthScanlineCurrent));
			memcpy		(scanlines[currentScanline].begin(), &pngData.Inflated[offsetByte + y * widthScanlineCurrent + y + 1], widthScanlineCurrent);
		}

		if(currentImageSize.y) {
			if_fail_fe(::pngScanlineDefilter({&pngData.Filters[offsetScanline], currentImageSize.y}, currentImageSize, bytesPerPixel, {&scanlines[offsetScanline], currentImageSize.y}));
			if(imageHeader.BitDepth < 8 && (imageHeader.ColorType == 3 || imageHeader.ColorType == 0)) { // Decode pixel ordering for bit depths of 1, 2 and 4 bits
				if(widthScanlineCurrent)
					::scanlineBitDecodeOrder(imageHeader.BitDepth, {&scanlines[offsetScanline], currentImageSize.y});
			}
			if(widthScanlineCurrent)
				offsetByte				+= (widthScanlineCurrent + 1) * currentImageSize.y;
			offsetScanline			+= currentImageSize.y;
		}
	}
	return 0;
}

stin	::llc::err_t	pngFilePrintInfo			(::llc::SPNGData & pngData) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	verbose_printf("----- PNG File Info summary: "
		"\nSize                 : {%u,  %u}."
		"\nBit Depth            : 0x%X."
		"\nColor Type           : 0x%X."
		"\nCompression          : 0x%X."
		"\nFilter               : 0x%X."
		"\nInterlace            : 0x%X."
		"\nInflated size        : %u."
		"\nDeflated size        : %u."
		, imageHeader.Size.x, imageHeader.Size.y
		, (u2_t)imageHeader.BitDepth
		, (u2_t)imageHeader.ColorType
		, (u2_t)imageHeader.MethodCompression
		, (u2_t)imageHeader.MethodFilter
		, (u2_t)imageHeader.MethodInterlace
		, pngData.Inflated.size()
		, pngData.Deflated.size()
		);
	return 0;
}

sttc	::llc::err_t	defilterNonInterlaced		(::llc::SPNGData & pngData, u2_t bytesPerPixel) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	::llc::aobj<::llc::au0_t>		& scanlines					= pngData.Scanlines;
	pngData.Filters.clear();
	scanlines.resize(imageHeader.Size.y);
	u2_t					widthScanline				= ::scanLineSizeFromFormat(imageHeader.ColorType, imageHeader.BitDepth, imageHeader.Size.x);
	verbose_printf("Scanline size: %u.", widthScanline);
	for(u2_t y = 0; y < imageHeader.Size.y; ++y) {
		pngData.Filters.push_back(pngData.Inflated[y * widthScanline + y]);
		verbose_printf("Filter for scanline %u: %u", y, (u2_t)pngData.Filters[y]);
		if_fail_fe(scanlines[y].resize(widthScanline));
		memcpy(scanlines[y].begin(), &pngData.Inflated[y * widthScanline + y + 1], widthScanline);
	}
	if_fail_fe(::pngScanlineDefilter(pngData.Filters, imageHeader.Size, bytesPerPixel, scanlines));
	if(imageHeader.ColorType == 3 || imageHeader.ColorType == 0) // Decode pixel ordering for bit depths of 1, 2 and 4 bits
		return ::scanlineBitDecodeOrder(imageHeader.BitDepth, pngData.Scanlines);

	return 0;
}

::llc::err_t			llc::pngDecode				(::llc::SPNGData & pngData, ::llc::img8bgra & out_Texture) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	if_fail_fe(out_Texture.resize(imageHeader.Size));
	return llc::pngDecode(pngData, out_Texture.View);
}
::llc::err_t			llc::pngDecode				(::llc::SPNGData & pngData, ::llc::imgu1_t & out_Texture) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	if_fail_fe(out_Texture.resize(imageHeader.Size));
	return llc::pngDecode(pngData, out_Texture.View);
}
::llc::err_t			llc::pngDecode				(::llc::SPNGData & pngData, ::llc::imgu0_t & out_Texture) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	if_fail_fe(out_Texture.resize(imageHeader.Size));
	return llc::pngDecode(pngData, out_Texture.View);
}

::llc::err_t			llc::pngDecode				(::llc::SPNGData & pngData, ::llc::g8bgra out_Texture) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	if(imageHeader.MethodInterlace)
		return ::pngDecodeInterlaced
			( pngData.Header.BitDepth
			, pngData.Header.ColorType
			, pngData.Scanlines
			, pngData.Palette
			, pngData.Adam7Sizes
			, out_Texture
			);
	else
		return ::pngDecode
			( pngData.Header.BitDepth
			, pngData.Header.ColorType
			, pngData.Scanlines
			, pngData.Palette
			, out_Texture
			);
}

::llc::err_t			llc::pngDecode				(::llc::SPNGData & pngData, ::llc::gu1_t out_Texture) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	if(imageHeader.MethodInterlace)
		return ::pngDecodeInterlaced
			( pngData.Header.BitDepth
			, pngData.Header.ColorType
			, pngData.Scanlines
			, pngData.Palette
			, pngData.Adam7Sizes
			, out_Texture
			);
	else
		return ::pngDecode
			( pngData.Header.BitDepth
			, pngData.Header.ColorType
			, pngData.Scanlines
			, pngData.Palette
			, out_Texture
			);
}

::llc::err_t			llc::pngDecode				(::llc::SPNGData & pngData, ::llc::gu0_t out_Texture) {
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	if(imageHeader.MethodInterlace)
		return ::pngDecodeInterlaced
			( pngData.Header.BitDepth
			, pngData.Header.ColorType
			, pngData.Scanlines
			, pngData.Palette
			, pngData.Adam7Sizes
			, out_Texture
			);
	else
		return ::pngDecode
			( pngData.Header.BitDepth
			, pngData.Header.ColorType
			, pngData.Scanlines
			, pngData.Palette
			, out_Texture
			);
}

::llc::err_t	llc::pngDecode	(::llc::SPNGData & pngData, ::llc::au0_t & out_Data, ::llc::g8bgra & out_View) { if_fail_fe(out_Data.resize(pngData.Header.Size.Area() * sizeof(::llc::bgra))); return ::llc::pngDecode(pngData, out_View = {(::llc::bgra*)out_Data.begin(), pngData.Header.Size}); }
::llc::err_t	llc::pngDecode	(::llc::SPNGData & pngData, ::llc::au0_t & out_Data, ::llc::gu1_t   & out_View) { if_fail_fe(out_Data.resize(pngData.Header.Size.Area() * sizeof(::llc::u1_t ))); return ::llc::pngDecode(pngData, out_View = {(::llc::u1_t *)out_Data.begin(), pngData.Header.Size}); }
::llc::err_t	llc::pngDecode	(::llc::SPNGData & pngData, ::llc::au0_t & out_Data, ::llc::gu0_t    & out_View) { if_fail_fe(out_Data.resize(pngData.Header.Size.Area() * sizeof(::llc::u0_t  ))); return ::llc::pngDecode(pngData, out_View = {(::llc::u0_t  *)out_Data.begin(), pngData.Header.Size}); }
::llc::err_t	llc::pngDecode	(::llc::SPNGData & pngData, ::llc::au0_t & out_Data) { if_fail_fe(out_Data.resize(pngData.Header.Size.Area() * sizeof(::llc::bgra))); return ::llc::pngDecode(pngData, {(::llc::bgra*)out_Data.begin(), pngData.Header.Size}); }


#if defined(LLC_ESP32) || defined(LLC_ARDUINO)
stxp	u2_t		DEFLATE_CHUNK_SIZE			= 1024 * 1;
stxp	u2_t		INFLATE_CHUNK_SIZE			= DEFLATE_CHUNK_SIZE;
#else
stxp	u2_t		DEFLATE_CHUNK_SIZE			= 1024 * 1024 * 1;
stxp	u2_t		INFLATE_CHUNK_SIZE			= DEFLATE_CHUNK_SIZE;
#endif
::llc::err_t			llc::pngFileLoad			(::llc::SPNGData & pngData, const ::llc::vcu0_t & source	)	{
	::llc::au2_t					indicesIDAT;
	if_fail_fef(::pngActualFileLoad(source, pngData, indicesIDAT), "%s", "Failed to read png stream! Corrupt file?");
	::llc::au0_t					& imageDeflated				= pngData.Deflated;
	if_fail_fe(indicesIDAT.for_each([&](cnst u2_t & iChunk) -> ::llc::err_t { rtrn imageDeflated.append(pngData.Chunks[iChunk].Data); }));
	::llc::SPNGIHDR				& imageHeader				= pngData.Header;
	pngData.Inflated.clear();
	if_fail_fe(llc::arrayInflate(pngData.Deflated.as<u0_c>(), pngData.Inflated, ::INFLATE_CHUNK_SIZE));
	::pngFilePrintInfo(pngData);

	u2_t					bytesPerPixel				= ::pngBytesPerPixel(imageHeader.ColorType, imageHeader.BitDepth);
	if_fail_fef(bytesPerPixel, "%s", "Invalid format! Color Type: %u. Bit Depth: %u.");
	if_fail_fe(imageHeader.MethodInterlace 
		? ::defilterInterlaced   (pngData)
		: ::defilterNonInterlaced(pngData, bytesPerPixel)
		);
	return 0;
}

::llc::err_t			llc::pngFileLoad			(::llc::SPNGData & pngData, const ::llc::vcst_t & filename	)	{
	::llc::au0_t					fileInMemory				= {};
	if_fail_fe(llc::fileToMemory(filename, fileInMemory));
	return ::llc::pngFileLoad(pngData, fileInMemory);
}

::llc::err_t	llc::pngFileLoad(::llc::SPNGData & pngData, const ::llc::vcu0_t &   source, ::llc::au0_t & out_Data) {
	if_fail_fe(llc::pngFileLoad(pngData, source)); 
	return ::llc::pngDecode(pngData, out_Data); 
}

::llc::err_t	llc::pngFileLoad(::llc::SPNGData & pngData, const ::llc::vcst_t  & filename, ::llc::au0_t & out_Data) {
	::llc::au0_t					fileInMemory				= {};
	if_fail_fe(llc::fileToMemory(filename, fileInMemory));
	return ::llc::pngFileLoad(pngData, fileInMemory.as<u0_c>(), out_Data);
}

::llc::err_t	llc::pngFileLoad(::llc::SPNGData & pngData, const ::llc::vcu0_t &   source, ::llc::au0_t & out_Data, ::llc::g8bgra & out_View) {
	if_fail_fe(llc::pngFileLoad(pngData, source)); 
	return ::llc::pngDecode(pngData, out_Data, out_View); 
}

::llc::err_t	llc::pngFileLoad(::llc::SPNGData & pngData, const ::llc::vcst_t  & filename, ::llc::au0_t & out_Data, ::llc::g8bgra & out_View) {
	::llc::au0_t					fileInMemory				= {};
	if_fail_fe(llc::fileToMemory(filename, fileInMemory));
	return ::llc::pngFileLoad(pngData, fileInMemory.as<u0_c>(), out_Data, out_View);
}

::llc::err_t			llc::pngFileLoad			(::llc::SPNGData & pngData, const ::llc::vcu0_t & source, ::llc::img8bgra & out_Texture) {
	if_fail_fe(llc::pngFileLoad(pngData, source));
	if_fail_fe(out_Texture.resize(pngData.Header.Size));
	return ::llc::pngDecode(pngData, out_Texture.View);
}

::llc::err_t			llc::pngFileLoad	(::llc::SPNGData & pngData, const ::llc::vcst_t & filename, ::llc::img8bgra & out_Texture)	{
	if_fail_fef(llc::pngFileLoad(pngData, filename), "%s", ::llc::string(filename).begin());
	if_fail_fe(out_Texture.resize(pngData.Header.Size));
	return ::llc::pngDecode(pngData, out_Texture.View);
}

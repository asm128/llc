#include "llc_file.h"
#include "llc_path.h"
#include "llc_png.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(PNG_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, FILE_LOAD			, 1, "pngFileLoad() failed to load a valid file.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, SOURCE_LOAD			, 2, "pngFileLoad() failed to load valid memory.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, INVALID_SOURCE		, 3, "pngFileLoad() accepted an invalid source.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, HEADER_WIDTH		, 4, "pngFileLoad() returned the wrong width.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, HEADER_HEIGHT		, 5, "pngFileLoad() returned the wrong height.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, HEADER_COLOR_TYPE	, 6, "pngFileLoad() returned the wrong color type.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, HEADER_BIT_DEPTH	, 7, "pngFileLoad() returned the wrong bit depth.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, HEADER_INTERLACE	, 8, "pngFileLoad() returned the wrong interlace method.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, IMAGE_SIZE			, 9, "pngFileLoad() returned the wrong texel count.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, INTERLACED_TEXEL	, 10, "Interlaced and non-interlaced PNGs decoded differently.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, SOURCE_TEXEL		, 11, "File and memory PNG loads decoded differently.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, INVALID_SIGNATURE	, 12, "pngFileLoad() accepted an invalid PNG signature.");
GDEFINE_ENUM_VALUED(PNG_TEST_RESULT, METADATA_FEATURE	, 13, "pngFileLoad() failed to identify a PNG metadata chunk.");

stct SPNGTestPair {
	::llc::vcst_t	Interlaced		= {};
	::llc::vcst_t	NonInterlaced	= {};
	::llc::COLOR_TYPE ColorType		= {};
	::llc::s0_t		BitDepth		= {};
};

stxp ::llc::vcst_t PNG_SUITE_DIRECTORY = "../llc_data/pngsuite";
stxp ::llc::vcst_t PNG_INVALID_SIGNATURES[] =
	{ "xcrn0g04.png"
	, "xlfn0g04.png"
	, "xs1n0g01.png"
	, "xs2n0g01.png"
	, "xs4n0g01.png"
	, "xs7n0g01.png"
	};
stxp SPNGTestPair PNG_TEST_PAIRS[] =
	{ {"basi0g01.png", "basn0g01.png", ::llc::COLOR_TYPE_GRAYSCALE		,  1}
	, {"basi0g02.png", "basn0g02.png", ::llc::COLOR_TYPE_GRAYSCALE		,  2}
	, {"basi0g04.png", "basn0g04.png", ::llc::COLOR_TYPE_GRAYSCALE		,  4}
	, {"basi0g08.png", "basn0g08.png", ::llc::COLOR_TYPE_GRAYSCALE		,  8}
	, {"basi0g16.png", "basn0g16.png", ::llc::COLOR_TYPE_GRAYSCALE		, 16}
	, {"basi2c08.png", "basn2c08.png", ::llc::COLOR_TYPE_RGB				,  8}
	, {"basi2c16.png", "basn2c16.png", ::llc::COLOR_TYPE_RGB				, 16}
	, {"basi3p01.png", "basn3p01.png", ::llc::COLOR_TYPE_PALETTE			,  1}
	, {"basi3p02.png", "basn3p02.png", ::llc::COLOR_TYPE_PALETTE			,  2}
	, {"basi3p04.png", "basn3p04.png", ::llc::COLOR_TYPE_PALETTE			,  4}
	, {"basi3p08.png", "basn3p08.png", ::llc::COLOR_TYPE_PALETTE			,  8}
	, {"basi4a08.png", "basn4a08.png", ::llc::COLOR_TYPE_GRAYSCALE_ALPHA	,  8}
	, {"basi4a16.png", "basn4a16.png", ::llc::COLOR_TYPE_GRAYSCALE_ALPHA	, 16}
	, {"basi6a08.png", "basn6a08.png", ::llc::COLOR_TYPE_RGBA				,  8}
	, {"basi6a16.png", "basn6a16.png", ::llc::COLOR_TYPE_RGBA				, 16}
	};

stxp ::llc::kv<::llc::vcst_t, ::llc::PNG_TAG> PNG_METADATA_TESTS[] =
	{ {"ct1n0g04.png", ::llc::PNG_TAG_tEXt}
	, {"ct1n0g04.png", ::llc::PNG_TAG_gAMA}
	, {"exif2c08.png", ::llc::PNG_TAG_eXIf}
	, {"cm0n0g04.png", ::llc::PNG_TAG_tIME}
	};

sttc ::llc::err_t testPNGInvalidSource(::llc::ATestError & errors) {
	::llc::SPNGData pngData = {};
	cnst ::llc::vcu0_t emptySource;
	LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_INVALID_SOURCE, 0 <= ::llc::pngFileLoad(pngData, emptySource), "%s", "Empty source was accepted.");
	cnst ::llc::u0_t signature[] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
	LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_INVALID_SOURCE, 0 <= ::llc::pngFileLoad(pngData, signature), "%s", "Signature-only source was accepted.");
	for(::llc::u2_t iFile = 0; iFile < ::llc::size(PNG_INVALID_SIGNATURES); ++iFile) {
		::llc::string path = {};
		if_fail_fe(::llc::pathNameCompose(PNG_SUITE_DIRECTORY, PNG_INVALID_SIGNATURES[iFile], path));
		cnst ::llc::vcst_t pathView = {path.begin(), path.size()};
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_INVALID_SIGNATURE, 0 <= ::llc::pngFileLoad(pngData, pathView) , "File:'%.*s'." , LLC_VIEW_ARGS(pathView) );
	}
	rtrn 0;
}

sttc ::llc::err_t testPNGMetadata(::llc::ATestError & errors) {
	::llc::SPNGData pngData = {};
	cnst ::llc::view<cnst ::llc::kv<::llc::vcst_t, ::llc::PNG_TAG>> tests = PNG_METADATA_TESTS;
	cnst ::llc::err_t tested = tests.for_each([&](cnst ::llc::kv<::llc::vcst_t, ::llc::PNG_TAG> & test) -> ::llc::err_t {
		::llc::string path;
		if_fail_fe(::llc::pathNameCompose(PNG_SUITE_DIRECTORY, test.Key, path));
		if_fail_fef(::llc::pngFileLoad(pngData, path), "File:'%.*s'.", LLC_VIEW_ARGS(test.Key));
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_METADATA_FEATURE, 0 > pngData.Feature[test.Val], "File:'%.*s', chunk:'%.*s'.", LLC_VIEW_ARGS(test.Key), LLC_VIEW_ARGS(::llc::get_value_namev(test.Val)));
		rtrn 0;
	});
	if_fail_fe(tested);
	rtrn 0;
}

sttc ::llc::err_t testPNGLoadPairs(::llc::ATestError & errors, ::llc::vcst_t outputFolder) {
	::llc::string imageFolder;
	if_fail_fe(::llc::pathNameCompose(outputFolder, ::llc::get_value_namev(PNG_TEST_RESULT_INTERLACED_TEXEL), imageFolder));
	if_fail_fe(::llc::pathCreate(imageFolder));
	cnst ::llc::vcst_t notices[] = {"PngSuite.LICENSE", "PngSuite.README"};
	for(::llc::vcst_t notice : notices) {
		::llc::string sourcePath;
		if_fail_fe(::llc::pathNameCompose(PNG_SUITE_DIRECTORY, notice, sourcePath));
		::llc::au0_t contents;
		if_fail_fe(::llc::fileToMemory(sourcePath, contents));
		if_fail_fe(::llc::fileFromMemory(imageFolder, notice, contents, false));
	}
	always_printf("PNG fixtures: PngSuite, (c) Willem van Schaik, 1996, 2011. Original license and README accompany %.*s outputs. Filenames identify source fixtures; saved PNGs are LLC-decoded pixels re-encoded by LLC, not byte-identical originals. Expected: interlaced/non-interlaced/memory decodes have identical pixels.", LLC_VIEW_ARGS(::llc::get_value_namev(PNG_TEST_RESULT_INTERLACED_TEXEL)));
	::llc::SPNGData pngData = {};
	for(::llc::u2_t iPair = 0; iPair < ::llc::size(PNG_TEST_PAIRS); ++iPair) {
		cnst SPNGTestPair & pair = PNG_TEST_PAIRS[iPair];
		::llc::string interlacedPath = {}, nonInterlacedPath = {};
		if_fail_fe(::llc::pathNameCompose(PNG_SUITE_DIRECTORY, pair.Interlaced, interlacedPath));
		if_fail_fe(::llc::pathNameCompose(PNG_SUITE_DIRECTORY, pair.NonInterlaced, nonInterlacedPath));
		cnst ::llc::vcst_t interlacedPathView = {interlacedPath.begin(), interlacedPath.size()};
		cnst ::llc::vcst_t nonInterlacedPathView = {nonInterlacedPath.begin(), nonInterlacedPath.size()};

		::llc::img8bgra interlacedImage = {}, nonInterlacedImage = {}, sourceImage = {};
		::llc::err_t interlacedResult;
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_FILE_LOAD, ::llc::failed((interlacedResult = ::llc::pngFileLoad(pngData, interlacedPathView, interlacedImage))) , "File:'%.*s', result:%i." , LLC_VIEW_ARGS(interlacedPathView), interlacedResult );
		if(::llc::failed(interlacedResult))
			continue;
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_WIDTH, 32 != pngData.Header.Size.x , "File:'%.*s', width:%u, expected:32." , LLC_VIEW_ARGS(pair.Interlaced), pngData.Header.Size.x );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_HEIGHT, 32 != pngData.Header.Size.y , "File:'%.*s', height:%u, expected:32." , LLC_VIEW_ARGS(pair.Interlaced), pngData.Header.Size.y );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_COLOR_TYPE, pair.ColorType != pngData.Header.ColorType , "File:'%.*s', color type:%u, expected:%u." , LLC_VIEW_ARGS(pair.Interlaced), (unsigned)pngData.Header.ColorType, (unsigned)pair.ColorType );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_BIT_DEPTH, pair.BitDepth != pngData.Header.BitDepth , "File:'%.*s', bit depth:%i, expected:%i." , LLC_VIEW_ARGS(pair.Interlaced), pngData.Header.BitDepth, pair.BitDepth );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_INTERLACE, 1 != pngData.Header.MethodInterlace , "File:'%.*s', interlace:%i, expected:1." , LLC_VIEW_ARGS(pair.Interlaced), pngData.Header.MethodInterlace );

		::llc::err_t nonInterlacedResult;
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_FILE_LOAD, ::llc::failed((nonInterlacedResult = ::llc::pngFileLoad(pngData, nonInterlacedPathView, nonInterlacedImage))) , "File:'%.*s', result:%i." , LLC_VIEW_ARGS(nonInterlacedPathView), nonInterlacedResult );
		if(::llc::failed(nonInterlacedResult))
			continue;
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_WIDTH, 32 != pngData.Header.Size.x , "File:'%.*s', width:%u, expected:32." , LLC_VIEW_ARGS(pair.NonInterlaced), pngData.Header.Size.x );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_HEIGHT, 32 != pngData.Header.Size.y , "File:'%.*s', height:%u, expected:32." , LLC_VIEW_ARGS(pair.NonInterlaced), pngData.Header.Size.y );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_COLOR_TYPE, pair.ColorType != pngData.Header.ColorType , "File:'%.*s', color type:%u, expected:%u." , LLC_VIEW_ARGS(pair.NonInterlaced), (unsigned)pngData.Header.ColorType, (unsigned)pair.ColorType );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_BIT_DEPTH, pair.BitDepth != pngData.Header.BitDepth , "File:'%.*s', bit depth:%i, expected:%i." , LLC_VIEW_ARGS(pair.NonInterlaced), pngData.Header.BitDepth, pair.BitDepth );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_HEADER_INTERLACE, 0 != pngData.Header.MethodInterlace , "File:'%.*s', interlace:%i, expected:0." , LLC_VIEW_ARGS(pair.NonInterlaced), pngData.Header.MethodInterlace );

		::llc::au0_t source = {};
		if_fail_fef(::llc::fileToMemory(interlacedPathView, source), "Failed to read:'%.*s'.", LLC_VIEW_ARGS(interlacedPathView));
		::llc::err_t sourceResult;
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_SOURCE_LOAD, ::llc::failed((sourceResult = ::llc::pngFileLoad(pngData, source, sourceImage))) , "File:'%.*s', result:%i." , LLC_VIEW_ARGS(interlacedPathView), sourceResult );
		if(::llc::failed(sourceResult))
			continue;

		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_IMAGE_SIZE, 32 * 32 != interlacedImage.size() , "File:'%.*s', texels:%u, expected:1024." , LLC_VIEW_ARGS(pair.Interlaced), interlacedImage.size() );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_IMAGE_SIZE, interlacedImage.size() != nonInterlacedImage.size() , "Files:'%.*s'/'%.*s', texels:%u/%u." , LLC_VIEW_ARGS(pair.Interlaced) , LLC_VIEW_ARGS(pair.NonInterlaced) , interlacedImage.size(), nonInterlacedImage.size() );
		LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_IMAGE_SIZE, interlacedImage.size() != sourceImage.size() , "File:'%.*s', file/source texels:%u/%u." , LLC_VIEW_ARGS(pair.Interlaced), interlacedImage.size(), sourceImage.size() );
		if(32 * 32 != interlacedImage.size() || interlacedImage.size() != nonInterlacedImage.size() || interlacedImage.size() != sourceImage.size())
			continue;

		::llc::au0_t imageBytes;
		if_fail_fe(::llc::pngFileWrite(interlacedImage.View, imageBytes));
		if_fail_fe(::llc::fileFromMemory(imageFolder, pair.Interlaced, imageBytes, false));
		imageBytes.clear();
		if_fail_fe(::llc::pngFileWrite(nonInterlacedImage.View, imageBytes));
		if_fail_fe(::llc::fileFromMemory(imageFolder, pair.NonInterlaced, imageBytes, false));
		cnst ::llc::u2_t failuresBefore = testErrorCount(errors);
		for(::llc::u2_t y = 0; y < interlacedImage.metrics().y; ++y) {
			for(::llc::u2_t x = 0; x < interlacedImage.metrics().x; ++x) {
				cnst ::llc::u2_t interlacedTexel = interlacedImage[y][x];
				cnst ::llc::u2_t nonInterlacedTexel = nonInterlacedImage[y][x];
				cnst ::llc::u2_t sourceTexel = sourceImage[y][x];
				LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_INTERLACED_TEXEL, interlacedTexel != nonInterlacedTexel , "Files:'%.*s'/'%.*s', cell:{%u,%u}, interlaced:0x%08X, non-interlaced:0x%08X." , LLC_VIEW_ARGS(pair.Interlaced) , LLC_VIEW_ARGS(pair.NonInterlaced) , x, y, interlacedTexel, nonInterlacedTexel );
				LLC_TEST_CHECKF(errors, PNG_TEST_RESULT_SOURCE_TEXEL, interlacedTexel != sourceTexel , "File:'%.*s', cell:{%u,%u}, file:0x%08X, source:0x%08X." , LLC_VIEW_ARGS(pair.Interlaced) , x, y, interlacedTexel, sourceTexel );
			}
		}
		always_printf("PNG pair '%.*s' / '%.*s': expected 32x32, color type:%u, bit depth:%i; actual:%ux%u / %ux%u; file-load returns:%i/%i, memory-load:%i; pixel comparison:%s. Images: %.*s.", LLC_VIEW_ARGS(pair.Interlaced), LLC_VIEW_ARGS(pair.NonInterlaced), (::llc::u2_t)pair.ColorType, pair.BitDepth, interlacedImage.metrics().x, interlacedImage.metrics().y, nonInterlacedImage.metrics().x, nonInterlacedImage.metrics().y, interlacedResult, nonInterlacedResult, sourceResult, testErrorCount(errors) == failuresBefore ? "PASS" : "FAIL", LLC_VIEW_ARGS(::llc::get_value_namev(PNG_TEST_RESULT_INTERLACED_TEXEL)));
	}
	rtrn 0;
}

::llc::err_t test_png(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(::testPNGInvalidSource(errors));
	if_fail_fe(::testPNGMetadata(errors));
	rtrn ::testPNGLoadPairs(errors, outputFolder);
}

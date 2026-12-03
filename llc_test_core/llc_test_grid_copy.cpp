#include "llc_color.h"
#include "llc_grid_copy.h"
#include "llc_test_core.h"

GDEFINE_ENUM_TYPE(GRID_COPY_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_COPY_RESULT                         ,  1, "grid_copy_ex() reported the wrong copied-cell count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_COPY_CELL                           ,  2, "grid_copy_ex() changed the wrong destination cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_ALPHA_RESULT                        ,  3, "grid_copy_alpha_ex() reported the wrong visited-cell count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_ALPHA_CELL                          ,  4, "grid_copy_alpha_ex() changed the wrong destination cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_COLOR_RESULT                        ,  5, "Colored grid_copy_alpha_ex() reported the wrong visited-cell count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_COLOR_CELL                          ,  6, "Colored grid_copy_alpha_ex() changed the wrong destination cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_BLEND_RESULT                        ,  7, "grid_copy_blend_ex() reported the wrong visited-cell count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_BLEND_CELL                          ,  8, "grid_copy_blend_ex() produced the wrong blended destination cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_BLEND_SEMANTICS                     ,  9, "grid_copy_blend_ex() changed established alpha or channel semantics.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_ZERO_RESULT                         , 10, "A zero-sized _ex operation reported a nonzero result.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_ZERO_CELL                           , 11, "A zero-sized _ex operation changed destination storage.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_INVALID_BOUNDS                      , 12, "An _ex operation accepted or wrote outside an invalid positive offset.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EX_SIGNED_WIDTH                        , 13, "An _ex operation mishandled an established signed or wide coordinate type.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_RECT_SOURCE_OFFSET_RESULT     , 14, "Destination-rectangle/source-offset grid_copy() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_RECT_SOURCE_OFFSET_CELL       , 15, "Destination-rectangle/source-offset grid_copy() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_SOURCE_OFFSET_RESULT          , 16, "Destination-offset/source-offset grid_copy() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_SOURCE_OFFSET_CELL            , 17, "Destination-offset/source-offset grid_copy() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_RECT_RESULT                   , 18, "Destination-rectangle grid_copy() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_RECT_CELL                     , 19, "Destination-rectangle grid_copy() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_OFFSET_RESULT                 , 20, "Destination-offset grid_copy() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_DST_OFFSET_CELL                   , 21, "Destination-offset grid_copy() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_WHOLE_RESULT                      , 22, "Whole-grid grid_copy() reported the wrong count for unequal grid sizes.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_WHOLE_CELL                        , 23, "Whole-grid grid_copy() changed the wrong cell for unequal grid sizes.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_SOURCE_RECT_RESULT               , 24, "Destination-offset/source-rectangle grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_SOURCE_RECT_CELL                 , 25, "Destination-offset/source-rectangle grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_RECT_SOURCE_OFFSET_RESULT    , 26, "Destination-rectangle/source-offset grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_RECT_SOURCE_OFFSET_CELL      , 27, "Destination-rectangle/source-offset grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_SOURCE_OFFSET_RESULT         , 28, "Destination-offset/source-offset grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_SOURCE_OFFSET_CELL           , 29, "Destination-offset/source-offset grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_RECT_RESULT                  , 30, "Destination-rectangle grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_RECT_CELL                    , 31, "Destination-rectangle grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_OFFSET_RESULT                , 32, "Destination-offset grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_DST_OFFSET_CELL                  , 33, "Destination-offset grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COLOR_DST_OFFSET_RESULT                , 34, "Colored destination-offset grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COLOR_DST_OFFSET_CELL                  , 35, "Colored destination-offset grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_WHOLE_RESULT                     , 36, "Whole-grid grid_copy_alpha() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ALPHA_WHOLE_CELL                       , 37, "Whole-grid grid_copy_alpha() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_RECT_SOURCE_OFFSET_RESULT    , 38, "Destination-rectangle/source-offset grid_copy_blend() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_RECT_SOURCE_OFFSET_CELL      , 39, "Destination-rectangle/source-offset grid_copy_blend() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_SOURCE_OFFSET_RESULT         , 40, "Destination-offset/source-offset grid_copy_blend() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_SOURCE_OFFSET_CELL           , 41, "Destination-offset/source-offset grid_copy_blend() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_RECT_RESULT                  , 42, "Destination-rectangle grid_copy_blend() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_RECT_CELL                    , 43, "Destination-rectangle grid_copy_blend() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_OFFSET_RESULT                , 44, "Destination-offset grid_copy_blend() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_DST_OFFSET_CELL                  , 45, "Destination-offset grid_copy_blend() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_WHOLE_RESULT                     , 46, "Whole-grid grid_copy_blend() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_WHOLE_CELL                       , 47, "Whole-grid grid_copy_blend() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EDGE_RESULT                            , 48, "Destination-offset grid_copy() reported the wrong edge or corner count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, EDGE_CELL                              , 49, "Destination-offset grid_copy() changed the wrong edge or corner cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ZERO_RECT_RESULT                       , 50, "A zero-area rectangle overload reported a nonzero result.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ZERO_RECT_CELL                         , 51, "A zero-area rectangle overload changed destination storage.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, FULLY_OUTSIDE_RESULT                   , 52, "A fully outside copy reported a nonzero result.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, FULLY_OUTSIDE_CELL                     , 53, "A fully outside copy changed destination storage.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, VERTICAL_GATE                          , 54, "A vertically outside request entered the _ex path instead of returning zero.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, SOURCE_BOUNDS                          , 55, "A negative or vertically outside source request was not intersected safely.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, ZERO_WIDTH                             , 56, "A zero-width grid entered row iteration instead of returning zero.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_NEGATIVE_SOURCE_RESULT           , 57, "grid_copy_blend_ex() misreported a negatively offset source region.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_NEGATIVE_SOURCE_CELL             , 58, "grid_copy_blend_ex() skipped a valid negatively offset source cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_SOURCE_RECT_RESULT                 , 59, "Destination-offset/source-rectangle grid_copy() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, COPY_SOURCE_RECT_CELL                   , 60, "Destination-offset/source-rectangle grid_copy() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_SOURCE_RECT_RESULT                , 61, "Destination-offset/source-rectangle grid_copy_blend() reported the wrong count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BLEND_SOURCE_RECT_CELL                  , 62, "Destination-offset/source-rectangle grid_copy_blend() changed the wrong cell.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BOUNDED_COPY_RESULT                     , 63, "Bounded grid_copy() reported the wrong clipped count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BOUNDED_COPY_CELL                       , 64, "Bounded grid_copy() changed a cell outside its destination bound.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BOUNDED_ALPHA_RESULT                    , 65, "Bounded grid_copy_alpha() reported the wrong clipped count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BOUNDED_ALPHA_CELL                      , 66, "Bounded grid_copy_alpha() changed a cell outside its destination bound.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BOUNDED_BLEND_RESULT                    , 67, "Bounded grid_copy_blend() reported the wrong clipped count.");
GDEFINE_ENUM_VALUED(GRID_COPY_TEST_RESULT, BOUNDED_BLEND_CELL                      , 68, "Bounded grid_copy_blend() changed a cell outside its destination bound.");

stxp ::llc::u2_t GRID_COPY_SENTINEL = 0xCFCFCFCFU;

tplt<tpnm TEnum, tpnm T>
sttc ::llc::err_t testCopyCells
	( ::llc::ATestError & errors
	, TEnum result
	, cnst ::llc::grid<T> & destination
	, cnst ::llc::grid<T> & source
	, cnst ::llc::rect2s2_t & expectedDestination
	, cnst ::llc::n2s2_t & expectedSourceOffset
	, cnst T & sentinel
	) {
	cnst ::llc::rect2s2_t sourceBounds = {{}, source.metrics().s2()};
	destination.metrics().enumerate([&](::llc::u2_t &, ::llc::n2u2_t & destinationCell) {
		cnst ::llc::n2s2_t destinationCoord = destinationCell.s2();
		T expected = sentinel;
		if(::llc::in_range(destinationCoord, expectedDestination)) {
			cnst ::llc::n2s2_t sourceCoord = expectedSourceOffset + destinationCoord - expectedDestination.Offset;
			if(::llc::in_range(sourceCoord, sourceBounds))
				expected = source[sourceCoord.u2()];
		}
		LLC_TEST_CHECKF(errors, result, destination[destinationCell] != expected, "Destination:{%i,%i} did not match the explicit LLC rectangle mapping.", destinationCoord.x, destinationCoord.y);
		rtrn 0;
	});
	rtrn 0;
}

tplt<tpnm TEnum, tpnm T>
sttc ::llc::err_t testAlphaCells
	( ::llc::ATestError & errors
	, TEnum result
	, cnst ::llc::grid<T> & destination
	, cnst ::llc::grid<T> & source
	, cnst ::llc::rect2s2_t & expectedDestination
	, cnst ::llc::n2s2_t & expectedSourceOffset
	, cnst T & comparand
	, cnst T & sentinel
	) {
	cnst ::llc::rect2s2_t sourceBounds = {{}, source.metrics().s2()};
	destination.metrics().enumerate([&](::llc::u2_t &, ::llc::n2u2_t & destinationCell) {
		cnst ::llc::n2s2_t destinationCoord = destinationCell.s2();
		T expected = sentinel;
		if(::llc::in_range(destinationCoord, expectedDestination)) {
			cnst ::llc::n2s2_t sourceCoord = expectedSourceOffset + destinationCoord - expectedDestination.Offset;
			if(::llc::in_range(sourceCoord, sourceBounds) && source[sourceCoord.u2()] != comparand)
				expected = source[sourceCoord.u2()];
		}
		LLC_TEST_CHECKF(errors, result, destination[destinationCell] != expected, "Destination:{%i,%i} did not match the explicit LLC alpha rectangle mapping.", destinationCoord.x, destinationCoord.y);
		rtrn 0;
	});
	rtrn 0;
}

tplt<tpnm TEnum, tpnm T>
sttc ::llc::err_t testColoredAlphaCells
	( ::llc::ATestError & errors
	, TEnum result
	, cnst ::llc::grid<T> & destination
	, cnst ::llc::grid<T> & source
	, cnst ::llc::rect2s2_t & expectedDestination
	, cnst ::llc::n2s2_t & expectedSourceOffset
	, cnst T & comparand
	, cnst T & color
	, cnst T & sentinel
	) {
	cnst ::llc::rect2s2_t sourceBounds = {{}, source.metrics().s2()};
	destination.metrics().enumerate([&](::llc::u2_t &, ::llc::n2u2_t & destinationCell) {
		cnst ::llc::n2s2_t destinationCoord = destinationCell.s2();
		T expected = sentinel;
		if(::llc::in_range(destinationCoord, expectedDestination)) {
			cnst ::llc::n2s2_t sourceCoord = expectedSourceOffset + destinationCoord - expectedDestination.Offset;
			if(::llc::in_range(sourceCoord, sourceBounds) && source[sourceCoord.u2()] != comparand)
				expected = color;
		}
		LLC_TEST_CHECKF(errors, result, destination[destinationCell] != expected, "Destination:{%i,%i} did not match the explicit LLC colored-alpha rectangle mapping.", destinationCoord.x, destinationCoord.y);
		rtrn 0;
	});
	rtrn 0;
}

tplt<tpnm TEnum>
sttc ::llc::err_t testBlendCells
	( ::llc::ATestError & errors
	, TEnum result
	, cnst ::llc::grid<::llc::SColorBGRA> & destination
	, cnst ::llc::grid<::llc::SColorBGRA> & source
	, cnst ::llc::rect2s2_t & expectedDestination
	, cnst ::llc::n2s2_t & expectedSourceOffset
	, cnst ::llc::SColorBGRA & sentinel
	) {
	cnst ::llc::rect2s2_t sourceBounds = {{}, source.metrics().s2()};
	destination.metrics().enumerate([&](::llc::u2_t &, ::llc::n2u2_t & destinationCell) {
		cnst ::llc::n2s2_t destinationCoord = destinationCell.s2();
		::llc::SColorBGRA expected = sentinel;
		if(::llc::in_range(destinationCoord, expectedDestination)) {
			cnst ::llc::n2s2_t sourceCoord = expectedSourceOffset + destinationCoord - expectedDestination.Offset;
			if(::llc::in_range(sourceCoord, sourceBounds)) {
				cnst ::llc::SColorBGRA & sourceCell = source[sourceCoord.u2()];
				if(sourceCell.a)
					expected = ::llc::interpolate_linear(sentinel, sourceCell, sourceCell.a / 255.0);
			}
		}
		LLC_TEST_CHECKF(errors, result, destination[destinationCell] != expected, "Destination:{%i,%i} did not match the explicit LLC blend rectangle mapping.", destinationCoord.x, destinationCoord.y);
		rtrn 0;
	});
	rtrn 0;
}

sttc ::llc::err_t testGridCopyPrimitives(::llc::ATestError & errors) {
	::llc::u2_t sourceCells[4][4] = {{1, 2, 3, 4}, {5, 0, 7, 8}, {9, 10, 0, 12}, {13, 14, 15, 16}};
	cnst ::llc::grid<::llc::u2_t> source = {sourceCells};
	::llc::u2_t destinationCells[6][6] = {};
	::llc::grid<::llc::u2_t> destination = {destinationCells};
	cnst ::llc::rect2s2_t expectedRegion = {{1, 2}, {2, 2}};
	cnst ::llc::n2s2_t sourceOffset = {1, 1};
	cnst ::llc::n2s2_t destinationOffset = expectedRegion.Offset;
	cnst ::llc::n2s2_t size = expectedRegion.Size;

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t copyResult = ::llc::grid_copy_ex(destination, source, size, destinationOffset, sourceOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_COPY_RESULT, 4 != copyResult, "Result:%i, expected:4.", copyResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_COPY_CELL, destination, source, expectedRegion, sourceOffset, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t alphaResult = ::llc::grid_copy_alpha_ex(destination, source, size, destinationOffset, sourceOffset, ::llc::u2_t(0));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_ALPHA_RESULT, 4 != alphaResult, "Result:%i, expected:4.", alphaResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_EX_ALPHA_CELL, destination, source, expectedRegion, sourceOffset, ::llc::u2_t(0), GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t colorResult = ::llc::grid_copy_alpha_ex(destination, source, size, destinationOffset, sourceOffset, ::llc::u2_t(0), ::llc::u2_t(77));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_COLOR_RESULT, 4 != colorResult, "Result:%i, expected:4.", colorResult);
	if_fail_fe(testColoredAlphaCells(errors, GRID_COPY_TEST_RESULT_EX_COLOR_CELL, destination, source, expectedRegion, sourceOffset, ::llc::u2_t(0), ::llc::u2_t(77), GRID_COPY_SENTINEL));

	::llc::SColorBGRA blendSourceCells[2][2] = {{{100, 110, 120, 0}, {110, 120, 130, 255}}, {{210, 220, 230, 128}, {50, 60, 70, 1}}};
	cnst ::llc::grid<::llc::SColorBGRA> blendSource = {blendSourceCells};
	::llc::SColorBGRA blendDestinationCells[4][4] = {};
	::llc::grid<::llc::SColorBGRA> blendDestination = {blendDestinationCells};
	cnst ::llc::SColorBGRA blendSentinel = {10, 20, 30, 40};
	cnst ::llc::rect2s2_t blendRegion = {{1, 1}, {2, 2}};
	if_fail_fe(blendDestination.fill(blendSentinel));
	cnst ::llc::err_t blendResult = ::llc::grid_copy_blend_ex(blendDestination, blendSource, blendRegion.Size, blendRegion.Offset, ::llc::n2s2_t{});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_BLEND_RESULT, 4 != blendResult, "Result:%i, expected:4.", blendResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_EX_BLEND_CELL, blendDestination, blendSource, blendRegion, {}, blendSentinel));
	cnst ::llc::SColorBGRA opaqueExpected = {110, 120, 130, 40};
	cnst ::llc::SColorBGRA halfExpected = {109, 119, 129, 40};
	cnst ::llc::SColorBGRA lowExpected = {9, 19, 29, 40};
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_BLEND_SEMANTICS, blendDestination[1][1] != blendSentinel);
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_BLEND_SEMANTICS, blendDestination[1][2] != opaqueExpected);
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_BLEND_SEMANTICS, blendDestination[2][1] != halfExpected);
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_BLEND_SEMANTICS, blendDestination[2][2] != lowExpected);

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_ZERO_RESULT, 0 != ::llc::grid_copy_ex(destination, source, ::llc::n2s2_t{}, {}, {}));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_ZERO_RESULT, 0 != ::llc::grid_copy_alpha_ex(destination, source, ::llc::n2s2_t{}, {}, {}, ::llc::u2_t(0)));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_ZERO_RESULT, 0 != ::llc::grid_copy_alpha_ex(destination, source, ::llc::n2s2_t{}, {}, {}, ::llc::u2_t(0), ::llc::u2_t(77)));
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_ZERO_CELL, destination, source, {}, {}, GRID_COPY_SENTINEL));
	if_fail_fe(blendDestination.fill(blendSentinel));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_ZERO_RESULT, 0 != ::llc::grid_copy_blend_ex(blendDestination, blendSource, ::llc::n2s2_t{}, {}, {}));
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_EX_ZERO_CELL, blendDestination, blendSource, {}, {}, blendSentinel));

#ifdef LLC_WINDOWS
	::llc::err_t invalidCopy = -1, invalidAlpha = -1, invalidColor = -1, invalidBlend = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { invalidCopy = ::llc::grid_copy_ex(destination, source, ::llc::n2s2_t{1, 1}, ::llc::n2s2_t{6, 0}, ::llc::n2s2_t{}); }));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { invalidAlpha = ::llc::grid_copy_alpha_ex(destination, source, ::llc::n2s2_t{1, 1}, ::llc::n2s2_t{6, 0}, ::llc::n2s2_t{}, ::llc::u2_t(0)); }));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { invalidColor = ::llc::grid_copy_alpha_ex(destination, source, ::llc::n2s2_t{1, 1}, ::llc::n2s2_t{6, 0}, ::llc::n2s2_t{}, ::llc::u2_t(0), ::llc::u2_t(77)); }));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { invalidBlend = ::llc::grid_copy_blend_ex(blendDestination, blendSource, ::llc::n2s2_t{1, 1}, ::llc::n2s2_t{4, 0}, ::llc::n2s2_t{}); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, invalidCopy || invalidAlpha || invalidColor || invalidBlend, "Results:%i,%i,%i,%i, expected all zero.", invalidCopy, invalidAlpha, invalidColor, invalidBlend);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, destination, source, {}, {}, GRID_COPY_SENTINEL));
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, blendDestination, blendSource, {}, {}, blendSentinel));
#endif

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t unsignedResult = ::llc::grid_copy_ex(destination, source, ::llc::n2u2_t{1, 1}, ::llc::n2u2_t{2, 3}, ::llc::n2u2_t{3, 2});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_SIGNED_WIDTH, 1 != unsignedResult, "Unsigned result:%i, expected:1.", unsignedResult);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_SIGNED_WIDTH, destination[3][2] != source[2][3], "Unsigned destination value:%u, expected:%u.", destination[3][2], source[2][3]);

	cnst ::llc::u3_t adjacentWidth = (::llc::u3_t)-1;
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t wideSizeResult = ::llc::grid_copy(destination, source, ::llc::n2u3_t{}, ::llc::rect2u3_t{{}, {adjacentWidth, 1}});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_SIGNED_WIDTH, 4 != wideSizeResult, "Wide-size result:%i, expected:4 clipped cells.", wideSizeResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_SIGNED_WIDTH, destination, source, ::llc::rect2s2_t{{}, {4, 1}}, {}, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t wideOffsetResult = ::llc::grid_copy(destination, source, ::llc::n2u3_t{adjacentWidth, 0});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_SIGNED_WIDTH, 0 != wideOffsetResult, "Wide-offset result:%i, expected:0.", wideOffsetResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_SIGNED_WIDTH, destination, source, {}, {}, GRID_COPY_SENTINEL));
#ifdef LLC_WINDOWS
	::llc::err_t invalidWide = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { invalidWide = ::llc::grid_copy_ex(destination, source, ::llc::n2u3_t{1, 1}, ::llc::n2u3_t{adjacentWidth, 0}, ::llc::n2u3_t{}); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, 0 != invalidWide, "Wide invalid result:%i, expected:0.", invalidWide);
	cnst ::llc::s3_t minimumWide = (-0x7FFFFFFFFFFFFFFFLL - 1);
	::llc::err_t minimumDestinationResult = -1, minimumSourceResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { minimumDestinationResult = ::llc::grid_copy_ex(destination, source, ::llc::n2s3_t{0x7FFFFFFFFFFFFFFFLL, 1}, ::llc::n2s3_t{minimumWide, 0}, ::llc::n2s3_t{}); }));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { minimumSourceResult = ::llc::grid_copy_ex(destination, source, ::llc::n2s3_t{0x7FFFFFFFFFFFFFFFLL, 1}, ::llc::n2s3_t{}, ::llc::n2s3_t{minimumWide, 0}); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, minimumDestinationResult || minimumSourceResult, "Signed-minimum results:%i,%i, expected both zero.", minimumDestinationResult, minimumSourceResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, destination, source, {}, {}, GRID_COPY_SENTINEL));
	::llc::err_t minimumWrapperResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, ::llc::testThrows([&]() { minimumWrapperResult = ::llc::grid_copy(destination, source, ::llc::n2s3_t{}, ::llc::n2s3_t{minimumWide, 0}); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, minimumWrapperResult, "Signed-minimum wrapper result:%i, expected zero.", minimumWrapperResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EX_INVALID_BOUNDS, destination, source, {}, {}, GRID_COPY_SENTINEL));
#endif
	rtrn 0;
}

sttc ::llc::err_t testGridCopyOverloads(::llc::ATestError & errors) {
	::llc::u2_t sourceCells[4][4] = {{1, 2, 3, 4}, {5, 0, 7, 8}, {9, 10, 0, 12}, {13, 14, 15, 16}};
	cnst ::llc::grid<::llc::u2_t> source = {sourceCells};
	::llc::u2_t destinationCells[6][6] = {};
	::llc::grid<::llc::u2_t> destination = {destinationCells};

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::rect2s2_t destinationRect = {{1, 1}, {2, 2}};
	cnst ::llc::n2s2_t sourceOffset = {1, 1};
	cnst ::llc::err_t destinationRectSourceResult = ::llc::grid_copy(destination, source, destinationRect, sourceOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COPY_DST_RECT_SOURCE_OFFSET_RESULT, 4 != destinationRectSourceResult, "Result:%i, expected:4.", destinationRectSourceResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_COPY_DST_RECT_SOURCE_OFFSET_CELL, destination, source, destinationRect, sourceOffset, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::n2s2_t destinationOffset = {1, 1};
	cnst ::llc::rect2s2_t sourceRect = {sourceOffset, {2, 2}};
	cnst ::llc::err_t sourceRectResult = ::llc::grid_copy(destination, source, destinationOffset, sourceRect);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COPY_SOURCE_RECT_RESULT, 4 != sourceRectResult, "Result:%i, expected:4.", sourceRectResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_COPY_SOURCE_RECT_CELL, destination, source, destinationRect, sourceOffset, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::rect2s2_t offsetRegion = {destinationOffset, {3, 3}};
	cnst ::llc::err_t offsetSourceResult = ::llc::grid_copy(destination, source, destinationOffset, sourceOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COPY_DST_SOURCE_OFFSET_RESULT, 9 != offsetSourceResult, "Result:%i, expected:9.", offsetSourceResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_COPY_DST_SOURCE_OFFSET_CELL, destination, source, offsetRegion, sourceOffset, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t destinationRectResult = ::llc::grid_copy(destination, source, destinationRect);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COPY_DST_RECT_RESULT, 4 != destinationRectResult, "Result:%i, expected:4.", destinationRectResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_COPY_DST_RECT_CELL, destination, source, destinationRect, {}, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::n2u2_t unsignedDestinationOffset = {1, 1};
	cnst ::llc::rect2s2_t destinationOffsetRegion = {unsignedDestinationOffset.s2(), source.metrics().s2()};
	cnst ::llc::err_t destinationOffsetResult = ::llc::grid_copy(destination, source, unsignedDestinationOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COPY_DST_OFFSET_RESULT, 16 != destinationOffsetResult, "Result:%i, expected:16.", destinationOffsetResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_COPY_DST_OFFSET_CELL, destination, source, destinationOffsetRegion, {}, GRID_COPY_SENTINEL));

	::llc::u2_t smallDestinationCells[5][3] = {};
	::llc::grid<::llc::u2_t> smallDestination = {smallDestinationCells};
	if_fail_fe(smallDestination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t wholeResult = ::llc::grid_copy(smallDestination, source);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COPY_WHOLE_RESULT, 12 != wholeResult, "Result:%i, expected:12.", wholeResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_COPY_WHOLE_CELL, smallDestination, source, ::llc::rect2s2_t{{}, {3, 4}}, {}, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::rect2s2_t destinationBounds = {{2, 2}, {2, 2}};
	cnst ::llc::rect2s2_t boundedRequest = {{1, 1}, {4, 4}};
	cnst ::llc::err_t boundedResult = ::llc::grid_copy(destination, source, destinationBounds, boundedRequest, ::llc::n2s2_t{});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BOUNDED_COPY_RESULT, 4 != boundedResult, "Result:%i, expected:4.", boundedResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_BOUNDED_COPY_CELL, destination, source, destinationBounds, ::llc::n2s2_t{1, 1}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::u3_t maximumWide = (::llc::u3_t)-1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_BOUNDED_COPY_RESULT, 0 != ::llc::grid_copy(destination, source, ::llc::rect2u3_t{{maximumWide, 0}, {1, 1}}, ::llc::rect2u3_t{{}, {1, 1}}, ::llc::n2u3_t{}));
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_BOUNDED_COPY_CELL, destination, source, {}, {}, GRID_COPY_SENTINEL));
	rtrn 0;
}

sttc ::llc::err_t testGridAlphaOverloads(::llc::ATestError & errors) {
	::llc::u2_t sourceCells[4][4] = {{1, 2, 3, 4}, {5, 0, 7, 8}, {9, 10, 0, 12}, {13, 14, 15, 16}};
	cnst ::llc::grid<::llc::u2_t> source = {sourceCells};
	::llc::u2_t destinationCells[6][6] = {};
	::llc::grid<::llc::u2_t> destination = {destinationCells};
	cnst ::llc::u2_t comparand = 0;
	cnst ::llc::n2s2_t destinationOffset = {1, 1};
	cnst ::llc::n2s2_t sourceOffset = {1, 1};
	cnst ::llc::rect2s2_t sourceRect = {sourceOffset, {2, 2}};
	cnst ::llc::rect2s2_t destinationRect = {destinationOffset, {2, 2}};

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t sourceRectResult = ::llc::grid_copy_alpha(destination, source, destinationOffset, sourceRect, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ALPHA_SOURCE_RECT_RESULT, 4 != sourceRectResult, "Result:%i, expected:4.", sourceRectResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_ALPHA_SOURCE_RECT_CELL, destination, source, destinationRect, sourceOffset, comparand, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t destinationRectSourceResult = ::llc::grid_copy_alpha(destination, source, destinationRect, sourceOffset, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_RECT_SOURCE_OFFSET_RESULT, 4 != destinationRectSourceResult, "Result:%i, expected:4.", destinationRectSourceResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_RECT_SOURCE_OFFSET_CELL, destination, source, destinationRect, sourceOffset, comparand, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::rect2s2_t offsetRegion = {destinationOffset, {3, 3}};
	cnst ::llc::err_t offsetSourceResult = ::llc::grid_copy_alpha(destination, source, destinationOffset, sourceOffset, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_SOURCE_OFFSET_RESULT, 9 != offsetSourceResult, "Result:%i, expected:9.", offsetSourceResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_SOURCE_OFFSET_CELL, destination, source, offsetRegion, sourceOffset, comparand, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t destinationRectResult = ::llc::grid_copy_alpha(destination, source, destinationRect, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_RECT_RESULT, 4 != destinationRectResult, "Result:%i, expected:4.", destinationRectResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_RECT_CELL, destination, source, destinationRect, {}, comparand, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::rect2s2_t destinationOffsetRegion = {destinationOffset, source.metrics().s2()};
	cnst ::llc::err_t destinationOffsetResult = ::llc::grid_copy_alpha(destination, source, destinationOffset, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_OFFSET_RESULT, 16 != destinationOffsetResult, "Result:%i, expected:16.", destinationOffsetResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_ALPHA_DST_OFFSET_CELL, destination, source, destinationOffsetRegion, {}, comparand, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::u2_t color = 77;
	cnst ::llc::err_t colorResult = ::llc::grid_copy_alpha(destination, source, destinationOffset, comparand, color);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_COLOR_DST_OFFSET_RESULT, 16 != colorResult, "Result:%i, expected:16.", colorResult);
	if_fail_fe(testColoredAlphaCells(errors, GRID_COPY_TEST_RESULT_COLOR_DST_OFFSET_CELL, destination, source, destinationOffsetRegion, {}, comparand, color, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t wholeResult = ::llc::grid_copy_alpha(destination, source, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ALPHA_WHOLE_RESULT, 16 != wholeResult, "Result:%i, expected:16.", wholeResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_ALPHA_WHOLE_CELL, destination, source, ::llc::rect2s2_t{{}, source.metrics().s2()}, {}, comparand, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::rect2s2_t destinationBounds = {{2, 2}, {2, 2}};
	cnst ::llc::rect2s2_t boundedRequest = {{1, 1}, {4, 4}};
	cnst ::llc::err_t boundedResult = ::llc::grid_copy_alpha(destination, source, destinationBounds, boundedRequest, ::llc::n2s2_t{}, comparand);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BOUNDED_ALPHA_RESULT, 4 != boundedResult, "Result:%i, expected:4.", boundedResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_BOUNDED_ALPHA_CELL, destination, source, destinationBounds, ::llc::n2s2_t{1, 1}, comparand, GRID_COPY_SENTINEL));
	rtrn 0;
}

sttc ::llc::err_t testGridBlendOverloads(::llc::ATestError & errors) {
	::llc::SColorBGRA sourceCells[4][4] =
		{ {{10, 20, 30, 0}, {20, 30, 40, 255}, {30, 40, 50, 128}, {40, 50, 60, 255}}
		, {{50, 60, 70, 255}, {60, 70, 80, 0}, {70, 80, 90, 255}, {80, 90, 100, 128}}
		, {{90, 100, 110, 128}, {100, 110, 120, 255}, {110, 120, 130, 0}, {120, 130, 140, 255}}
		, {{130, 140, 150, 255}, {140, 150, 160, 128}, {150, 160, 170, 255}, {160, 170, 180, 0}}
		};
	cnst ::llc::grid<::llc::SColorBGRA> source = {sourceCells};
	::llc::SColorBGRA destinationCells[6][6] = {};
	::llc::grid<::llc::SColorBGRA> destination = {destinationCells};
	cnst ::llc::SColorBGRA sentinel = {5, 15, 25, 35};
	cnst ::llc::n2s2_t destinationOffset = {1, 1};
	cnst ::llc::n2s2_t sourceOffset = {1, 1};
	cnst ::llc::rect2s2_t destinationRect = {destinationOffset, {2, 2}};
	cnst ::llc::rect2s2_t sourceRect = {sourceOffset, {2, 2}};

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::err_t sourceRectResult = ::llc::grid_copy_blend(destination, source, destinationOffset, sourceRect);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_SOURCE_RECT_RESULT, 4 != sourceRectResult, "Result:%i, expected:4.", sourceRectResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_SOURCE_RECT_CELL, destination, source, destinationRect, sourceOffset, sentinel));

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::err_t destinationRectSourceResult = ::llc::grid_copy_blend(destination, source, destinationRect, sourceOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_DST_RECT_SOURCE_OFFSET_RESULT, 4 != destinationRectSourceResult, "Result:%i, expected:4.", destinationRectSourceResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_DST_RECT_SOURCE_OFFSET_CELL, destination, source, destinationRect, sourceOffset, sentinel));

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::rect2s2_t offsetRegion = {destinationOffset, {3, 3}};
	cnst ::llc::err_t offsetSourceResult = ::llc::grid_copy_blend(destination, source, destinationOffset, sourceOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_DST_SOURCE_OFFSET_RESULT, 9 != offsetSourceResult, "Result:%i, expected:9.", offsetSourceResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_DST_SOURCE_OFFSET_CELL, destination, source, offsetRegion, sourceOffset, sentinel));

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::err_t destinationRectResult = ::llc::grid_copy_blend(destination, source, destinationRect);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_DST_RECT_RESULT, 4 != destinationRectResult, "Result:%i, expected:4.", destinationRectResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_DST_RECT_CELL, destination, source, destinationRect, {}, sentinel));

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::rect2s2_t destinationOffsetRegion = {destinationOffset, source.metrics().s2()};
	cnst ::llc::err_t destinationOffsetResult = ::llc::grid_copy_blend(destination, source, destinationOffset);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_DST_OFFSET_RESULT, 16 != destinationOffsetResult, "Result:%i, expected:16.", destinationOffsetResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_DST_OFFSET_CELL, destination, source, destinationOffsetRegion, {}, sentinel));

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::err_t wholeResult = ::llc::grid_copy_blend(destination, source);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_WHOLE_RESULT, 16 != wholeResult, "Result:%i, expected:16.", wholeResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_WHOLE_CELL, destination, source, ::llc::rect2s2_t{{}, source.metrics().s2()}, {}, sentinel));

	if_fail_fe(destination.fill(sentinel));
	cnst ::llc::rect2s2_t destinationBounds = {{2, 2}, {2, 2}};
	cnst ::llc::rect2s2_t boundedRequest = {{1, 1}, {4, 4}};
	cnst ::llc::err_t boundedResult = ::llc::grid_copy_blend(destination, source, destinationBounds, boundedRequest, ::llc::n2s2_t{});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BOUNDED_BLEND_RESULT, 4 != boundedResult, "Result:%i, expected:4.", boundedResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BOUNDED_BLEND_CELL, destination, source, destinationBounds, ::llc::n2s2_t{1, 1}, sentinel));
	if_fail_fe(destination.fill(sentinel));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_BOUNDED_BLEND_RESULT, 0 != ::llc::grid_copy_blend(destination, source, destinationBounds, ::llc::rect2s2_t{{0, 0}, {1, 1}}, ::llc::n2s2_t{}));
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BOUNDED_BLEND_CELL, destination, source, {}, {}, sentinel));
	rtrn 0;
}

sttc ::llc::err_t testGridCopyEdges(::llc::ATestError & errors) {
	::llc::u2_t sourceCells[4][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}};
	cnst ::llc::grid<::llc::u2_t> source = {sourceCells};
	::llc::u2_t destinationCells[4][4] = {};
	::llc::grid<::llc::u2_t> destination = {destinationCells};

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t topLeft = ::llc::grid_copy(destination, source, ::llc::n2s2_t{-3, -3});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 1 != topLeft, "Top-left result:%i, expected:1.", topLeft);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{0, 0}, {1, 1}}, {3, 3}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t top = ::llc::grid_copy(destination, source, ::llc::n2s2_t{0, -3});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 4 != top, "Top result:%i, expected:4.", top);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{0, 0}, {4, 1}}, {0, 3}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t topRight = ::llc::grid_copy(destination, source, ::llc::n2s2_t{3, -3});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 1 != topRight, "Top-right result:%i, expected:1.", topRight);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{3, 0}, {1, 1}}, {0, 3}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t right = ::llc::grid_copy(destination, source, ::llc::n2s2_t{3, 0});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 4 != right, "Right result:%i, expected:4.", right);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{3, 0}, {1, 4}}, {0, 0}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t bottomRight = ::llc::grid_copy(destination, source, ::llc::n2s2_t{3, 3});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 1 != bottomRight, "Bottom-right result:%i, expected:1.", bottomRight);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{3, 3}, {1, 1}}, {0, 0}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t bottom = ::llc::grid_copy(destination, source, ::llc::n2s2_t{0, 3});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 4 != bottom, "Bottom result:%i, expected:4.", bottom);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{0, 3}, {4, 1}}, {0, 0}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t bottomLeft = ::llc::grid_copy(destination, source, ::llc::n2s2_t{-3, 3});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 1 != bottomLeft, "Bottom-left result:%i, expected:1.", bottomLeft);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{0, 3}, {1, 1}}, {3, 0}, GRID_COPY_SENTINEL));
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	cnst ::llc::err_t left = ::llc::grid_copy(destination, source, ::llc::n2s2_t{-3, 0});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_EDGE_RESULT, 4 != left, "Left result:%i, expected:4.", left);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_EDGE_CELL, destination, source, ::llc::rect2s2_t{{0, 0}, {1, 4}}, {3, 0}, GRID_COPY_SENTINEL));
	rtrn 0;
}

sttc ::llc::err_t testGridCopyZeroOutsideInvalid(::llc::ATestError & errors) {
	::llc::u2_t sourceCells[4][4] = {{1, 2, 3, 4}, {5, 0, 7, 8}, {9, 10, 0, 12}, {13, 14, 15, 16}};
	cnst ::llc::grid<::llc::u2_t> source = {sourceCells};
	::llc::u2_t destinationCells[4][4] = {};
	::llc::grid<::llc::u2_t> destination = {destinationCells};
	::llc::SColorBGRA blendSourceCells[2][2] = {{{10, 20, 30, 255}, {20, 30, 40, 128}}, {{30, 40, 50, 0}, {40, 50, 60, 255}}};
	cnst ::llc::grid<::llc::SColorBGRA> blendSource = {blendSourceCells};
	::llc::SColorBGRA blendDestinationCells[4][4] = {};
	::llc::grid<::llc::SColorBGRA> blendDestination = {blendDestinationCells};
	cnst ::llc::SColorBGRA blendSentinel = {5, 15, 25, 35};

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_ZERO_RECT_RESULT, 0 != ::llc::grid_copy(destination, source, ::llc::rect2s2_t{{1, 1}, {0, 2}}, ::llc::n2s2_t{}));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_ZERO_RECT_RESULT, 0 != ::llc::grid_copy_alpha(destination, source, ::llc::rect2s2_t{{1, 1}, {2, 0}}, ::llc::n2s2_t{}, ::llc::u2_t(0)));
	if_fail_fe(blendDestination.fill(blendSentinel));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_ZERO_RECT_RESULT, 0 != ::llc::grid_copy_blend(blendDestination, blendSource, ::llc::rect2s2_t{{1, 1}, {2, 0}}, ::llc::n2s2_t{}));
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_ZERO_RECT_CELL, destination, source, {}, {}, GRID_COPY_SENTINEL));
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_ZERO_RECT_CELL, blendDestination, blendSource, {}, {}, blendSentinel));

	cnst ::llc::n2s2_t outsideOffsets[] = {{-4, 0}, {4, 0}, {0, -4}, {0, 4}};
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_FULLY_OUTSIDE_RESULT, 0 != ::llc::grid_copy(destination, source, outsideOffsets[0]));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_FULLY_OUTSIDE_RESULT, 0 != ::llc::grid_copy(destination, source, outsideOffsets[1]));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_FULLY_OUTSIDE_RESULT, 0 != ::llc::grid_copy(destination, source, outsideOffsets[2]));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_FULLY_OUTSIDE_RESULT, 0 != ::llc::grid_copy(destination, source, outsideOffsets[3]));
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_FULLY_OUTSIDE_CELL, destination, source, {}, {}, GRID_COPY_SENTINEL));

#ifdef LLC_WINDOWS
	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	::llc::err_t verticalNegativeResult = -1;
	::llc::err_t verticalPositiveResult = -1;
	::llc::err_t verticalRectResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_VERTICAL_GATE, ::llc::testThrows([&]() { verticalNegativeResult = ::llc::grid_copy(destination, source, ::llc::n2s2_t{0, -5}); }));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_VERTICAL_GATE, ::llc::testThrows([&]() { verticalPositiveResult = ::llc::grid_copy(destination, source, ::llc::n2s2_t{0, 5}); }));
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_VERTICAL_GATE, ::llc::testThrows([&]() { verticalRectResult = ::llc::grid_copy(destination, source, ::llc::rect2s2_t{{0, 5}, {2, 2}}); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_VERTICAL_GATE, 0 != verticalNegativeResult, "Negative result:%i, expected:0.", verticalNegativeResult);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_VERTICAL_GATE, 0 != verticalPositiveResult, "Positive result:%i, expected:0.", verticalPositiveResult);
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_VERTICAL_GATE, 0 != verticalRectResult, "Rectangle result:%i, expected:0.", verticalRectResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_FULLY_OUTSIDE_CELL, destination, source, {}, {}, GRID_COPY_SENTINEL));

	::llc::err_t negativeSourceResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, ::llc::testThrows([&]() { negativeSourceResult = ::llc::grid_copy(destination, source, ::llc::rect2s2_t{{0, 0}, {2, 2}}, ::llc::n2s2_t{-1, 0}); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, 2 != negativeSourceResult, "Plain negative-source result:%i, expected:2.", negativeSourceResult);
	if_fail_fe(testCopyCells(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, destination, source, ::llc::rect2s2_t{{1, 0}, {1, 2}}, {}, GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	::llc::err_t negativeAlphaSourceResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, ::llc::testThrows([&]() { negativeAlphaSourceResult = ::llc::grid_copy_alpha(destination, source, ::llc::n2s2_t{}, ::llc::rect2s2_t{{-1, 0}, {2, 2}}, ::llc::u2_t(0)); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, 2 != negativeAlphaSourceResult, "Alpha negative-source result:%i, expected:2.", negativeAlphaSourceResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, destination, source, ::llc::rect2s2_t{{1, 0}, {1, 2}}, {}, ::llc::u2_t(0), GRID_COPY_SENTINEL));

	if_fail_fe(destination.fill(GRID_COPY_SENTINEL));
	::llc::err_t verticalSourceResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, ::llc::testThrows([&]() { verticalSourceResult = ::llc::grid_copy_alpha(destination, source, ::llc::n2s2_t{}, ::llc::rect2s2_t{{0, 5}, {2, 2}}, ::llc::u2_t(0)); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, 0 != verticalSourceResult, "Vertical source result:%i, expected:0.", verticalSourceResult);
	if_fail_fe(testAlphaCells(errors, GRID_COPY_TEST_RESULT_SOURCE_BOUNDS, destination, source, {}, {}, ::llc::u2_t(0), GRID_COPY_SENTINEL));

	cnst ::llc::n2u2_t emptyMetrics = {0, 3};
	::llc::grid<::llc::u2_t> emptyDestination = {nullptr, emptyMetrics};
	cnst ::llc::grid<::llc::u2_t> emptySource = {nullptr, emptyMetrics};
	::llc::err_t zeroWidthResult = -1;
	LLC_TEST_CHECK(errors, GRID_COPY_TEST_RESULT_ZERO_WIDTH, ::llc::testThrows([&]() { zeroWidthResult = ::llc::grid_copy(emptyDestination, emptySource); }));
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_ZERO_WIDTH, 0 != zeroWidthResult, "Result:%i, expected:0.", zeroWidthResult);
#endif

	if_fail_fe(blendDestination.fill(blendSentinel));
	cnst ::llc::err_t negativeBlendResult = ::llc::grid_copy_blend_ex(blendDestination, blendSource, ::llc::n2s2_t{3, 1}, ::llc::n2s2_t{}, ::llc::n2s2_t{-1, 0});
	LLC_TEST_CHECKF(errors, GRID_COPY_TEST_RESULT_BLEND_NEGATIVE_SOURCE_RESULT, 2 != negativeBlendResult, "Result:%i, expected:2 valid source cells.", negativeBlendResult);
	if_fail_fe(testBlendCells(errors, GRID_COPY_TEST_RESULT_BLEND_NEGATIVE_SOURCE_CELL, blendDestination, blendSource, ::llc::rect2s2_t{{1, 0}, {2, 1}}, {}, blendSentinel));
	rtrn 0;
}

#if defined(LLC_GRID_COPY_COMPILE_PROBES)
sttc ::llc::err_t testGridCopyCompileProbes() {
	::llc::u2_t sourceCells[2][2] = {{1, 2}, {3, 4}};
	cnst ::llc::grid<::llc::u2_t> source = {sourceCells};
	::llc::u2_t destinationCells[2][2] = {};
	::llc::grid<::llc::u2_t> destination = {destinationCells};
	cnst ::llc::err_t signedWideResult = ::llc::grid_copy_ex(destination, source, ::llc::n2s3_t{1, 1}, ::llc::n2s3_t{}, ::llc::n2s3_t{});
	cnst ::llc::u3_t adjacentWidth = (::llc::u3_t)-1;
	cnst ::llc::err_t unsignedWideResult = ::llc::grid_copy_ex(destination, source, ::llc::n2u3_t{adjacentWidth, 0}, ::llc::n2u3_t{}, ::llc::n2u3_t{});
	rtrn ::llc::min(signedWideResult, unsignedWideResult);
}
#endif

::llc::err_t test_grid_copy(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(testGridCopyPrimitives(errors));
	if_fail_fe(testGridCopyOverloads(errors));
	if_fail_fe(testGridAlphaOverloads(errors));
	if_fail_fe(testGridBlendOverloads(errors));
	if_fail_fe(testGridCopyEdges(errors));
	rtrn testGridCopyZeroOutsideInvalid(errors);
}

#if defined(LLC_GRID_COPY_FOCUSED)
sttc ::llc::err_t test_grid_copy_entry_point(::llc::SRuntimeValues & runtimeValues);
LLC_OS_ENTRY_POINT(::test_grid_copy_entry_point);

sttc ::llc::err_t test_grid_copy_entry_point([[maybe_unused]] ::llc::SRuntimeValues & runtimeValues) {
#if defined(LLC_GRID_COPY_COMPILE_PROBES)
	if_fail_fe(testGridCopyCompileProbes());
#endif
	::llc::ATestError errors;
	cnst ::llc::err_t result = ::test_grid_copy(errors, {});
	always_printf("grid_copy focused suite: %u checks, %u failures, status:%i.", ::llc::testCheckCount(errors), ::llc::testErrorCount(errors), result);
	rtrn (::llc::failed(result) || ::llc::testErrorCount(errors)) ? -1 : 0;
}
#endif

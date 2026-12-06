#include "llc_grid.h"
#include "llc_view_bit.h"
#include "llc_array_pod.h"
#include "llc_rect2.h"

#ifndef LLC_GRID_COPY_20983429834
#define LLC_GRID_COPY_20983429834

namespace llc
{
	tplt<tpnm _tCoord>
	inline ::llc::err_t	grid_copy_regions
		( cnst ::llc::n2u2_t & dstMetrics
		, cnst ::llc::n2u2_t & srcMetrics
		, cnst ::llc::rect2<_tCoord> & dstBoundsInput
		, cnst ::llc::rect2<_tCoord> & destinationInput
		, cnst ::llc::rect2<_tCoord> & sourceInput
		, ::llc::rect2u2_t & destinationRegion
		, ::llc::rect2u2_t & sourceRegion
		) {
		destinationRegion = {};
		sourceRegion = {};
		::llc::rect2<_tCoord> destinationBoundsInputClamped = dstBoundsInput;
		::llc::rect2<_tCoord> destinationInputClamped = destinationInput;
		::llc::rect2<_tCoord> sourceInputClamped = sourceInput;
		if constexpr(szof(_tCoord) > szof(::llc::u2_t) && _tCoord(-1) > 0) {
			if((::llc::u3_t)dstBoundsInput.Offset.x >= dstMetrics.x || (::llc::u3_t)dstBoundsInput.Offset.y >= dstMetrics.y || (::llc::u3_t)destinationInput.Offset.x >= dstMetrics.x || (::llc::u3_t)destinationInput.Offset.y >= dstMetrics.y || (::llc::u3_t)sourceInput.Offset.x >= srcMetrics.x || (::llc::u3_t)sourceInput.Offset.y >= srcMetrics.y)
				rtrn 0;
			destinationBoundsInputClamped.Size = destinationBoundsInputClamped.Size.Clamp({}, dstMetrics.tplt Cast<_tCoord>());
			cnst ::llc::n2<_tCoord> maximumSize = {(_tCoord)::llc::max(dstMetrics.x, srcMetrics.x), (_tCoord)::llc::max(dstMetrics.y, srcMetrics.y)};
			destinationInputClamped.Size = destinationInputClamped.Size.Clamp({}, maximumSize);
			sourceInputClamped.Size = sourceInputClamped.Size.Clamp({}, maximumSize);
		}
		cnst ::llc::rect2s3_t dstBoundsRequested = destinationBoundsInputClamped.s3();
		cnst ::llc::rect2s3_t destinationRequested = destinationInputClamped.s3();
		cnst ::llc::rect2s3_t sourceRequested = sourceInputClamped.s3();
		cnst ::llc::n2s3_t requestedSize =
			{ ::llc::min(destinationRequested.Size.x, sourceRequested.Size.x)
			, ::llc::min(destinationRequested.Size.y, sourceRequested.Size.y)
			};
		if(requestedSize.x <= 0 || requestedSize.y <= 0)
			rtrn 0;
		cnst ::llc::rect2s3_t destinationBounds = dstBoundsRequested.Intersection({{}, dstMetrics.s3()});
		cnst ::llc::rect2s3_t sourceBounds = ::llc::rect2s3_t{{}, srcMetrics.s3()};
		if(destinationRequested.Offset.x < destinationBounds.Offset.x && (::llc::u3_t)requestedSize.x <= (::llc::u3_t)destinationBounds.Offset.x + (::llc::u3_t)(-(destinationRequested.Offset.x + 1)) + 1)
			rtrn 0;
		if(destinationRequested.Offset.y < destinationBounds.Offset.y && (::llc::u3_t)requestedSize.y <= (::llc::u3_t)destinationBounds.Offset.y + (::llc::u3_t)(-(destinationRequested.Offset.y + 1)) + 1)
			rtrn 0;
		if(sourceRequested.Offset.x < sourceBounds.Offset.x && (::llc::u3_t)requestedSize.x <= (::llc::u3_t)sourceBounds.Offset.x + (::llc::u3_t)(-(sourceRequested.Offset.x + 1)) + 1)
			rtrn 0;
		if(sourceRequested.Offset.y < sourceBounds.Offset.y && (::llc::u3_t)requestedSize.y <= (::llc::u3_t)sourceBounds.Offset.y + (::llc::u3_t)(-(sourceRequested.Offset.y + 1)) + 1)
			rtrn 0;
		cnst ::llc::n2s3_t begin =
			{ ::llc::max<::llc::s3_t>({}, ::llc::max(destinationBounds.Offset.x - destinationRequested.Offset.x, sourceBounds.Offset.x - sourceRequested.Offset.x))
			, ::llc::max<::llc::s3_t>({}, ::llc::max(destinationBounds.Offset.y - destinationRequested.Offset.y, sourceBounds.Offset.y - sourceRequested.Offset.y))
			};
		cnst ::llc::n2s3_t end =
			{ ::llc::min(requestedSize.x, ::llc::min(destinationBounds.Limit().x - destinationRequested.Offset.x, sourceBounds.Limit().x - sourceRequested.Offset.x))
			, ::llc::min(requestedSize.y, ::llc::min(destinationBounds.Limit().y - destinationRequested.Offset.y, sourceBounds.Limit().y - sourceRequested.Offset.y))
			};
		cnst ::llc::n2s3_t clippedSize = (end - begin).Clamp({}, requestedSize);
		if(0 == clippedSize.x || 0 == clippedSize.y)
			rtrn 0;
		cnst ::llc::u3_t cellCount = (::llc::u3_t)clippedSize.x * (::llc::u3_t)clippedSize.y;
		if_true_fef(cellCount > 0x7FFFFFFFU, "Grid copy count exceeds err_t: %" LLC_FMT_U3 ".", cellCount);
		destinationRegion = {(destinationRequested.Offset + begin).u2(), clippedSize.u2()};
		sourceRegion = {(sourceRequested.Offset + begin).u2(), clippedSize.u2()};
		rtrn (::llc::err_t)cellCount;
	}

	tplt<tpnm T, tpnm _tCoord>
	::llc::err_t grid_copy_ex
		( ::llc::grid<T> & dst
		, cnst ::llc::grid<T> & src
		, cnst ::llc::rect2<_tCoord> & dstBounds
		, cnst ::llc::n2<_tCoord> & size_
		, cnst ::llc::n2<_tCoord> & offsetDst
		, cnst ::llc::n2<_tCoord> & offsetSrc
		) {
		::llc::rect2u2_t destinationRegion = {}, sourceRegion = {};
		cnst ::llc::err_t cellCount = ::llc::grid_copy_regions(dst.metrics(), src.metrics(), dstBounds, ::llc::rect2<_tCoord>{offsetDst, size_}, ::llc::rect2<_tCoord>{offsetSrc, size_}, destinationRegion, sourceRegion);
		if(cellCount <= 0)
			rtrn cellCount;
		::llc::n2u2_t{1U, destinationRegion.Size.y}.for_each([&](cnst ::llc::n2u2_t & cell) {
			memcpy(&dst[destinationRegion.Offset.y + cell.y][destinationRegion.Offset.x], &src[sourceRegion.Offset.y + cell.y][sourceRegion.Offset.x], szof(T) * destinationRegion.Size.x);
		});
		rtrn cellCount;
	}

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_ex(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & size_, cnst ::llc::n2<_tCoord> & offsetDst, cnst ::llc::n2<_tCoord> & offsetSrc) { rtrn ::llc::grid_copy_ex(dst, src, ::llc::rect2<_tCoord>{{}, dst.metrics().tplt Cast<_tCoord>()}, size_, offsetDst, offsetSrc); }

	tplt<tpnm T, tpnm _tCoord>
	::llc::err_t grid_copy_alpha_ex
		( ::llc::grid<T> & dst
		, cnst ::llc::grid<T> & src
		, cnst ::llc::rect2<_tCoord> & dstBounds
		, cnst ::llc::n2<_tCoord> & size_
		, cnst ::llc::n2<_tCoord> & offsetDst
		, cnst ::llc::n2<_tCoord> & offsetSrc
		, cnst T & comparand
		) {
		::llc::rect2u2_t destinationRegion = {}, sourceRegion = {};
		cnst ::llc::err_t cellCount = ::llc::grid_copy_regions(dst.metrics(), src.metrics(), dstBounds, ::llc::rect2<_tCoord>{offsetDst, size_}, ::llc::rect2<_tCoord>{offsetSrc, size_}, destinationRegion, sourceRegion);
		if(cellCount <= 0)
			rtrn cellCount;
		destinationRegion.Size.for_each([&](cnst ::llc::n2u2_t & cell) {
			cnst T & sourceCell = src[sourceRegion.Offset + cell];
			if(sourceCell != comparand)
				dst[destinationRegion.Offset + cell] = sourceCell;
		});
		rtrn cellCount;
	}

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha_ex(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & size_, cnst ::llc::n2<_tCoord> & offsetDst, cnst ::llc::n2<_tCoord> & offsetSrc, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, ::llc::rect2<_tCoord>{{}, dst.metrics().tplt Cast<_tCoord>()}, size_, offsetDst, offsetSrc, comparand); }

	tplt<tpnm T, tpnm _tCoord>
	::llc::err_t grid_copy_alpha_ex
		( ::llc::grid<T> & dst
		, cnst ::llc::grid<T> & src
		, cnst ::llc::rect2<_tCoord> & dstBounds
		, cnst ::llc::n2<_tCoord> & size_
		, cnst ::llc::n2<_tCoord> & offsetDst
		, cnst ::llc::n2<_tCoord> & offsetSrc
		, cnst T & comparand
		, cnst T & color
		) {
		::llc::rect2u2_t destinationRegion = {}, sourceRegion = {};
		cnst ::llc::err_t cellCount = ::llc::grid_copy_regions(dst.metrics(), src.metrics(), dstBounds, ::llc::rect2<_tCoord>{offsetDst, size_}, ::llc::rect2<_tCoord>{offsetSrc, size_}, destinationRegion, sourceRegion);
		if(cellCount <= 0)
			rtrn cellCount;
		destinationRegion.Size.for_each([&](cnst ::llc::n2u2_t & cell) {
			if(src[sourceRegion.Offset + cell] != comparand)
				dst[destinationRegion.Offset + cell] = color;
		});
		rtrn cellCount;
	}

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha_ex(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & size_, cnst ::llc::n2<_tCoord> & offsetDst, cnst ::llc::n2<_tCoord> & offsetSrc, cnst T & comparand, cnst T & color) { rtrn ::llc::grid_copy_alpha_ex(dst, src, ::llc::rect2<_tCoord>{{}, dst.metrics().tplt Cast<_tCoord>()}, size_, offsetDst, offsetSrc, comparand, color); }

	tplt<tpnm T, tpnm _tCoord>
	::llc::err_t grid_copy_blend_ex
		( ::llc::grid<T> & dst
		, cnst ::llc::grid<T> & src
		, cnst ::llc::rect2<_tCoord> & dstBounds
		, cnst ::llc::n2<_tCoord> & size_
		, cnst ::llc::n2<_tCoord> & offsetDst
		, cnst ::llc::n2<_tCoord> & offsetSrc
		) {
		::llc::rect2u2_t destinationRegion = {}, sourceRegion = {};
		cnst ::llc::err_t cellCount = ::llc::grid_copy_regions(dst.metrics(), src.metrics(), dstBounds, ::llc::rect2<_tCoord>{offsetDst, size_}, ::llc::rect2<_tCoord>{offsetSrc, size_}, destinationRegion, sourceRegion);
		if(cellCount <= 0)
			rtrn cellCount;
		destinationRegion.Size.for_each([&](cnst ::llc::n2u2_t & cell) {
			cnst T & sourceCell = src[sourceRegion.Offset + cell];
			if(sourceCell.a) {
				T & destinationCell = dst[destinationRegion.Offset + cell];
				destinationCell = ::llc::interpolate_linear(destinationCell, sourceCell, sourceCell.a / 255.0);
			}
		});
		rtrn cellCount;
	}

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend_ex(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & size_, cnst ::llc::n2<_tCoord> & offsetDst, cnst ::llc::n2<_tCoord> & offsetSrc) { rtrn ::llc::grid_copy_blend_ex(dst, src, ::llc::rect2<_tCoord>{{}, dst.metrics().tplt Cast<_tCoord>()}, size_, offsetDst, offsetSrc); }

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstBounds, cnst ::llc::rect2<_tCoord> & dstRect, cnst ::llc::n2<_tCoord> & srcOffset) { rtrn ::llc::grid_copy_ex(dst, src, dstBounds, dstRect.Size, dstRect.Offset, srcOffset); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstBounds, cnst ::llc::rect2<_tCoord> & dstRect, cnst ::llc::n2<_tCoord> & srcOffset, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, dstBounds, dstRect.Size, dstRect.Offset, srcOffset, comparand); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstBounds, cnst ::llc::rect2<_tCoord> & dstRect, cnst ::llc::n2<_tCoord> & srcOffset) { rtrn ::llc::grid_copy_blend_ex(dst, src, dstBounds, dstRect.Size, dstRect.Offset, srcOffset); }

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst ::llc::rect2<_tCoord> & srcRect) { rtrn ::llc::grid_copy_ex(dst, src, srcRect.Size, dstOffset, srcRect.Offset); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst ::llc::rect2<_tCoord> & srcRect, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, srcRect.Size, dstOffset, srcRect.Offset, comparand); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst ::llc::rect2<_tCoord> & srcRect) { rtrn ::llc::grid_copy_blend_ex(dst, src, srcRect.Size, dstOffset, srcRect.Offset); }

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstRect, cnst ::llc::n2<_tCoord> & srcOffset) { rtrn ::llc::grid_copy_ex(dst, src, dstRect.Size, dstRect.Offset, srcOffset); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstRect, cnst ::llc::n2<_tCoord> & srcOffset, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, dstRect.Size, dstRect.Offset, srcOffset, comparand); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstRect, cnst ::llc::n2<_tCoord> & srcOffset) { rtrn ::llc::grid_copy_blend_ex(dst, src, dstRect.Size, dstRect.Offset, srcOffset); }

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst ::llc::n2<_tCoord> & srcOffset) { rtrn ::llc::grid_copy_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, srcOffset); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst ::llc::n2<_tCoord> & srcOffset, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, srcOffset, comparand); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst ::llc::n2<_tCoord> & srcOffset) { rtrn ::llc::grid_copy_blend_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, srcOffset); }

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstRect) { rtrn ::llc::grid_copy_ex(dst, src, dstRect.Size, dstRect.Offset, ::llc::n2<_tCoord>{}); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstRect, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, dstRect.Size, dstRect.Offset, ::llc::n2<_tCoord>{}, comparand); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::rect2<_tCoord> & dstRect) { rtrn ::llc::grid_copy_blend_ex(dst, src, dstRect.Size, dstRect.Offset, ::llc::n2<_tCoord>{}); }

	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset) { rtrn ::llc::grid_copy_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, ::llc::n2<_tCoord>{}); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, ::llc::n2<_tCoord>{}, comparand); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset, cnst T & comparand, cnst T & color) { rtrn ::llc::grid_copy_alpha_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, ::llc::n2<_tCoord>{}, comparand, color); }
	tplt<tpnm T, tpnm _tCoord> ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst ::llc::n2<_tCoord> & dstOffset) { rtrn ::llc::grid_copy_blend_ex(dst, src, src.metrics().tplt Cast<_tCoord>(), dstOffset, ::llc::n2<_tCoord>{}); }

	tplT ::llc::err_t grid_copy(::llc::grid<T> & dst, cnst ::llc::grid<T> & src) { rtrn ::llc::grid_copy_ex(dst, src, src.metrics(), ::llc::n2u2_t{}, ::llc::n2u2_t{}); }
	tplT ::llc::err_t grid_copy_alpha(::llc::grid<T> & dst, cnst ::llc::grid<T> & src, cnst T & comparand) { rtrn ::llc::grid_copy_alpha_ex(dst, src, src.metrics(), ::llc::n2u2_t{}, ::llc::n2u2_t{}, comparand); }
	tplT ::llc::err_t grid_copy_blend(::llc::grid<T> & dst, cnst ::llc::grid<T> & src) { rtrn ::llc::grid_copy_blend_ex(dst, src, src.metrics(), ::llc::n2u2_t{}, ::llc::n2u2_t{}); }

	tplt<tpnm _tCoord>
	::llc::err_t			grid_raster_alpha_bit_ex		(cnst ::llc::view_bit<u3_t> & src, cnst ::llc::n2u2_t & srcMetrics, cnst ::llc::n2u2_t & size_, cnst ::llc::n2<_tCoord> & offsetDst, cnst ::llc::n2<_tCoord> & offsetSrc, ::llc::apod<::llc::n2u1_t> & dstCoords) {
		for(::llc::u1_t y = 0; y < size_.y; ++y)
			for(::llc::u1_t x = 0; x < size_.x; ++x)
				if(src[(y + offsetSrc.y) * srcMetrics.x + (x + offsetSrc.x)])
					dstCoords.push_back({(::llc::u1_t)(x + offsetDst.x), (::llc::u1_t)(y + offsetDst.y)});
		return ::llc::max(size_.x * size_.y, (::llc::u2_t)0U);
	}
	tplt<tpnm _tCoord>
	::llc::err_t			grid_raster_alpha_bit			(cnst ::llc::n2u2_t & dstMetrics, cnst ::llc::view_bit<u3_t> & src, cnst ::llc::n2u2_t & srcMetrics, cnst ::llc::rect2<_tCoord>& dstRect, cnst ::llc::n2<_tCoord> & srcOffset, ::llc::apod<::llc::n2u1_t> & dstCoords) {
		cnst ::llc::n2s2_t			offsetSrc					= srcOffset.s2()  + ::llc::n2s2_t{-::llc::min((::llc::s2_t)0, (::llc::s2_t)dstRect.Offset.x), -::llc::min((::llc::s2_t)0, (::llc::s2_t)dstRect.Offset.y)};
		cnst ::llc::n2s2_t			offsetDst					= {::llc::max((::llc::s2_t)0, (::llc::s2_t)dstRect.Offset.x),  ::llc::max((::llc::s2_t)0, (::llc::s2_t)dstRect.Offset.y)};
		cnst ::llc::s2_t				stopYDst					= ::llc::s2_t(srcMetrics.y) + ::llc::min((::llc::s2_t)0, (::llc::s2_t)dstRect.Offset.y) - ::llc::min<_tCoord>(srcOffset.y, 0);
		cnst ::llc::s2_t				stopXDst					= ::llc::s2_t(srcMetrics.x) + ::llc::min((::llc::s2_t)0, (::llc::s2_t)dstRect.Offset.x) - ::llc::min<_tCoord>(srcOffset.x, 0);
		cnst ::llc::s2_t				maxY						= ::llc::min(::llc::min(stopYDst - (::llc::s2_t)srcOffset.y, (::llc::s2_t)dstMetrics.y - offsetDst.y), ::llc::s2_t(dstRect.Size.y/* - dstRect.Offset.y*/));
		cnst ::llc::s2_t				maxX						= ::llc::min(::llc::min(stopXDst - (::llc::s2_t)srcOffset.x, (::llc::s2_t)dstMetrics.x - offsetDst.x), ::llc::s2_t(dstRect.Size.x/* - dstRect.Offset.x*/));
		return (maxX > 0) ? ::llc::grid_raster_alpha_bit_ex(src, srcMetrics, ::llc::n2s2_t{maxX, maxY}.Clamp({}, dstMetrics.s2()).u2(), offsetDst, offsetSrc, dstCoords) : 0;
	}

	tplT 
	::llc::err_t			grid_mirror_x					(::llc::grid<T> & dst, cnst ::llc::grid<T>& src)											{
		cnst ::llc::n2s2_t			metrics							=
			{ ::llc::min((::llc::s2_t)dst.metrics().x, (::llc::s2_t)src.metrics().x)
			, ::llc::min((::llc::s2_t)dst.metrics().y, (::llc::s2_t)src.metrics().y)
			};
		::llc::u2_t					srcMaxX							= src.metrics().x - 1;
		for(::llc::s2_t y = 0; y < metrics.y; ++y)
		for(::llc::s2_t x = 0; x < metrics.x; ++x)
			dst[y][x]				= src[y][srcMaxX - x];
		return metrics.y * metrics.x;
	}

	tplT 
	::llc::err_t			grid_mirror_y					(::llc::grid<T> & dst, cnst ::llc::grid<T>& src)		{
		cnst ::llc::n2s2_t			metrics							=
			{ ::llc::min((::llc::s2_t)dst.metrics().x, (::llc::s2_t)src.metrics().x)
			, ::llc::min((::llc::s2_t)dst.metrics().y, (::llc::s2_t)src.metrics().y)
			};
		::llc::u2_t					srcMaxY							= src.metrics().y - 1;
		if(metrics.x > 0)
			for(::llc::u2_t y = 0; y < (::llc::u2_t)metrics.y; ++y)
				memcpy(&dst[y][0], &src[srcMaxY - y][0], sizeof(T) * metrics.x);
		return metrics.y * metrics.x;
	}
} // namespace

#endif // LLC_GRID_COPY_20983429834



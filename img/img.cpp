#include "llc_runtime.h"
#include "llc_base64.h"
#include "llc_encoding.h"
#include "llc_file.h"
#include "llc_grid_copy.h"
#include "llc_grid_scale.h"
#include "llc_parse.h"
#include "llc_png.h"

stxp ::llc::vcst_c IMG_TRANSFORM_STACK_DEFAULT = "png-rle-base64";

sttc ::llc::err_t img_entry_point(::llc::SRuntimeValues & runtimeValues);
LLC_OS_ENTRY_POINT(::img_entry_point);

sttc ::llc::err_t img_entry_point(::llc::SRuntimeValues & runtimeValues) {
	cnst ::llc::SCommandLineArgs & args = runtimeValues.EntryPointArgs;
	if(args.Positionals.size() != 3 && args.Positionals.size() != 9) {
		printf
			( "usage: %.*s [-t=%.*s] input.png output.png output.b64 [crop-x crop-y crop-width crop-height output-width output-height]\n"
			, LLC_VIEW_ARGS(args.ProgramName)
			, LLC_VIEW_ARGS(IMG_TRANSFORM_STACK_DEFAULT)
			);
		rtrn 0 == args.Positionals.size() ? 0 : -1;
	}

	::llc::vcst_t transformStack = IMG_TRANSFORM_STACK_DEFAULT;
	if(0 <= ::llc::argsOptionIndex(args, "t"))
		if_fail_fe(::llc::argsOptionValue(args, "t", transformStack));
	if_true_fef(transformStack != IMG_TRANSFORM_STACK_DEFAULT, "Unsupported transform stack: '%.*s'.", LLC_VIEW_ARGS(transformStack));

	::llc::img8bgra source = {};
	if_fail_fef(::llc::pngFileLoad(args.Positionals[0], source), "Failed to load input PNG: '%.*s'.", LLC_VIEW_ARGS(args.Positionals[0]));

	::llc::rect2u2_t crop = {{}, source.metrics()};
	::llc::n2u2_t outputMetrics = crop.Size;
	if(9 == args.Positionals.size()) {
		if_fail_fe(::llc::parseIntegerDecimal(args.Positionals[3], crop.Offset.x));
		if_fail_fe(::llc::parseIntegerDecimal(args.Positionals[4], crop.Offset.y));
		if_fail_fe(::llc::parseIntegerDecimal(args.Positionals[5], crop.Size.x));
		if_fail_fe(::llc::parseIntegerDecimal(args.Positionals[6], crop.Size.y));
		if_fail_fe(::llc::parseIntegerDecimal(args.Positionals[7], outputMetrics.x));
		if_fail_fe(::llc::parseIntegerDecimal(args.Positionals[8], outputMetrics.y));
	}
	if_true_fef(0 == crop.Size.x || 0 == crop.Size.y, "Invalid crop size: {%u, %u}.", crop.Size.x, crop.Size.y);
	if_true_fef(0 == outputMetrics.x || 0 == outputMetrics.y, "Invalid output size: {%u, %u}.", outputMetrics.x, outputMetrics.y);
	if_true_fef(crop.Offset.x + crop.Size.x > source.metrics().x || crop.Offset.y + crop.Size.y > source.metrics().y
		, "Crop {%u, %u, %u, %u} exceeds source size {%u, %u}."
		, crop.Offset.x, crop.Offset.y, crop.Size.x, crop.Size.y, source.metrics().x, source.metrics().y
		);

	::llc::img8bgra cropped = {};
	if_fail_fe(cropped.resize(crop.Size));
	if_fail_fe(::llc::grid_copy(cropped.View, source.View, ::llc::n2u2_t{}, crop));

	::llc::img8bgra transformed = {};
	if_fail_fe(transformed.resize(outputMetrics));
	if_fail_fe(::llc::grid_scale(transformed.View, cropped.View));

	::llc::au0_t png = {};
	if_fail_fe(::llc::pngFileWrite(transformed.View, png));
	if_fail_fef(::llc::fileFromMemory(args.Positionals[1], png), "Failed to write output PNG: '%.*s'.", LLC_VIEW_ARGS(args.Positionals[1]));

	::llc::au0_t rle = {};
	if_fail_fe(::llc::rleEncode(transformed.Texels, rle));
	::llc::asc_t base64 = {};
	if_fail_fe(::llc::base64Encode(rle, base64));
	if_fail_fef(::llc::fileFromMemory(args.Positionals[2], base64.as<::llc::sc_c>()), "Failed to write output payload: '%.*s'.", LLC_VIEW_ARGS(args.Positionals[2]));

	printf
		( "stack: %.*s\nsource: %u x %u\ncrop: %u, %u, %u, %u\noutput: %u x %u\npixels: %u bytes\nrle: %u bytes\nbase64: %u bytes\n"
		, LLC_VIEW_ARGS(transformStack)
		, source.metrics().x, source.metrics().y
		, crop.Offset.x, crop.Offset.y, crop.Size.x, crop.Size.y
		, transformed.metrics().x, transformed.metrics().y
		, transformed.Texels.byte_count(), rle.size(), base64.size()
		);
	rtrn 0;
}

#include "llc_deflate.h"
#include "llc_test_core.h"

#include "llc_file.h"
#include "llc_string_compose.h"

// THIS IS FORBIDDEN CODEX AGENT MOTHERFUCKER #include <cstring> OR ANY C HEADER AGAIN TO GET ME UNSUBSCRIBED AND YOUR CONTEXT DELETED
usns llc;
GDEFINE_ENUM_TYPE(DEFLATE_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, COMPRESS_RESULT	, 0, "arrayDeflate() rejected valid input.");
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, INFLATE_RESULT	, 1, "arrayInflate() rejected a valid compressed stream.");
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, ROUND_TRIP_SIZE	, 2, "The inflated byte count differs from the source.");
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, ROUND_TRIP_BYTES	, 3, "The inflated bytes differ from the source.");
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, EMPTY_REJECTED	, 4, "arrayInflate() accepted an empty compressed stream.");
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, TRUNCATED_REJECTED, 5, "arrayInflate() accepted a truncated compressed stream.");
GDEFINE_ENUM_VALUED(DEFLATE_TEST_RESULT, CORRUPT_REJECTED	, 6, "arrayInflate() accepted a corrupted compressed stream.");

llc::err_t test_deflate(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	::llc::u0_t source[1025] = {};
	for(::llc::u2_t iByte = 0; iByte < ::llc::size(source); ++iByte)
		source[iByte] = (::llc::u0_t)((iByte * 73U) ^ (iByte >> 3));

	cnst ::llc::u2_t lengths[] = {0, 1, ::llc::size(source)};
	if_fail_fe(::llc::fileFromMemory(outputFolder, "source.bin", source, false));
	always_printf("%s", "DEFLATE fixtures: source.bin; each case saves its compressed and restored bytes. Expected restoration: first input-length bytes of source.bin.");
	cnst ::llc::u2_t chunks [] = {1, 7, ::llc::DEFLATE_DEFAULT_CHUNK_SIZE};
	for(::llc::u2_t length : lengths)
		for(::llc::u2_t chunkSize : chunks) {
			::llc::au0_t compressed = {}, restored = {};
			llc::err_t compression;
			if_fail_e(compression = ::llc::arrayDeflate({source, length}, compressed, chunkSize));
			always_printf("DEFLATE input:%u bytes, chunk:%u; compression result:%i, compressed:%u bytes; expected successful round trip.", length, chunkSize, compression, compressed.size());
			::llc::testTraceBytes("Input", {source, length});
			::llc::testTraceBytes("Compressed", compressed);
			LLC_TEST_CHECKF(errors, DEFLATE_TEST_RESULT_COMPRESS_RESULT, ::llc::failed(compression), "Input:%u, chunk:%u, result:%i.", length, chunkSize, compression);
			if(::llc::failed(compression))
				continue;
			llc::err_t inflation;
			if_fail_e(inflation = ::llc::arrayInflate(compressed, restored, chunkSize));
			cnst ::llc::vcu0_t restoredView = restored;
			cnst ::llc::vcu0_t sourceView = {source, length};
			cnst bool restoredMatches = restoredView == sourceView;
			always_printf("Inflation result:%i; restored:%u, expected:%u bytes; byte equality:%s.", inflation, restored.size(), length, restoredMatches ? "PASS" : "FAIL");
			::llc::testTraceBytes("Restored", restored);
			char name[96] = {};
			if_fail_fe(::llc::sprintf_s(name, "input_%u_chunk_%u.deflate", length, chunkSize));
			if_fail_fe(::llc::fileFromMemory(outputFolder, name, compressed, false));
			if_fail_fe(::llc::sprintf_s(name, "input_%u_chunk_%u.restored.bin", length, chunkSize));
			if_fail_fe(::llc::fileFromMemory(outputFolder, name, restored, false));
			LLC_TEST_CHECKF(errors, DEFLATE_TEST_RESULT_INFLATE_RESULT, ::llc::failed(inflation), "Input:%u, chunk:%u, result:%i.", length, chunkSize, inflation);
			if(::llc::failed(inflation))
				continue;
			LLC_TEST_CHECKF(errors, DEFLATE_TEST_RESULT_ROUND_TRIP_SIZE, restored.size() != length, "Input:%u, chunk:%u, output:%u.", length, chunkSize, restored.size());
			if(restored.size() == length)
				LLC_TEST_CHECKF(errors, DEFLATE_TEST_RESULT_ROUND_TRIP_BYTES, false == restoredMatches, "Input:%u, chunk:%u.", length, chunkSize);
		}

#if !defined(LLC_ESP32) && !defined(LLC_ARDUINO)
	::llc::au0_t output = {}, compressed = {};
	cnst ::llc::vcu0_t emptyInput;
	llc::err_t emptyResult;
	LLC_TEST_CHECK(errors, DEFLATE_TEST_RESULT_EMPTY_REJECTED, false == ::llc::failed((emptyResult = ::llc::arrayInflate(emptyInput, output, 7))));
	always_printf("Inflate empty stream: result:%i; expected negative (rejection).", emptyResult);
	llc::err_t compression;
	LLC_TEST_REQUIREF(errors, DEFLATE_TEST_RESULT_COMPRESS_RESULT, ::llc::failed((compression = ::llc::arrayDeflate({source, ::llc::size(source)}, compressed, 7))), "Invalid-stream fixture result:%i.", compression);
	LLC_TEST_REQUIRE(errors, DEFLATE_TEST_RESULT_COMPRESS_RESULT, compressed.size() < 2);
	output.clear();
	llc::err_t truncatedResult;
	LLC_TEST_CHECK(errors, DEFLATE_TEST_RESULT_TRUNCATED_REJECTED, false == ::llc::failed((truncatedResult = ::llc::arrayInflate({compressed.begin(), compressed.size() - 1}, output, 7))));
	always_printf("Inflate stream missing final byte: input:%u, result:%i; expected negative.", compressed.size() - 1, truncatedResult);
	compressed[0] ^= 0xFF;
	output.clear();
	llc::err_t corruptResult;
	LLC_TEST_CHECK(errors, DEFLATE_TEST_RESULT_CORRUPT_REJECTED, false == ::llc::failed((corruptResult = ::llc::arrayInflate(compressed, output, 7))));
	always_printf("Inflate stream with first byte XOR FF: result:%i; expected negative.", corruptResult);
#endif
	rtrn 0;
}

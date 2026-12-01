#include "llc_test_core.h"
#include "llc_apod_serialize.h"

GDEFINE_ENUM_TYPE(APOD_SERIALIZE_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, PACKED_ROUNDTRIP, 1, "Packed integer save/load did not preserve the value and cursor.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, ARRAY_SETUP, 2, "Could not prepare the owned array.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, POD_SAVE, 3, "POD save overload reported the wrong byte count.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, VIEW_SAVE, 4, "Const view save overload differed from saveView().");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, APOD_SAVE, 5, "Owned array save overload differed from saveView().");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, NESTED_CONST_SAVE, 6, "Nested const view save reported the wrong bytes.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, NESTED_MUTABLE_SAVE, 7, "Nested mutable view save reported the wrong bytes.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, VARIADIC_SAVE, 8, "Variadic save changed field bytes or reported the wrong total.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, APOD_LOAD, 9, "Owned array load overload did not restore values and cursor.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, VARIADIC_LOAD, 10, "Variadic load did not restore mixed POD and owned array fields.");
GDEFINE_ENUM_VALUED(APOD_SERIALIZE_TEST_RESULT, VARIADIC_STOP, 11, "Variadic load continued after a failed owned array read.");

::llc::err_t test_apod_serialize(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	stxp ::llc::u1_t POD = 0x1234;
	::llc::au0_t packedBytes = {};
	cnst ::llc::packedu32 packed = POD;
	::llc::err_t packedWritten;
	if_fail_e(packedWritten = ::llc::savePacked(packedBytes, packed));
	::llc::vcu0_t packedInput{packedBytes.begin(), packedBytes.size()};
	::llc::u2_t packedValue = {};
	::llc::err_t packedRead;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_PACKED_ROUNDTRIP, packedWritten != (packedRead = ::llc::loadPacked(packedInput, packedValue)) || packedValue != POD || packedInput.size() != 0, "Widths:%i/%i, value:%u, remaining:%u.", packedWritten, packedRead, packedValue, packedInput.size());

	::llc::apod<::llc::u1_t> values = {};
	LLC_TEST_REQUIREF(errors, APOD_SERIALIZE_TEST_RESULT_ARRAY_SETUP, ::llc::failed(values.push_back(0x5678)), "%s", "Could not append array value.");
	cnst ::llc::view<cnst ::llc::u1_t> constView{values.begin(), values.size()};
	::llc::au0_t expectedView = {};
	LLC_TEST_REQUIREF(errors, APOD_SERIALIZE_TEST_RESULT_ARRAY_SETUP, ::llc::failed(::llc::saveView(expectedView, constView)), "%s", "Could not serialize reference view.");

	::llc::au0_t podBytes = {};
	::llc::err_t podSaved;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_POD_SAVE, (podSaved = ::llc::save(podBytes, POD)) != szof(POD) || podBytes.size() != szof(POD), "Saved:%i, size:%u.", podSaved, podBytes.size());
	::llc::au0_t constBytes = {};
	::llc::err_t constSaved;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_VIEW_SAVE, (constSaved = ::llc::save(constBytes, constView)) != (::llc::err_t)expectedView.size() || constBytes != expectedView, "Saved:%i, size:%u, expected:%u.", constSaved, constBytes.size(), expectedView.size());
	::llc::au0_t arrayBytes = {};
	::llc::err_t arraySaved;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_APOD_SAVE, (arraySaved = ::llc::save(arrayBytes, values)) != (::llc::err_t)expectedView.size() || arrayBytes != expectedView, "Saved:%i, size:%u, expected:%u.", arraySaved, arrayBytes.size(), expectedView.size());

	cnst ::llc::view<cnst ::llc::view<cnst ::llc::u1_t>> nestedConst{&constView, 1};
	::llc::au0_t nestedConstBytes = {};
	::llc::err_t nestedConstSaved;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_NESTED_CONST_SAVE, (nestedConstSaved = ::llc::save(nestedConstBytes, nestedConst)) != (::llc::err_t)expectedView.size() || nestedConstBytes != expectedView, "Saved:%i, size:%u.", nestedConstSaved, nestedConstBytes.size());
	cnst ::llc::view<::llc::u1_t> mutableView{values.begin(), values.size()};
	cnst ::llc::view<cnst ::llc::view<::llc::u1_t>> nestedMutable{&mutableView, 1};
	::llc::au0_t nestedMutableBytes = {};
	::llc::err_t nestedMutableSaved;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_NESTED_MUTABLE_SAVE, (nestedMutableSaved = ::llc::save(nestedMutableBytes, nestedMutable)) != (::llc::err_t)expectedView.size() || nestedMutableBytes != expectedView, "Saved:%i, size:%u.", nestedMutableSaved, nestedMutableBytes.size());

	::llc::au0_t expected = {};
	LLC_TEST_REQUIREF(errors, APOD_SERIALIZE_TEST_RESULT_ARRAY_SETUP, ::llc::failed(::llc::savePOD(expected, POD)) || ::llc::failed(::llc::saveView(expected, values)) || ::llc::failed(::llc::savePOD(expected, POD)), "%s", "Could not serialize reference fields.");
	::llc::au0_t actual = {};
	::llc::err_t totalSaved;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_VARIADIC_SAVE, (totalSaved = ::llc::save(actual, POD, values, POD)) != (::llc::err_t)expected.size() || actual != expected, "Saved:%i, size:%u, expected:%u.", totalSaved, actual.size(), expected.size());
	::llc::vcu0_t arrayInput{arrayBytes.begin(), arrayBytes.size()};
	::llc::apod<::llc::u1_t> loadedArray = {};
	::llc::err_t arrayLoaded;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_APOD_LOAD, (arrayLoaded = ::llc::load(arrayInput, loadedArray)) != 0 || loadedArray != values || arrayInput.size() != 0, "Result:%i, size:%u, remaining:%u.", arrayLoaded, loadedArray.size(), arrayInput.size());
	::llc::vcu0_t input{actual.begin(), actual.size()};
	::llc::u1_t first = {}, last = {};
	::llc::apod<::llc::u1_t> middle = {};
	::llc::err_t totalLoaded;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_VARIADIC_LOAD, (totalLoaded = ::llc::load(input, first, middle, last)) != 0 || first != POD || last != POD || middle != values || input.size() != 0, "Result:%i, values:%u/%u, count:%u, remaining:%u.", totalLoaded, first, last, middle.size(), input.size());
	input = {actual.begin(), szof(POD)};
	first = 0; last = 77;
	middle.clear();
	::llc::err_t shortResult;
	LLC_TEST_CHECKF(errors, APOD_SERIALIZE_TEST_RESULT_VARIADIC_STOP, (shortResult = ::llc::load(input, first, middle, last)) >= 0 || first != POD || middle.size() != 0 || last != 77 || input.size() != 0, "Result:%i, first:%u, count:%u, last:%u, remaining:%u.", shortResult, first, middle.size(), last, input.size());
	rtrn 0;
}

#include "llc_test_core.h"
#include "llc_ptr_pod.h"
#include "llc_ptr_obj.h"
#include "llc_ref_pool.h"
#include "llc_ref_pool_quick.h"

#include <chrono>
#include <atomic>
#include <thread>
#include <utility>

GDEFINE_ENUM_TYPE(PTR_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, DEFAULT_NCO		, 10, "A default pnco<> contained a reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, DEFAULT_POD		, 11, "A default ppod<> contained a reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, DEFAULT_OBJECT	, 12, "A default pobj<> contained a reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_INSTANCE		, 13, "Mutable ppod<> access returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_REFERENCE	, 14, "Mutable ppod<> access returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_COUNT		, 15, "ppod<> has the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_VALUE		, 16, "ppod<> has the wrong value.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_COPY_COUNT	, 17, "Copying ppod<> did not increment its reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_COPY_IDENTITY	, 18, "Moving a copied ppod<> changed its reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_MOVED_FROM	, 19, "Moving ppod<> retained the source reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_MOVE_IDENTITY	, 20, "Moving ppod<> changed its reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_RELEASE_RESULT	, 21, "Releasing ppod<> failed.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_SHARED_REFERENCE, 22, "The shared ppod<> reference disappeared after releasing another owner.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_RELEASE_COUNT	, 23, "Releasing one ppod<> owner left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_RELEASE_VALUE	, 24, "Releasing one ppod<> owner changed the value.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_FINAL_RESULT	, 25, "Releasing the last ppod<> owner failed.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_FINAL_REFERENCE, 26, "Releasing the last ppod<> owner retained a reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_CREATE_INSTANCE, 27, "ppod<>::create() returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_CREATE_REFERENCE, 28, "ppod<>::create() returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_CREATE_VALUE	, 29, "ppod<>::create() constructed the wrong value.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_CONST_ACCESS	, 30, "Const ppod<> access changed the instance identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, POD_CREATE_COUNT	, 31, "ppod<>::create() left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, RAW_INSTANCE		, 32, "pobj<>::allocate() returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, RAW_REFERENCE	, 33, "pobj<>::allocate() returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, RAW_COUNT		, 34, "pobj<>::allocate() left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, RAW_VALUE		, 35, "pobj<>::allocate() did not preserve the written value.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_INSTANCE	, 36, "Mutable pobj<> access returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REFERENCE, 37, "Mutable pobj<> access returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_CONSTRUCTED, 38, "Mutable pobj<> access constructed the wrong number of objects.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_NOT_DESTROYED, 39, "Mutable pobj<> access destroyed the object prematurely.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_DEFAULT_VALUE, 40, "Mutable pobj<> access constructed the wrong default value.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_ACCESS_IDENTITY, 41, "Repeated pobj<> access changed the instance identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_COPY_COUNT, 42, "Copying pobj<> left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_COPY_IDENTITY, 43, "Copying pobj<> changed the reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_MOVED_FROM, 44, "Moving pobj<> retained the source reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_MOVE_IDENTITY, 45, "Moving pobj<> changed the reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_SHARED_ALIVE, 46, "Releasing one pobj<> owner destroyed the shared object.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_SHARED_REFERENCE, 47, "The shared pobj<> reference disappeared after releasing another owner.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_SHARED_COUNT, 48, "Releasing one pobj<> owner left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_FINAL_DESTRUCTION, 49, "Releasing the last pobj<> owner did not destroy exactly one object.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_CREATE_INSTANCE, 50, "pobj<>::create() returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REPLACE_INSTANCE, 51, "Replacing pobj<> returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REPLACE_REFERENCE, 52, "Replacing pobj<> lost its reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REPLACE_VALUE, 53, "Replacing pobj<> constructed the wrong value.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REPLACE_CONSTRUCTIONS, 54, "Replacing pobj<> left the wrong construction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REPLACE_DESTRUCTIONS, 55, "Replacing pobj<> left the wrong destruction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_REPLACE_COUNT, 56, "Replacing pobj<> left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_LIFETIME_CONSTRUCTIONS, 57, "pobj<> lifecycle had the wrong construction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, OBJECT_LIFETIME_DESTRUCTIONS, 58, "pobj<> lifecycle had the wrong destruction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_SOURCE_INSTANCE, 59, "NCO source creation returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_SOURCE_REFERENCE, 60, "NCO source creation returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_COPY_COUNT, 61, "NCO copying left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_COPY_IDENTITY, 62, "NCO copy changed the reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_ASSIGNED_IDENTITY, 63, "NCO assignment changed the reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_MOVED_FROM, 64, "NCO move retained the source reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_MOVE_ASSIGNED_FROM, 65, "NCO move assignment retained the source reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_MOVE_IDENTITY, 66, "NCO move changed the reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_MOVE_ASSIGNED_IDENTITY, 67, "NCO move assignment changed the reference identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_MOVE_COUNT, 68, "NCO move changed the reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_OWNER_EQUAL_MOVED, 69, "The NCO owner and moved pointer compare unequal.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_OWNER_EQUAL_ASSIGNED, 70, "The NCO owner and move-assigned pointer compare unequal.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_INSTANCE_IDENTITY, 71, "NCO moved access changed the instance identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_SHARED_ALIVE, 72, "Releasing shared NCO owners destroyed the instance prematurely.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_SHARED_REFERENCE, 73, "Releasing shared NCO owners lost the remaining reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_SHARED_COUNT, 74, "Releasing shared NCO owners left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_FINAL_CONSTRUCTIONS, 75, "NCO lifecycle had the wrong construction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, NCO_FINAL_DESTRUCTIONS, 76, "NCO lifecycle had the wrong destruction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_INSTANCE, 77, "ref_create() returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_REFERENCE, 78, "ref_create() returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_AS_RESULT, 79, "pnco<>::as() returned the wrong instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_AS_OUTPUT, 80, "pnco<>::as() set the wrong output instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_AS_COUNT, 81, "pnco<>::as() changed the reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_REPLACEMENT_INSTANCE, 82, "Replacement ref_create() returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_REPLACEMENT_REFERENCE, 83, "Replacement ref_create() returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_SET_REFERENCE, 84, "set_ref() lost the replacement reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_SET_INSTANCE, 85, "set_ref() produced the wrong instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_SET_COUNT, 86, "set_ref() left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_SET_CONSTRUCTIONS, 87, "set_ref() left the wrong construction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_SET_DESTRUCTIONS, 88, "set_ref() left the wrong destruction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_ADOPT_INSTANCE, 89, "Adopted ref_create() returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_ADOPT_REFERENCE, 90, "Adopted ref_create() returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_ADOPT_OWNER, 91, "NCO adoption lost the reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_ADOPT_IDENTITY, 92, "NCO adoption changed the instance identity.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_ADOPT_COUNT, 93, "NCO adoption left the wrong reference count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_FINAL_CONSTRUCTIONS, 94, "Raw reference lifecycle had the wrong construction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, BOUNDARY_FINAL_DESTRUCTIONS, 95, "Raw reference lifecycle had the wrong destruction count.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_FAILURE_SOURCE_INSTANCE, 96, "Failed-cast source creation returned no instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_FAILURE_SOURCE_REFERENCE, 97, "Failed-cast source creation returned no reference.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_FAILURE_RESULT, 98, "pnco<>::as() returned an instance for a failed cast.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_FAILURE_OUTPUT, 99, "pnco<>::as() retained the previous output after a failed cast.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_FAILURE_COUNT, 100, "pnco<>::as() changed the reference count after a failed cast.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_EMPTY_RESULT, 101, "Empty pnco<>::as() returned an instance.");
GDEFINE_ENUM_VALUED(PTR_TEST_RESULT, AS_EMPTY_OUTPUT, 102, "Empty pnco<>::as() retained the previous output.");

// Raw pointers in this suite are the instance and control-block boundaries exposed by ppod<>, pobj<>, pnco<> and ref_*(); their null, identity and output behavior is what these tests verify.

stct SPtrPodValue {
	::llc::u2_t	Value;
};

stct SPtrObject {
	sttc ::llc::u2_t	Constructions;
	sttc ::llc::u2_t	Destructions;
	::llc::u2_t			Value;

	SPtrObject(::llc::u2_c value = 0xC0DEU) : Value(value) { ++Constructions; }
	virtual ~SPtrObject() { ++Destructions; }

	sttc void reset() { Constructions = Destructions = 0; }
};

::llc::u2_t SPtrObject::Constructions = 0;
::llc::u2_t SPtrObject::Destructions = 0;

sttc ::llc::err_t testPointerDefaultState(::llc::ATestError & errors) {
	cnst ::llc::pnco<SPtrObject>	nco;
	cnst ::llc::ppod<SPtrPodValue>	pod;
	cnst ::llc::pobj<SPtrObject>	obj;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_DEFAULT_NCO, nco.get_ref(), "Default pnco reference:%p.", nco.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_DEFAULT_POD, pod.get_ref(), "Default ppod reference:%p.", pod.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_DEFAULT_OBJECT, obj.get_ref(), "Default pobj reference:%p.", obj.get_ref());
	rtrn 0;
}

sttc ::llc::err_t testPointerPOD(::llc::ATestError & errors) {
	::llc::ppod<SPtrPodValue>	pointer;
	SPtrPodValue					* instance			= pointer.operator->();
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_POD_INSTANCE, 0 == instance, "Lazy POD instance:%p.", instance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_POD_REFERENCE, 0 == pointer.get_ref(), "Lazy POD reference:%p.", pointer.get_ref());
	instance->Value = 0x12345678U;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_COUNT, pointer.get_ref()->References != 1 , "Lazy POD references:%" LLC_FMT_S2 ".", (::llc::s2_t)pointer.get_ref()->References);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_VALUE, pointer->Value != 0x12345678U , "Lazy POD value:%" LLC_FMT_U2 ".", pointer->Value);

	::llc::ppod<SPtrPodValue>	copy				= pointer;
	::llc::ppod<SPtrPodValue>	moved				= ::std::move(copy);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_COPY_COUNT, pointer.get_ref()->References != 2 , "POD copied references:%" LLC_FMT_S2 ".", (::llc::s2_t)pointer.get_ref()->References);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_POD_COPY_IDENTITY, moved.get_ref() != pointer.get_ref() , "POD copied reference:%p, source:%p.", moved.get_ref(), pointer.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_MOVED_FROM, copy.get_ref() , "POD moved-from reference:%p.", copy.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_MOVE_IDENTITY, moved.get_ref() != pointer.get_ref() , "POD moved reference:%p, source:%p.", moved.get_ref(), pointer.get_ref());

	::llc::err_t firstRelease;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_RELEASE_RESULT, ::llc::failed((firstRelease = pointer.clear())), "POD release result:%i.", firstRelease);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_POD_SHARED_REFERENCE, 0 == moved.get_ref(), "Remaining POD reference:%p.", moved.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_RELEASE_COUNT, moved.get_ref()->References != 1 , "Remaining POD references:%" LLC_FMT_S2 ".", (::llc::s2_t)moved.get_ref()->References);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_RELEASE_VALUE, moved->Value != 0x12345678U , "Remaining POD value:%" LLC_FMT_U2 ".", moved->Value);
	::llc::err_t finalRelease;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_FINAL_RESULT, ::llc::failed((finalRelease = moved.clear())), "POD final release result:%i.", finalRelease);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_FINAL_REFERENCE, moved.get_ref(), "POD reference after final release:%p.", moved.get_ref());

	instance = pointer.create(0x89ABCDEFU);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_POD_CREATE_INSTANCE, 0 == instance, "Created POD instance:%p.", instance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_POD_CREATE_REFERENCE, 0 == pointer.get_ref(), "Created POD reference:%p.", pointer.get_ref());
	cnst ::llc::ppod<SPtrPodValue> & constPointer = pointer;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_CREATE_VALUE, instance->Value != 0x89ABCDEFU , "Created POD value:%" LLC_FMT_U2 ".", instance->Value);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_CONST_ACCESS, constPointer.operator->() != instance , "Const POD instance:%p, mutable:%p.", constPointer.operator->(), instance);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_POD_CREATE_COUNT, pointer.get_ref()->References != 1 , "Created POD references:%" LLC_FMT_S2 ".", (::llc::s2_t)pointer.get_ref()->References);
	if_fail_fe(pointer.clear());

	::llc::pobj<SPtrPodValue>	rawObject;
	SPtrPodValue					* rawInstance			= rawObject.allocate();
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_RAW_INSTANCE, 0 == rawInstance, "Raw object instance:%p.", rawInstance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_RAW_REFERENCE, 0 == rawObject.get_ref(), "Raw object reference:%p.", rawObject.get_ref());
	rawInstance->Value = 0xA5A5A5A5U;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_RAW_COUNT, rawObject.get_ref()->References != 1 , "Raw object references:%" LLC_FMT_S2 ".", (::llc::s2_t)rawObject.get_ref()->References);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_RAW_VALUE, rawInstance->Value != 0xA5A5A5A5U , "Raw object value:%" LLC_FMT_U2 ".", rawInstance->Value);
	if_fail_fe(rawObject.clear());
	rtrn 0;
}

sttc ::llc::err_t testPointerObject(::llc::ATestError & errors) {
	SPtrObject::reset();
	::llc::pobj<SPtrObject>	pointer;
	SPtrObject					* instance			= pointer.operator->();
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_INSTANCE, 0 == instance, "Lazy object instance:%p.", instance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_REFERENCE, 0 == pointer.get_ref(), "Lazy object reference:%p.", pointer.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_CONSTRUCTED, SPtrObject::Constructions != 1 , "Lazy object constructions:%u.", SPtrObject::Constructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_NOT_DESTROYED, SPtrObject::Destructions , "Lazy object destructions:%u.", SPtrObject::Destructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_DEFAULT_VALUE, instance->Value != 0xC0DEU , "Lazy object value:%" LLC_FMT_U2 ".", instance->Value);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_ACCESS_IDENTITY, pointer.operator->() != instance , "Repeated object instance:%p, first:%p.", pointer.operator->(), instance);

	::llc::pobj<SPtrObject>	copy				= pointer;
	::llc::pobj<SPtrObject>	moved				= ::std::move(copy);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_COPY_COUNT, pointer.get_ref()->References != 2 , "Object copied references:%" LLC_FMT_S2 ".", (::llc::s2_t)pointer.get_ref()->References);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_COPY_IDENTITY, moved.get_ref() != pointer.get_ref() , "Object copied reference:%p, source:%p.", moved.get_ref(), pointer.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_MOVED_FROM, copy.get_ref(), "Object moved-from reference:%p.", copy.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_MOVE_IDENTITY, moved.get_ref() != pointer.get_ref() , "Object moved reference:%p, source:%p.", moved.get_ref(), pointer.get_ref());

	if_fail_fe(pointer.clear());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_SHARED_ALIVE, SPtrObject::Destructions , "Object destructions after shared release:%u.", SPtrObject::Destructions);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_SHARED_REFERENCE, 0 == moved.get_ref() , "Object reference after shared release:%p.", moved.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_SHARED_COUNT, moved.get_ref()->References != 1 , "Object references after shared release:%" LLC_FMT_S2 ".", (::llc::s2_t)moved.get_ref()->References);
	if_fail_fe(moved.clear());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_FINAL_DESTRUCTION, SPtrObject::Destructions != 1 , "Object final release mismatch. constructions:%u, destructions:%u." , SPtrObject::Constructions, SPtrObject::Destructions );

	instance = pointer.create(0x1234U);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_CREATE_INSTANCE, 0 == instance , "Object creation failed. reference:%p." , pointer.get_ref() );
	SPtrObject * replacement = pointer.create(0x5678U);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_REPLACE_INSTANCE, 0 == replacement , "Object replacement failed. reference:%p." , pointer.get_ref() );
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_OBJECT_REPLACE_REFERENCE, 0 == pointer.get_ref() , "Object replacement reference:%p.", pointer.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_REPLACE_VALUE, replacement->Value != 0x5678U , "Replacement value:%" LLC_FMT_U2 ".", replacement->Value);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_REPLACE_CONSTRUCTIONS, SPtrObject::Constructions != 3 , "Object constructions after replacement:%u.", SPtrObject::Constructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_REPLACE_DESTRUCTIONS, SPtrObject::Destructions != 2 , "Object destructions after replacement:%u.", SPtrObject::Destructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_REPLACE_COUNT, pointer.get_ref()->References != 1 , "Object references after replacement:%" LLC_FMT_S2 ".", (::llc::s2_t)pointer.get_ref()->References);
	if_fail_fe(pointer.clear());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_LIFETIME_CONSTRUCTIONS, SPtrObject::Constructions != 3 , "Object lifecycle constructions:%u.", SPtrObject::Constructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_OBJECT_LIFETIME_DESTRUCTIONS, SPtrObject::Destructions != 3 , "Object lifecycle destructions:%u.", SPtrObject::Destructions);
	rtrn 0;
}

sttc ::llc::err_t testPointerNCO(::llc::ATestError & errors) {
	SPtrObject::reset();
	::llc::pobj<SPtrObject>	owner;
	SPtrObject					* instance			= owner.create(0x77U);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_SOURCE_INSTANCE, 0 == instance, "NCO source instance:%p.", instance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_SOURCE_REFERENCE, 0 == owner.get_ref(), "NCO source reference:%p.", owner.get_ref());

	::llc::pnco<SPtrObject>	shared				= owner;
	::llc::pnco<SPtrObject>	assigned;
	assigned = shared;
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_COPY_COUNT, owner.get_ref()->References != 3 , "NCO copied references:%" LLC_FMT_S2 ".", (::llc::s2_t)owner.get_ref()->References);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_COPY_IDENTITY, shared.get_ref() != owner.get_ref() , "NCO copied reference:%p, owner:%p.", shared.get_ref(), owner.get_ref());
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_ASSIGNED_IDENTITY, assigned.get_ref() != owner.get_ref() , "NCO assigned reference:%p, owner:%p.", assigned.get_ref(), owner.get_ref());

	::llc::pnco<SPtrObject>	moved				= ::std::move(shared);
	::llc::pnco<SPtrObject>	moveAssigned;
	moveAssigned = ::std::move(assigned);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_MOVED_FROM, shared.get_ref(), "NCO moved-from reference:%p.", shared.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_MOVE_ASSIGNED_FROM, assigned.get_ref(), "NCO move-assigned source:%p.", assigned.get_ref());
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_MOVE_IDENTITY, moved.get_ref() != owner.get_ref() , "NCO moved reference:%p, owner:%p.", moved.get_ref(), owner.get_ref());
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_MOVE_ASSIGNED_IDENTITY, moveAssigned.get_ref() != owner.get_ref() , "NCO move-assigned reference:%p, owner:%p.", moveAssigned.get_ref(), owner.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_MOVE_COUNT, owner.get_ref()->References != 3 , "NCO references after move:%" LLC_FMT_S2 ".", (::llc::s2_t)owner.get_ref()->References);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_OWNER_EQUAL_MOVED, owner != moved , "NCO owner:%p, moved:%p.", owner.get_ref(), moved.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_OWNER_EQUAL_ASSIGNED, owner != moveAssigned , "NCO owner:%p, move-assigned:%p.", owner.get_ref(), moveAssigned.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_INSTANCE_IDENTITY, moved.operator->() != instance , "NCO moved instance:%p, expected:%p.", moved.operator->(), instance);

	if_fail_fe(owner.clear());
	if_fail_fe(moved.clear());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_SHARED_ALIVE, SPtrObject::Destructions , "NCO destructions after shared release:%u.", SPtrObject::Destructions);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_NCO_SHARED_REFERENCE, 0 == moveAssigned.get_ref() , "NCO remaining reference:%p.", moveAssigned.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_SHARED_COUNT, moveAssigned.get_ref()->References != 1 , "NCO remaining references:%" LLC_FMT_S2 ".", (::llc::s2_t)moveAssigned.get_ref()->References);
	if_fail_fe(moveAssigned.clear());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_FINAL_CONSTRUCTIONS, SPtrObject::Constructions != 1 , "NCO lifecycle constructions:%u.", SPtrObject::Constructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_NCO_FINAL_DESTRUCTIONS, SPtrObject::Destructions != 1 , "NCO lifecycle destructions:%u.", SPtrObject::Destructions);
	rtrn 0;
}

sttc ::llc::err_t testPointerReferenceBoundary(::llc::ATestError & errors) {
	SPtrObject::reset();
	::llc::gref<SPtrObject>	* pointerRef		= 0;
	SPtrObject					* instance			= ::llc::ref_create(pointerRef, 0x11U);
	::llc::pnco<SPtrObject>	pointer			= pointerRef;
	pointerRef = 0;
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_INSTANCE, 0 == instance, "Created boundary instance:%p.", instance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_REFERENCE, 0 == pointer.get_ref(), "Created boundary reference:%p.", pointer.get_ref());
	SPtrObject					* typedInstance		= 0;
	SPtrObject					* asResult			= pointer.as(&typedInstance);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_AS_RESULT, asResult != instance , "Typed result:%p, expected:%p.", asResult, instance);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_AS_OUTPUT, typedInstance != instance , "Typed output:%p, expected:%p.", typedInstance, instance);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_AS_COUNT, pointer.get_ref()->References != 1 , "Typed boundary references:%" LLC_FMT_S2 ".", (::llc::s2_t)pointer.get_ref()->References);

	::llc::gref<SPtrObject>	* replacementRef		= 0;
	SPtrObject					* replacement			= ::llc::ref_create(replacementRef, 0x22U);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_REPLACEMENT_INSTANCE, 0 == replacement , "Replacement instance:%p.", replacement);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_REPLACEMENT_REFERENCE, 0 == replacementRef , "Replacement reference:%p.", replacementRef);
	pointer.set_ref(replacementRef);
	replacementRef = 0;
	SPtrObject					* currentInstance		= pointer.get_ref() ? pointer.operator->() : 0;
	cnst ::llc::s2_t			currentReferences	= pointer.get_ref() ? (::llc::s2_t)pointer.get_ref()->References : -1;
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_SET_REFERENCE, 0 == pointer.get_ref() , "set_ref() reference:%p.", pointer.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_SET_INSTANCE, currentInstance != replacement , "set_ref() instance:%p, expected:%p.", currentInstance, replacement);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_SET_COUNT, currentReferences != 1 , "set_ref() references:%" LLC_FMT_S2 ".", currentReferences);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_SET_CONSTRUCTIONS, SPtrObject::Constructions != 2 , "set_ref() constructions:%u.", SPtrObject::Constructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_SET_DESTRUCTIONS, SPtrObject::Destructions != 1 , "set_ref() destructions:%u.", SPtrObject::Destructions);

	::llc::gref<SPtrObject>	* adoptedRef			= 0;
	SPtrObject					* adoptedInstance		= ::llc::ref_create(adoptedRef, 0x33U);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_ADOPT_INSTANCE, 0 == adoptedInstance , "Adopted instance:%p.", adoptedInstance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_ADOPT_REFERENCE, 0 == adoptedRef , "Adopted reference:%p.", adoptedRef);
	::llc::pnco<SPtrObject>	adopted				= adoptedRef;
	adoptedRef = 0;
	SPtrObject					* adoptedCurrent		= adopted.get_ref() ? adopted.operator->() : 0;
	cnst ::llc::s2_t			adoptedReferences	= adopted.get_ref() ? (::llc::s2_t)adopted.get_ref()->References : -1;
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_BOUNDARY_ADOPT_OWNER, 0 == adopted.get_ref() , "Adopted owner reference:%p.", adopted.get_ref());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_ADOPT_IDENTITY, adoptedCurrent != adoptedInstance , "Adopted current instance:%p, expected:%p.", adoptedCurrent, adoptedInstance);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_ADOPT_COUNT, adoptedReferences != 1 , "Adopted references:%" LLC_FMT_S2 ".", adoptedReferences);

	if_fail_fe(pointer.clear());
	if_fail_fe(adopted.clear());
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_FINAL_CONSTRUCTIONS, SPtrObject::Constructions != 3 , "Boundary lifecycle constructions:%u.", SPtrObject::Constructions);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_BOUNDARY_FINAL_DESTRUCTIONS, SPtrObject::Destructions != 3 , "Boundary lifecycle destructions:%u.", SPtrObject::Destructions);
	stct SPtrDerived : SPtrObject {};
	SPtrDerived sentinel;
	::llc::gref<SPtrObject> * castRef = 0;
	SPtrObject * castInstance = ::llc::ref_create(castRef, 0x44U);
	::llc::pnco<SPtrObject> castSource = castRef;
	castRef = 0;
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_AS_FAILURE_SOURCE_INSTANCE, 0 == castInstance, "Failed-cast source instance:%p.", castInstance);
	LLC_TEST_REQUIREF(errors, PTR_TEST_RESULT_AS_FAILURE_SOURCE_REFERENCE, 0 == castSource.get_ref(), "Failed-cast source reference:%p.", castSource.get_ref());
	SPtrDerived * failedOutput = &sentinel;
	SPtrObject * failedResult = castSource.as(&failedOutput);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_AS_FAILURE_RESULT, failedResult, "Failed-cast result:%p, expected:null.", failedResult);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_AS_FAILURE_OUTPUT, failedOutput, "Failed-cast output:%p, expected:null.", failedOutput);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_AS_FAILURE_COUNT, castSource.get_ref()->References != 1, "Failed-cast references:%" LLC_FMT_S2 ", expected:1.", (::llc::s2_t)castSource.get_ref()->References);
	::llc::pnco<SPtrObject> emptySource;
	SPtrObject * emptyOutput = castInstance;
	SPtrObject * emptyResult = emptySource.as(&emptyOutput);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_AS_EMPTY_RESULT, emptyResult, "Empty-source result:%p, expected:null.", emptyResult);
	LLC_TEST_CHECKF(errors, PTR_TEST_RESULT_AS_EMPTY_OUTPUT, emptyOutput, "Empty-source output:%p, expected:null.", emptyOutput);
	if_fail_fe(castSource.clear());
	rtrn 0;
}

GDEFINE_ENUM_TYPE(POOL_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, FIRST_PAGE, 1, "The first page did not fill exactly.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, SECOND_PAGE, 2, "The allocation after a full page did not open a second page.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, REUSE, 3, "A released reference slot was not reused.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, SHARED, 4, "A shared reference was destroyed before its last release.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, DESTRUCTION, 5, "Reference destruction count is wrong.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, EMPTY, 6, "References remained after all releases.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, THIRD_PAGE, 7, "Crossing the next page boundary did not create exactly one page.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, LIFO, 8, "Released slots were not reused in last-in-first-out order.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, ONE_SLOT, 9, "A single-slot page did not cross and recycle correctly.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, ALIGNMENT, 10, "The pooled object storage did not retain object alignment.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, THROW_RECYCLE, 11, "A failed constructor did not return its slot to the pool.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, REPEAT, 12, "Repeated whole-page recycling changed pool capacity or live count.");
GDEFINE_ENUM_VALUED(POOL_TEST_RESULT, SCOPE_DESTRUCTION, 13, "Pool shutdown did not destroy a live object.");

static ::llc::err_t testReferencePool(::llc::ATestError & errors) {
    struct probe {
        ::llc::u2_t Value;
        ::llc::u2_t * Destructions;
        probe(::llc::u2_t value, ::llc::u2_t * destructions) : Value(value), Destructions(destructions) {}
        ~probe() { ++*Destructions; }
    };
    ::llc::u2_t destructions = 0;
    ::llc::ref_pool<probe, 4> pool;
    using ref = ::llc::ref_pool<probe, 4>::reference;
    ref * refs[5] = {};
    for(::llc::u2_t i = 0; i < 4; ++i)
        refs[i] = pool.create(i, &destructions);
    LLC_TEST_REQUIRE(errors, POOL_TEST_RESULT_FIRST_PAGE, pool.page_count() != 1 || pool.live_count() != 4);
    refs[4] = pool.create(4, &destructions);
    LLC_TEST_REQUIRE(errors, POOL_TEST_RESULT_SECOND_PAGE, pool.page_count() != 2 || pool.live_count() != 5 || refs[4]->Column != 0);
    ref * recycled = refs[2];
    pool.release(refs[2]);
    refs[2] = pool.create(9, &destructions);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_REUSE, refs[2] != recycled || refs[2]->Instance->Value != 9);
    ref * shared = pool.acquire(refs[0]);
    pool.release(refs[0]);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_SHARED, destructions != 1 || shared->References != 1);
    pool.release(shared);
    for(::llc::u2_t i = 1; i < 5; ++i)
        pool.release(refs[i]);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_DESTRUCTION, destructions != 6);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_EMPTY, pool.live_count() != 0 || pool.page_count() != 2);
    pool.release(refs[0]);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_EMPTY, pool.live_count() != 0);

    ref * many[12] = {};
    for(::llc::u2_t i = 0; i < 12; ++i)
        many[i] = pool.create(i, &destructions);
    LLC_TEST_REQUIRE(errors, POOL_TEST_RESULT_THIRD_PAGE, pool.page_count() != 3 || pool.live_count() != 12);
    ref * firstReleased = many[1];
    ref * lastReleased = many[2];
    pool.release(many[1]);
    pool.release(many[2]);
    many[2] = pool.create(20, &destructions);
    many[1] = pool.create(21, &destructions);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_LIFO, many[2] != lastReleased || many[1] != firstReleased);
    for(ref * & item : many)
        pool.release(item);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_EMPTY, pool.live_count() != 0 || pool.page_count() != 3);
    for(::llc::u2_t cycle = 0; cycle < 16; ++cycle) {
        for(::llc::u2_t i = 0; i < 12; ++i)
            many[i] = pool.create(i, &destructions);
        LLC_TEST_CHECK(errors, POOL_TEST_RESULT_REPEAT, pool.page_count() != 3 || pool.live_count() != 12);
        for(ref * & item : many)
            pool.release(item);
        LLC_TEST_CHECK(errors, POOL_TEST_RESULT_REPEAT, pool.page_count() != 3 || pool.live_count() != 0);
    }

    ::llc::ref_pool<probe, 1> single;
    auto * singleFirst = single.create(1, &destructions);
    auto * singleSecond = single.create(2, &destructions);
    auto * singleIdentity = singleFirst;
    single.release(singleFirst);
    auto * singleRecycled = single.create(3, &destructions);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_ONE_SLOT, single.page_count() != 2 || singleRecycled != singleIdentity || single.live_count() != 2);
    single.release(singleSecond);
    single.release(singleRecycled);

    struct alignas(64) aligned_probe { ::llc::u0_t Value[64] = {7}; };
    ::llc::ref_pool<aligned_probe, 2> aligned;
    auto * alignedRef = aligned.create();
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_ALIGNMENT, !alignedRef || (::llc::u3_t)alignedRef->Instance % alignof(aligned_probe));
    aligned.release(alignedRef);

    const ::llc::u2_t beforeScope = destructions;
    {
        ::llc::ref_pool<probe, 1> scoped;
        scoped.create(1, &destructions);
    }
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_SCOPE_DESTRUCTION, destructions != beforeScope + 1);

#if defined(_CPPUNWIND) || defined(__EXCEPTIONS)
    struct throwing_probe {
        throwing_probe(bool fail) { if(fail) throw 7; }
    };
    ::llc::ref_pool<throwing_probe, 1> throwing;
    bool didThrow = false;
    try { throwing.create(true); }
    catch(...) { didThrow = true; }
    auto * afterThrow = throwing.create(false);
    LLC_TEST_CHECK(errors, POOL_TEST_RESULT_THROW_RECYCLE, !didThrow || !afterThrow || throwing.page_count() != 1 || throwing.live_count() != 1);
    throwing.release(afterThrow);
#endif

    constexpr ::llc::u2_t iterations = 10000;
    const auto poolStart = ::std::chrono::steady_clock::now();
    for(::llc::u2_t i = 0; i < iterations; ++i) {
        ref * current = pool.create(i, &destructions);
        pool.release(current);
    }
    const auto poolStop = ::std::chrono::steady_clock::now();
    const auto simpleStart = poolStop;
    for(::llc::u2_t i = 0; i < iterations; ++i) {
        ::llc::gref<probe> * current = {};
        ::llc::ref_create(current, i, &destructions);
        ::llc::ref_release(current);
    }
    const auto simpleStop = ::std::chrono::steady_clock::now();
    info_printf("Reference benchmark (%u create/release pairs): pool=%lld us; llc_ref=%lld us."
        , iterations
        , (long long)::std::chrono::duration_cast<::std::chrono::microseconds>(poolStop - poolStart).count()
        , (long long)::std::chrono::duration_cast<::std::chrono::microseconds>(simpleStop - simpleStart).count());
    return 0;
}

GDEFINE_ENUM_TYPE(QUICK_POOL_TEST_RESULT, ::llc::u0_t);
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, FILL, 1, "The quick stack did not fill at page capacity.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, FLUSH, 2, "A full quick stack did not flush to its pages.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, QUICK_REUSE, 3, "The newest quick stack reference was not reused first.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, PAGE_REUSE, 4, "A flushed page reference was not reused.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, SHARED, 5, "Shared quick-stack reference was destroyed early.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, EMPTY, 6, "Quick-stack manager retained live references.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, WHOLE_PAGES, 7, "Whole-page recycling lost, duplicated, or reallocated a reference.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, CONCURRENT, 8, "Concurrent create and release changed the live or destruction count.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, ONE_SLOT, 9, "A single-slot quick stack did not flush and recycle correctly.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, THROW_RECYCLE, 10, "A throwing constructor did not recycle a quick or page slot.");
GDEFINE_ENUM_VALUED(QUICK_POOL_TEST_RESULT, SCOPE_DESTRUCTION, 11, "Quick pool shutdown did not destroy a live object.");

static ::llc::err_t testReferencePoolQuick(::llc::ATestError & errors) {
    struct probe {
        ::llc::u2_t * Destructions;
        probe(::llc::u2_t * destructions) : Destructions(destructions) {}
        ~probe() { ++*Destructions; }
    };
    ::llc::u2_t destructions = 0;
    ::llc::ref_pool_quick<probe, 4> pool;
    using ref = ::llc::ref_pool_quick<probe, 4>::reference;
    ref * refs[5] = {};
    for(::llc::u2_t i = 0; i < 5; ++i)
        refs[i] = pool.create(&destructions);
    ref * firstPageLast = refs[3];
    ref * secondPageFirst = refs[4];
    for(::llc::u2_t i = 0; i < 4; ++i)
        pool.release(refs[i]);
    LLC_TEST_REQUIRE(errors, QUICK_POOL_TEST_RESULT_FILL, pool.quick_count() != 4 || pool.page_count() != 2);
    pool.release(refs[4]);
    LLC_TEST_REQUIRE(errors, QUICK_POOL_TEST_RESULT_FLUSH, pool.quick_count() != 1 || pool.live_count() != 0 || pool.page_count() != 2);
    refs[4] = pool.create(&destructions);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_QUICK_REUSE, refs[4] != secondPageFirst || pool.quick_count() != 0);
    refs[3] = pool.create(&destructions);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_PAGE_REUSE, refs[3] != firstPageLast || pool.page_count() != 2);
    ref * shared = pool.acquire(refs[4]);
    pool.release(refs[4]);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_SHARED, destructions != 5 || pool.live_count() != 2);
    pool.release(shared);
    pool.release(refs[3]);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_EMPTY, pool.live_count() != 0 || destructions != 7);

    ::llc::ref_pool_quick<probe, 4> stress;
    ref * all[16] = {};
    ref * identities[16] = {};
    for(::llc::u2_t i = 0; i < 16; ++i)
        identities[i] = all[i] = stress.create(&destructions);
    for(::llc::u2_t cycle = 0; cycle < 16; ++cycle) {
        for(::llc::u2_t i = 16; i; --i)
            stress.release(all[i - 1]);
        LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_WHOLE_PAGES, stress.page_count() != 4 || stress.live_count() != 0);
        for(::llc::u2_t i = 0; i < 16; ++i)
            all[i] = stress.create(&destructions);
        bool identityError = stress.page_count() != 4 || stress.live_count() != 16;
        for(::llc::u2_t i = 0; i < 16; ++i) {
            bool found = false;
            for(::llc::u2_t j = 0; j < 16; ++j) {
                found |= all[i] == identities[j];
                if(j < i)
                    identityError |= all[i] == all[j];
            }
            identityError |= !found;
        }
        LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_WHOLE_PAGES, identityError);
    }
    for(ref * & item : all)
        stress.release(item);

    ::llc::ref_pool_quick<probe, 1> single;
    auto * first = single.create(&destructions);
    auto * second = single.create(&destructions);
    auto * firstIdentity = first;
    auto * secondIdentity = second;
    single.release(first);
    single.release(second);
    second = single.create(&destructions);
    first = single.create(&destructions);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_ONE_SLOT, single.page_count() != 2 || second != secondIdentity || first != firstIdentity);
    single.release(first);
    single.release(second);

    const ::llc::u2_t beforeScope = destructions;
    {
        ::llc::ref_pool_quick<probe, 1> scoped;
        scoped.create(&destructions);
    }
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_SCOPE_DESTRUCTION, destructions != beforeScope + 1);

#if defined(_CPPUNWIND) || defined(__EXCEPTIONS)
    struct throwing_probe {
        throwing_probe(bool fail) { if(fail) throw 7; }
    };
    ::llc::ref_pool_quick<throwing_probe, 1> throwing;
    bool pageThrow = false;
    bool quickThrow = false;
    try { throwing.create(true); } catch(...) { pageThrow = true; }
    auto * afterPageThrow = throwing.create(false);
    throwing.release(afterPageThrow);
    try { throwing.create(true); } catch(...) { quickThrow = true; }
    auto * afterQuickThrow = throwing.create(false);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_THROW_RECYCLE, !pageThrow || !quickThrow || !afterQuickThrow || throwing.page_count() != 1 || throwing.live_count() != 1);
    throwing.release(afterQuickThrow);
#endif

    struct concurrent_probe {
        ::std::atomic<::llc::u2_t> * Destructions;
        concurrent_probe(::std::atomic<::llc::u2_t> * destructions) : Destructions(destructions) {}
        ~concurrent_probe() { ++*Destructions; }
    };
    ::std::atomic<::llc::u2_t> concurrentDestructions = 0;
    auto exercise = [&](auto & manager) {
        auto worker = [&]() {
            for(::llc::u2_t i = 0; i < 1000; ++i) {
                auto * current = manager.create(&concurrentDestructions);
                manager.release(current);
            }
        };
        ::std::thread workers[4] = {::std::thread(worker), ::std::thread(worker), ::std::thread(worker), ::std::thread(worker)};
        for(auto & workerThread : workers)
            workerThread.join();
        return manager.live_count() == 0;
    };
    ::llc::ref_pool<concurrent_probe, 8> concurrentPage;
    ::llc::ref_pool_quick<concurrent_probe, 8> concurrentQuick;
    const bool concurrentPageClean = exercise(concurrentPage);
    const bool concurrentQuickClean = exercise(concurrentQuick);
    LLC_TEST_CHECK(errors, QUICK_POOL_TEST_RESULT_CONCURRENT, !concurrentPageClean || !concurrentQuickClean || concurrentDestructions != 8000);

    constexpr ::llc::u2_t iterations = 10000;
    const auto begin = ::std::chrono::steady_clock::now();
    for(::llc::u2_t i = 0; i < iterations; ++i) {
        ref * current = pool.create(&destructions);
        pool.release(current);
    }
    const auto end = ::std::chrono::steady_clock::now();
    info_printf("Quick reference benchmark (%u create/release pairs): %lld us."
        , iterations
        , (long long)::std::chrono::duration_cast<::std::chrono::microseconds>(end - begin).count());
    return 0;
}

::llc::err_t test_ptr(::llc::ATestError & errors, [[maybe_unused]] ::llc::vcst_t outputFolder) {
	if_fail_fe(testPointerDefaultState(errors));
	if_fail_fe(testPointerPOD(errors));
	if_fail_fe(testPointerObject(errors));
	if_fail_fe(testPointerNCO(errors));
	if_fail_fe(testPointerReferenceBoundary(errors));
	if_fail_fe(testReferencePool(errors));
	if_fail_fe(testReferencePoolQuick(errors));
	rtrn 0;
}

/// GCore_function_macros.h
///
/// Function definitions as macros for common functions for handling reference counting and save/load core structures to/from file/memory streams.
/// NOTES: 
/// - As this function contains function definitions, it should be include only in the .cpp files that require it, 
/// instead of including in a header file, in order to reduce compile times.
///
/// - These functions are low level functions written in C which were been tested thorougly and may require 
/// a good understanding of software engineering and resource management to be able to modify them properly.
/// 
/// This file is part of the Game Object Data System.
/// 2013 (c) Pablo Ariel Zorrilla Cepeda
#ifndef _GCORE_FUNCTION_MACROS_H
#define _GCORE_FUNCTION_MACROS_H

#include "GCore_macros.h"
#include "GCore_io_function_macros.h"
#include "GCore_memory_function_macros.h"
#include "GCore_interface_function_macros.h"
#include "gbaselist.h"

//-------------------------------------------------------------// gcore_ref //------------------------------------------------------------------------// 
#if defined( DEBUG  ) || defined(_DEBUG)
#define __GCORE_REF_INIT_DEBUG_MEMBERS(NameSpace, baseType)	 size_t	god::gcore_ref<NameSpace::baseType>::__breakAllocID = -1;
#else
#define __GCORE_REF_INIT_DEBUG_MEMBERS(NameSpace, baseType)				
#endif

#define __GCORE_REF_INIT_STATIC_MEMBERS(NameSpace, baseType)															\
	__GCORE_REF_INIT_DEBUG_MEMBERS(NameSpace, baseType);																\
	const god::cue_t	god::gcore_ref<NameSpace::baseType>::__kCue			= #baseType;								\
	const uint32_t		god::gcore_ref<NameSpace::baseType>::__kDataSize	= sizeof(NameSpace::baseType);				\
	const uint8_t		god::gcore_ref<NameSpace::baseType>::__kCueLen		= (uint8_t)strlen(#baseType);				\
	template<>			god::gcore_ref<NameSpace::baseType>*	god::gbase_ptr<NameSpace::baseType>::INVALID = 0;		\
	template<>			god::gcore_ref<NameSpace::baseType>*	god::cbaselist_safe<NameSpace::baseType>::INVALID = 0;

#define __GDEFINE_ALL_CORE_REF_FUNCTIONS_BUT_CREATEOBJECT_AND_INITTYPE(NameSpace, baseType)	\
	__GDEFINE_CREATECUSTOM(NameSpace, baseType);												\
	__GDEFINE_ACQUIRE(NameSpace,baseType);														\
	__GDEFINE_RELEASE(NameSpace,baseType);														\
	__GDEFINE_RELEASEARRAY(NameSpace,baseType);													\
	__GDEFINE_AMIOWNING(NameSpace,baseType);													\

#define __GCORE_POD_INIT_STATIC_MEMBERS(NameSpace, baseType)														\
	__GCORE_REF_INIT_STATIC_MEMBERS(NameSpace, baseType);															\
	/*template<> god::gcore_ref<NameSpace::baseType>*	god::gbasepod_list_safe<NameSpace::baseType>::INVALID	= 0;*/

#define __GCORE_POD_DEFAULT_PAGE_SIZE 1024

#define __GCORE_POD_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, pageSize)									\
	__GCORE_POD_INIT_STATIC_MEMBERS(NameSpace, baseType)																			\
	namespace NameSpace{																											\
		static god::__CPODDestructor<NameSpace::baseType, pageSize>	__g_##baseType##Destructor(NameSpace::grelease, NameSpace::gacquire, cleanupFunc);	\
		static god::__CStructSerializer<NameSpace::baseType>		__g_##baseType##Serializer;										\
	}
#define __GCORE_POD_INIT_TYPE_CUSTOMCLEANUP(NameSpace, baseType, cleanupFunc)	__GCORE_POD_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, __GCORE_POD_DEFAULT_PAGE_SIZE)
#define __GCORE_POD_INIT_TYPE_CUSTOMPAGE(NameSpace, baseType, pageSize)			__GCORE_POD_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, pageSize)
#define __GCORE_POD_INIT_TYPE(NameSpace, baseType)								__GCORE_POD_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, __GCORE_POD_DEFAULT_PAGE_SIZE)

#define __GDEFINE_ALL_CORE_POD_FUNCTIONS_BUT_CREATEDATA_AND_INITTYPE(NameSpace, baseType)	\
	__GDEFINE_ALL_CORE_REF_FUNCTIONS_BUT_CREATEOBJECT_AND_INITTYPE(NameSpace, baseType);	\
	__GDEFINE_CLONE(NameSpace, baseType);													\
	__GDEFINE_COMPARE(NameSpace, baseType);													\
	__GDEFINE_COPY(NameSpace, baseType);													\
	__GDEFINE_FILEMEM_SERIALIZATION_FUNCTIONS(NameSpace, baseType);							\
	__GDEFINE_FILEMEM_STREAMING_FUNCTIONS(NameSpace, baseType);								\


#define GDEFINE_POD_FUNCTIONS_NOINIT_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, customCleanup, pageSize)		\
	__GCORE_POD_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, customCleanup, pageSize)				\
	__GDEFINE_ALL_CORE_POD_FUNCTIONS_BUT_CREATEDATA_AND_INITTYPE(NameSpace, baseType)						\
	__GDEFINE_CREATEDATA_NOINIT(NameSpace, baseType);

#define GDEFINE_POD_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, pageSize)	\
	__GCORE_POD_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, pageSize)	\
	__GDEFINE_ALL_CORE_POD_FUNCTIONS_BUT_CREATEDATA_AND_INITTYPE(NameSpace, baseType)			\
	__GDEFINE_CREATEDATA(NameSpace, baseType);

#define GDEFINE_POD_FUNCTIONS_CUSTOMPAGE(NameSpace, baseType, pageSize)					GDEFINE_POD_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, pageSize)	
#define GDEFINE_POD_FUNCTIONS_CUSTOMCLEANUP(NameSpace, baseType, cleanupFunc)			GDEFINE_POD_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, __GCORE_POD_DEFAULT_PAGE_SIZE)
#define GDEFINE_POD_FUNCTIONS(NameSpace, baseType)										GDEFINE_POD_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, __GCORE_POD_DEFAULT_PAGE_SIZE)	
#define GDEFINE_POD_FUNCTIONS_NOINIT_CUSTOMPAGE(NameSpace, baseType, pageSize)			GDEFINE_POD_FUNCTIONS_NOINIT_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, pageSize)	
#define GDEFINE_POD_FUNCTIONS_NOINIT_CUSTOMCLEANUP(NameSpace, baseType, customCleanup)	GDEFINE_POD_FUNCTIONS_NOINIT_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, customCleanup, __GCORE_POD_DEFAULT_PAGE_SIZE)	
#define GDEFINE_POD_FUNCTIONS_NOINIT(NameSpace, baseType)								GDEFINE_POD_FUNCTIONS_NOINIT_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, __GCORE_POD_DEFAULT_PAGE_SIZE)	

#define GDEFINE_POD_CUSTOMSTRING(NameSpace, baseType, format, ...)	\
	GDEFINE_POD_FUNCTIONS(NameSpace, baseType)						\
	GDEFINE_PRINTPOD(NameSpace, baseType, format, __VA_ARGS__)
	
#define GDEFINE_POD_NOINIT_CUSTOMSTRING(NameSpace, baseType, format, ...)	\
	GDEFINE_POD_FUNCTIONS_NOINIT(NameSpace, baseType)						\
	GDEFINE_PRINTPOD(NameSpace, baseType, format, __VA_ARGS__)

#define GDEFINE_POD_CUSTOMCLEANUP(NameSpace, baseType, cleanupFunc)			\
	GDEFINE_POD_FUNCTIONS_CUSTOMCLEANUP(NameSpace, baseType, cleanupFunc)	\
	GDEFINE_PRINTPOD(NameSpace, baseType, "{}", )

#define GDEFINE_POD(NameSpace, baseType)		\
	GDEFINE_POD_FUNCTIONS(NameSpace, baseType)	\
	GDEFINE_PRINTPOD(NameSpace, baseType, "{}", )
	
#define GDEFINE_POD_NOINIT(NameSpace, baseType)			\
	GDEFINE_POD_FUNCTIONS_NOINIT(NameSpace, baseType)	\
	GDEFINE_PRINTPOD(NameSpace, baseType, "{}", )
	


//-------------------------------------------------------------// gcore_ref //------------------------------------------------------------------------// 

#define __GCORE_OBJ_DEFAULT_PAGE_SIZE 1024

#define __GCORE_OBJECT_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, pageSize)					\
	__GCORE_REF_INIT_STATIC_MEMBERS(NameSpace, baseType)																\
	namespace NameSpace{																								\
		static god::__CObjDestructor<NameSpace::baseType, pageSize>	__g_##baseType##Destructor(NameSpace::grelease, NameSpace::gacquire);	\
	}
#define __GCORE_OBJECT_INIT_TYPE_CUSTOMCLEANUP(NameSpace, baseType, cleanupFunc)	__GCORE_OBJECT_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, __GCORE_OBJ_DEFAULT_PAGE_SIZE)
#define __GCORE_OBJECT_INIT_TYPE_CUSTOMPAGE(NameSpace, baseType, pageSize)			__GCORE_OBJECT_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, pageSize)
#define __GCORE_OBJECT_INIT_TYPE(NameSpace, baseType)								__GCORE_OBJECT_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, __GCORE_OBJ_DEFAULT_PAGE_SIZE)

#define GDEFINE_OBJ_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, pageSize)	\
	__GCORE_OBJECT_INIT_TYPE_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, pageSize)	\
	__GDEFINE_ALL_CORE_REF_FUNCTIONS_BUT_CREATEOBJECT_AND_INITTYPE(NameSpace, baseType)			\
	__GDEFINE_CREATEOBJECT(NameSpace, baseType);

#define GDEFINE_OBJ_FUNCTIONS_CUSTOMPAGE(NameSpace, baseType, pageSize)					GDEFINE_OBJ_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, pageSize)	
#define GDEFINE_OBJ_FUNCTIONS_CUSTOMCLEANUP(NameSpace, baseType, cleanupFunc)			GDEFINE_OBJ_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, cleanupFunc, __GCORE_OBJ_DEFAULT_PAGE_SIZE)
#define GDEFINE_OBJ_FUNCTIONS(NameSpace, baseType)										GDEFINE_OBJ_FUNCTIONS_CUSTOMCLEANUP_CUSTOMPAGE(NameSpace, baseType, 0, __GCORE_OBJ_DEFAULT_PAGE_SIZE)	

#define GDEFINE_OBJ_CUSTOMSTRING(NameSpace, baseType, format, ...)	\
	GDEFINE_OBJ_FUNCTIONS(NameSpace, baseType)						\
	GDEFINE_PRINTOBJ(NameSpace, baseType, format, __VA_ARGS__)
	
#define GDEFINE_OBJ(NameSpace, baseType)		\
	GDEFINE_OBJ_FUNCTIONS(NameSpace, baseType)	\
	GDEFINE_PRINTOBJ(NameSpace, baseType, "{}", )
	
static const char* STRING_BOOL_TRUE = "true";
static const char* STRING_BOOL_FALSE = "false";
//static const wchar_t* WSTRING_BOOL_TRUE = L"true";
//static const wchar_t* WSTRING_BOOL_FALSE = L"false";

inline static const char* G_CSTRING_FROM_BOOL(bool b) {
  return b ? STRING_BOOL_TRUE : STRING_BOOL_FALSE;
}
//inline static const wchar_t* G_WSTRING_FROM_BOOL(bool b) {
//  return b ? WSTRING_BOOL_TRUE : WSTRING_BOOL_FALSE;
//}


#endif // _GCORE_FUNCTION_MACROS_H

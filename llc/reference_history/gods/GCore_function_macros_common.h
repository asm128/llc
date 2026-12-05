
#ifndef __GCORE_FUNCTION_MACROS_COMMON_H
#define __GCORE_FUNCTION_MACROS_COMMON_H

static const char* __string_table_errors[4]= {
											"Buffer overrun detected!",
											"Reference counter is zero! This is often because of a gpod_ptr being cast to either a GRDS(S) or a GOSH() type and then released with grelease()/greleaseInterface(). As casting to a reference to the GRDS/GOSH doesn't mean the pointer is being copied, the reference counter is not incremented.",
											"Reference counter is non-zero! This is often because of a gpod_ptr being cast to either a GRDS(S) or a GOSH() type and then released with grelease()/greleaseInterface(). As casting to a reference to the GRDS/GOSH doesn't mean the pointer is being copied, the reference counter is not incremented.",
											"Heap corruption detected!"
										};		

#define BINFIBO						1458552799L
#define errmsg_buffover()			error_printf("%s", __string_table_errors[0])
#define errmsg_refcountnull()		error_printf("%s", __string_table_errors[1])
#define errmsg_refcountnonnull()	error_printf("%s", __string_table_errors[2])
#define errmsg_heapcorrupt()		error_printf("%s", __string_table_errors[3])

#define GODS_MTSUPPORT

#if(defined(GCORE_FUNCTIONS_INTERLOCKED) || defined(GODS_MTSUPPORT))
#	if (defined( _WIN64 ) || defined( WIN64 ) || defined( _WIN32 ) || defined( WIN32 ))  
#		include <Windows.h>
#		if (defined( _WIN64 ) || defined( WIN64 )) 
#			define __GWINTERLOCKEDINCREMENT(nCount)	( InterlockedIncrement64( &nCount ) )
#			define __GWINTERLOCKEDDECREMENT(nCount)	( InterlockedDecrement64( &nCount ) )
#		elif (defined( _WIN32 ) || defined( WIN32 )) 
#			define __GWINTERLOCKEDINCREMENT(nCount)	( InterlockedIncrement( &nCount ) )
#			define __GWINTERLOCKEDDECREMENT(nCount)	( InterlockedDecrement( &nCount ) )
#		endif
#		define DECLARE_CRITICAL_SECTION(Name)	CRITICAL_SECTION Name
#		define INIT_CRITICAL_SECTION(Name)		InitializeCriticalSectionAndSpinCount(&Name, 1024)
#		define ENTER_CRITICAL_SECTION(Name)		EnterCriticalSection(  &Name )
#		define LEAVE_CRITICAL_SECTION(Name)		LeaveCriticalSection(  &Name )
#		define DELETE_CRITICAL_SECTION(Name)	DeleteCriticalSection( &Name )
#	else
#		include <mutex>
#		define __GWINTERLOCKEDINCREMENT(nCount)	(++(nCount))
#		define __GWINTERLOCKEDDECREMENT(nCount)	(--(nCount))
#		define DECLARE_CRITICAL_SECTION(Name)	std::mutex Name //(true)
#		define INIT_CRITICAL_SECTION(Name)		(1)
#		define ENTER_CRITICAL_SECTION(Name)		(Name).lock()
#		define LEAVE_CRITICAL_SECTION(Name)		(Name).unlock()
#		define DELETE_CRITICAL_SECTION(Name)	(1)
#	endif
#else
#	define __GWINTERLOCKEDINCREMENT(nCount)	(++(nCount))
#	define __GWINTERLOCKEDDECREMENT(nCount)	(--(nCount))
#	define DECLARE_CRITICAL_SECTION(...)	
#	define INIT_CRITICAL_SECTION(...)		(1)
#	define ENTER_CRITICAL_SECTION(...)		(0)
#	define LEAVE_CRITICAL_SECTION(...)		(0)
#	define DELETE_CRITICAL_SECTION(...)		(0)
#endif

//--------------------------------------------------------------
#define __GDEFINE_RELEASE( NameSpace, baseType )							\
	void NameSpace::grelease( god::gcore_ref<baseType>** _p )				\
	{																		\
		/*GPROFILE_FUNCTION();*/											\
		if( 0 == (*_p) )													\
			return;															\
		typedef void(*funcType)(god::gcore_ref<baseType>**);				\
		if( (*_p)->Globals->__prelease != (funcType)NameSpace::grelease )	\
			(*_p)->Globals->__prelease(_p);									\
		else																\
			NameSpace::__g_##baseType##Destructor.releaseRef(_p);		\
	};


#define __GDEFINE_ACQUIRE( NameSpace, baseType )											\
	god::gcore_ref<NameSpace::baseType>* NameSpace::gacquire( god::gcore_ref<baseType>* p )	\
	{																						\
		return __g_##baseType##Destructor.acquireRef( p );									\
	}																						\
	NameSpace::baseType* NameSpace::gget( god::gcore_ref<baseType>* p )						\
	{																						\
		return __g_##baseType##Destructor.getInstance( p );									\
	}																						\
	const NameSpace::baseType* NameSpace::gget( const god::gcore_ref<baseType>* p )			\
	{																						\
		return __g_##baseType##Destructor.getInstance( p );									\
	}																						\
	void NameSpace::gget( baseType& out, const god::gcore_ref<baseType>* p )				\
	{																						\
		__g_##baseType##Destructor.getInstance( out, p );									\
	}

#define __GDEFINE_CREATECUSTOM(NameSpace, baseType )								\
	void NameSpace::gcreate( god::gcore_ref<baseType>** p1, const baseType& src )	\
	{																				\
		NameSpace::__g_##baseType##Destructor.createRef(p1, src);				\
	}


#define __GDEFINE_AMIOWNING( NameSpace, baseType )									\
	size_t NameSpace::gwritable( const god::gcore_ref<baseType>* in_CoreInstance )	\
	{																				\
		return ( in_CoreInstance && in_CoreInstance->__nRefCount == 1 );			\
	};

#define __GDEFINE_RELEASEARRAY( NameSpace, baseType )													\
	void NameSpace::grelease( god::gcore_ref<baseType>** in_lstCoreInstances, uint32_t* nElementCount )	\
	{																									\
		while( *nElementCount )																			\
			grelease( &in_lstCoreInstances[--(*nElementCount)] );										\
	};



#if defined( _WIN64 )
#define REFCOUNT_T __int64
#elif defined (_WIN32)
#define REFCOUNT_T long
#else
#define REFCOUNT_T size_t
#endif
		
#endif // __GCORE_FUNCTION_MACROS_COMMON_H
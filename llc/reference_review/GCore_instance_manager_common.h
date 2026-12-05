#include "GCore_function_macros_common.h"
#include <vector>

#ifndef __GCORE_INSTANCE_MANAGER_COMMON_H
#define __GCORE_INSTANCE_MANAGER_COMMON_H

#define GODS_FORCE_ALIGN16

namespace god
{
	template <typename _TBase> struct SReferencePage
	{
		typedef gcore_ref<_TBase> _TRef;
		struct SInstanceTable
		{
			const SGCoreGlobals<gcore_ref<_TBase>>*	Globals;
#if defined ( DEBUG ) || defined( _DEBUG )
			size_t ActualEntrySize, ActualSizePadded, ActualAlign;
#endif
			~SInstanceTable()
			{
				if( OriginalInstances )
				{
					debug_printf("releasing %u bytes from data entry page.", Globals->DataSizePadded*Globals->PageSizeInInstances);
					free(OriginalInstances);
				}
			}
			SInstanceTable(const SGCoreGlobals<gcore_ref<_TBase>>* Globals_) 
				:Globals(Globals_)
			{
#if defined ( DEBUG ) || defined( _DEBUG )
				ActualEntrySize = sizeof(SInstanceEntry);
#ifdef GODS_FORCE_ALIGN16
				ActualSizePadded = ( (ActualEntrySize/16) + one_if(ActualEntrySize%16) )*16;
#else
				ActualSizePadded = ( (ActualEntrySize/sizeof(void*)) + one_if(ActualEntrySize%sizeof(void*)) )*sizeof(void*);
#endif
				ActualAlign = uint8_t(
					(0 == (ActualEntrySize % 16))	? 16	: 
					(0 == (ActualEntrySize % 8 ))	? 8		: 
					(0 == (ActualEntrySize % 4 ))	? 4		: 
					(0 == (ActualEntrySize % 2 ))	? 2		: 
				1);
				OriginalInstances = Instances = (char*)malloc(ActualSizePadded*Globals->PageSizeInInstances+16);
				Instances = &Instances[0x10-(0xF & (uintptr_t)&Instances[sizeof(SInstanceEntry::CheckPre)])]; // align to 16 byte boundary
#else
				size_t ActualEntrySize	= sizeof(SInstanceEntry);
				size_t ActualSizePadded = Globals->DataSizePadded;
				size_t ActualAlign		= Globals->DataAlign;
				OriginalInstances = Instances = (char*)malloc(ActualSizePadded*Globals->PageSizeInInstances+16);
				Instances = &Instances[0x10-(0xF & (uintptr_t)Instances)]; // align to 16 byte boundary
#endif
				debug_printf("Loading table.");
#ifdef GODS_FORCE_ALIGN16
				debug_printf("Size of base type: %u. Entry size: %u. Size of entry padded to %u bytes: %u", sizeof(_TBase), ActualEntrySize, 16, ActualSizePadded);
#else
				debug_printf("Size of base type: %u. Entry size: %u. Size of entry padded to %u bytes: %u", sizeof(_TBase), ActualEntrySize, sizeof(void*), ActualSizePadded);
#endif
				if( Globals->DataAlign == 16 )
				{
					debug_printf("Detected align to 16 bytes: %u", Globals->DataAlign);
				}
				else if( !(Globals->DataAlign % sizeof(void*)) )
				{
					debug_printf("Detected align to native size: %u", sizeof(void*));
				}
				else
				{
					debug_printf("Type is not of an aligned size. %u padding bytes will be added.", ActualSizePadded-ActualEntrySize);
				}
			};
			struct SInstanceEntry
			{
#if defined ( DEBUG ) || defined( _DEBUG )
				size_t CheckPre;
#endif
				_TBase ActualInstance;
#if defined ( DEBUG ) || defined( _DEBUG )
				size_t CheckPost;
#endif
			};
			char*		OriginalInstances;
			char*		Instances;
#if defined ( DEBUG ) || defined( _DEBUG )
			SInstanceEntry*		getInstanceEntry(int32_t index){ return (SInstanceEntry*)&Instances[index*ActualSizePadded]; };
#else
			SInstanceEntry*		getInstanceEntry(int32_t index){ return (SInstanceEntry*)&Instances[index*Globals->DataSizePadded]; };
#endif
#if defined ( DEBUG ) || defined( _DEBUG )
			bool isBufferOverrunInstance(const SInstanceEntry& p) const
			{
				if (BINFIBO != p.CheckPre)
				{
					error_printf("Memory was overwritten before the object data.");
					return true;
				}
				else if (BINFIBO != p.CheckPost)
				{
					error_printf("Memory was overwritten after the object data.");
					return true;
				}
				return false;
			}
#endif
		} InstanceTable;

		struct SRefTable
		{
			_TRef**								lstUnusedInstances	;
			_TRef*								lstReferences		;
			size_t								UnusedCount;
			size_t								Capacity;
			const SGCoreGlobals<gcore_ref<_TBase>>*	Globals;
			DECLARE_CRITICAL_SECTION(CriticalSection);
			SRefTable(const SGCoreGlobals<gcore_ref<_TBase>>* Globals_) 
				: CriticalSection({}), UnusedCount(0), Globals(Globals_), Capacity(Globals_->PageSizeInInstances)
			{
				const int inited = INIT_CRITICAL_SECTION(CriticalSection);
				if (!inited)
				{
					error_printf("This should never happen.");
					_CrtDbgBreak();
				}
				lstUnusedInstances	= (_TRef**)malloc( sizeof(_TRef*) *Capacity );
				lstReferences		= (_TRef*)malloc( sizeof(_TRef)  * Capacity );
			}
			~SRefTable(void)
			{
				DELETE_CRITICAL_SECTION(CriticalSection);
				if( lstUnusedInstances	) 
				{
					debug_printf("releasing %u bytes from unused reference stack.", sizeof(_TRef*)*Globals->PageSizeInInstances);
					free( lstUnusedInstances	);
				}
				if( lstReferences		) 
				{
					debug_printf("releasing %u bytes from reference page.", sizeof(_TRef)*Globals->PageSizeInInstances);
					free( lstReferences		);
				}
			}
			void Lock() { ENTER_CRITICAL_SECTION(CriticalSection); };
			void Unlock() { LEAVE_CRITICAL_SECTION(CriticalSection); };
		} RefTable;
		const SGCoreGlobals<gcore_ref<_TBase>>	Globals;
		SReferencePage(	const SGCoreGlobals<gcore_ref<_TBase>>&	globals )
			: Globals(globals), InstanceTable(&globals), RefTable(&globals)
		{
			RefTable.Globals = InstanceTable.Globals = &Globals;
		};
		~SReferencePage(void)
		{
		};

	};

	template <typename _TBase, uint32_t _PageSizeInInstances> class __CBaseReferenceManager
	{
		typedef gcore_ref<_TBase> _TRef;
	public:
		__CBaseReferenceManager(void(*_funcFreeR)(_TRef**), _TRef*(*_funcAcquireR)(_TRef*), size_t objectType):
			LastPageUsed(-1),
			Globals( { 
#if defined(DEBUG) || defined(_DEBUG)
			BINFIBO, // debug check
#endif
			objectType, // object type (0 = plain old data, 1 = c++ object)
			gcore_ref<_TBase>::__kCue, strlen(_TRef::__kCue), (uint32_t)sizeof(_TBase), 
				 uint8_t( // DataAlign
				(0 == (sizeof(_TBase) % 16))	? 16	: 
				(0 == (sizeof(_TBase) % 8 ))	? 8		: 
				(0 == (sizeof(_TBase) % 4 ))	? 4		: 
				(0 == (sizeof(_TBase) % 2 ))	? 2		: 
				1), 
				 uint8_t( // DataReserved													
				( 0 == (sizeof(_TBase) % 16)) ? sizeof(_TBase) / 16 :	
				( 0 == (sizeof(_TBase) % 8))  ? sizeof(_TBase) / 8 :	
				( 0 == (sizeof(_TBase) % 4))  ? sizeof(_TBase) / 4 :	
				( 0 == (sizeof(_TBase) % 2))  ? sizeof(_TBase) / 2 :	
				sizeof(_TBase) ), 
#ifdef GODS_FORCE_ALIGN16
				( (sizeof(_TBase)/16) + one_if(sizeof(_TBase)%16) )*16,  // Data size padded
#else
				( (sizeof(_TBase)/sizeof(void*)) + one_if(sizeof(_TBase)%sizeof(void*)) )*sizeof(void*),  // Data size padded
#endif
				(size_t)-1, // row (invalid row)
				_PageSizeInInstances,
				_funcFreeR, // deallocator function 
				_funcAcquireR
#if defined(DEBUG) || defined(_DEBUG)
				, BINFIBO // debug check
#endif
		} )

		{};
		virtual ~__CBaseReferenceManager()
		{
			/* WARNING! Enabling the following line causes a memory leak!*/
			/* This is because the profiler/debugger relies on this function to work		*/
			/* GPROFILE_METHOD( "__C"#Token"Destructor", "~__C"#Token"Destructor" );	*/
#if defined(DEBUG) || defined(_DEBUG)
			if (Counters.CreatedRefs)
			{
				debug_printf("Instance manager(gcore_ref<%s>) shutting down", _TRef::__kCue);

				debug_printf("%u gcore_ref<%s> instances created	(%u bytes)", Counters.CreatedRefs,	_TRef::__kCue, (sizeof(_TRef) + sizeof(uint32_t))*Counters.CreatedRefs);
				debug_printf("%u gcore_ref<%s> instances acquired	(%u bytes)", Counters.AcquiredRefs, _TRef::__kCue, (sizeof(_TRef) + sizeof(uint32_t))*Counters.AcquiredRefs);
				debug_printf("%u gcore_ref<%s> instances freed		(%u bytes)", Counters.FreedRefs,	_TRef::__kCue, (sizeof(_TRef) + sizeof(uint32_t))*Counters.FreedRefs);
				if (Counters.CreatedRefs > Counters.FreedRefs && (_TRef::__kCue != __GRDS(SBuffer)::__kCue))
				{
					error_printf("Number of instances not released properly: %u.", Counters.CreatedRefs - Counters.FreedRefs);
					_CrtDbgBreak();
				}
				else if (Counters.CreatedRefs < Counters.FreedRefs)
				{
					error_printf("Number of instances deleted but not created by this manager: %u.", Counters.FreedRefs - Counters.CreatedRefs);
					_CrtDbgBreak();
				}
				else if (_TRef::__kCue != __GRDS(SBuffer)::__kCue)
				{
					debug_printf("No count mismatch detected.");
				}
			}
			else if (0 != Counters.FreedRefs)
			{
				error_printf("Number of instances deleted but not created by this manager: %u.", Counters.FreedRefs - Counters.CreatedRefs);
				_CrtDbgBreak();
			}
			else
			{
				//debug_printf("Unused instance manager for gcore_ref<%s> shutting down", _T::__kCue );
			}
#endif
			uint32_t Count = lstReferencePages.size();
			if (lstReferencePages.size())
			{
				debug_printf("Preparing to deallocate %u gcore_ref<%s> pages. (%u bytes)", Count, _TRef::__kCue, ((uint32_t)sizeof(SReferencePage<_TBase>))*Count );
				for (uint32_t i = 0; i < Count; i++)
				{
					if (lstReferencePages[i])
						delete(lstReferencePages[i]);
				};
				debug_printf("Deallocation finished");
			}
			lstReferencePages.clear();
		}
		_TRef* acquireRef(_TRef* p)
		{
			if (p)
			{
				if (0 == p->__nRefCount)
				{
					_printRefCountZero();
#if defined(DEBUG) || defined(_DEBUG)
					error_printf("AllocID: %u", uint32_t(p->AllocID));
#endif
					printInfoString(p);
					_CrtDbgBreak();
				}
#if defined(DEBUG) || defined(_DEBUG)
				if (isBufferOverrunRef(p))
				{
					printInfoString(p);
					_CrtDbgBreak();
				}
#endif
				__GWINTERLOCKEDINCREMENT(p->__nRefCount);
#if defined(DEBUG) || defined(_DEBUG)
				Counters.AcquiredRefs++;
#endif
			}
			return p;
		}
		void releaseRef(_TRef** _p)
		{
			/*GPROFILE_FUNCTION();*/
			_TRef* p0 = *_p;
			(*_p) = 0;

#if defined ( DEBUG ) || defined( _DEBUG )
			if (isBufferOverrunRef(p0))
			{
				_CrtDbgBreak();
			}
#endif
			switch (__GWINTERLOCKEDDECREMENT(p0->__nRefCount))
			{
			default:
				break;
			case ((REFCOUNT_T)0) - 1:
				_printRefCountZero();
#if defined ( DEBUG ) || defined( _DEBUG )
				error_printf("AllocID: %u", uint32_t(p0->AllocID));
#endif
				printInfoString(p0);
				_CrtDbgBreak();
				p0->__nRefCount = 0;
			case 0:
				customDestruct(p0->Instance);
				releaseReferenceToPage(p0);
			}
		};

	protected:
#if defined(DEBUG) || defined(_DEBUG)
		struct SCounters
		{
			refcount_t						CreatedRefs;
			refcount_t						AcquiredRefs;
			refcount_t						FreedRefs;
			SCounters(void)
				:CreatedRefs(0), AcquiredRefs(0), FreedRefs(0)
			{};
		};
#endif
		struct SCriticalStorage
		{
			DECLARE_CRITICAL_SECTION(CriticalSection);
			SCriticalStorage(void)
				:CriticalSection({})
			{
				const int inited = INIT_CRITICAL_SECTION(CriticalSection);
				if (!inited)
				{
					error_printf("This should never happen.");
					_CrtDbgBreak();
				}
			};
			~SCriticalStorage(void)
			{
				DELETE_CRITICAL_SECTION(CriticalSection);
			};

			void Lock() { ENTER_CRITICAL_SECTION(CriticalSection); };
			void Unlock() { LEAVE_CRITICAL_SECTION(CriticalSection); };
		};
		size_t									LastPageUsed;
		std::vector<SReferencePage<_TBase>*>	lstReferencePages;
		const SGCoreGlobals<gcore_ref<_TBase>>	Globals;
#if defined(DEBUG) || defined(_DEBUG)
		SCounters								Counters;
#endif
		SCriticalStorage						ManagerLock;
		SReferencePage<_TBase>* getPage( uint32_t nIndex )
		{
			SReferencePage<_TBase>* result;
			ManagerLock.Lock();
			result = lstReferencePages[nIndex];
			ManagerLock.Unlock();
			return result;
		}
		void createRef_noinit(_TRef** p1)
		{
			/*GPROFILE_FUNCTION();*/
			_TRef* newData = 0;
			if ((-1) != LastPageUsed)
			{
				ManagerLock.Lock();
				SReferencePage<_TBase>::SRefTable* pRefTable = &lstReferencePages[LastPageUsed]->RefTable;
				ManagerLock.Unlock();
				pRefTable->Lock();
				if (pRefTable->UnusedCount)
				{
					newData = pRefTable->lstUnusedInstances[--pRefTable->UnusedCount];
					pRefTable->Unlock();
					if (newData)
						newData->__nRefCount++;
				}
				else
					pRefTable->Unlock();
			}
			if( 0 == newData )
			{
				newData = getNewInstanceFromPage();
			} // for iRefTable
			if (0 == newData) // not found? allocate new page and set up reference
			{
				SGCoreGlobals<gcore_ref<_TBase>>	globals = Globals;
				ManagerLock.Lock();
				globals.Row = lstReferencePages.size();
				SReferencePage<_TBase>* pNewPage = new SReferencePage<_TBase>(globals);
				lstReferencePages.push_back(pNewPage);
				ManagerLock.Unlock();
				createRef_noinit(&newData);
#if defined(DEBUG) || defined(_DEBUG)
				if (newData)
					__GWINTERLOCKEDDECREMENT(Counters.CreatedRefs);
#endif
			}

			if (newData)
			{
#if defined ( DEBUG ) || defined( _DEBUG )
				newData->AllocID = __GWINTERLOCKEDINCREMENT(Counters.CreatedRefs)-1;
				if (newData->__breakAllocID != (-1) && newData->__breakAllocID == newData->AllocID)
				{
					warning_printf("Allocation break triggered.");
					_CrtDbgBreak();
				}
#else
				//Counters.CreatedRefs++;
#endif
			}

			gcore_ref<_TBase>* oldData(*p1);
			(*p1) = newData;
			grelease(&oldData);
		};
		_TRef*		getNewInstanceFromPage()
		{
			_TRef* newObject = 0;
			for (uint32_t iRefTable = 0, pageCount = lstReferencePages.size(); iRefTable < pageCount; iRefTable++)
			{
				ManagerLock.Lock();
				uint32_t pageIndex = (uint32_t)lstReferencePages.size() - iRefTable - 1;
				SReferencePage<_TBase>::SRefTable* pRefTable = &lstReferencePages[pageIndex]->RefTable;
				SReferencePage<_TBase>::SInstanceTable* pObjectTable = &lstReferencePages[pageIndex]->InstanceTable;
				SReferencePage<_TBase>* pPage = lstReferencePages[pageIndex];
				ManagerLock.Unlock();
				pRefTable->Lock();
				if (pRefTable->UnusedCount)
				{
					newObject = pRefTable->lstUnusedInstances[--pRefTable->UnusedCount];
					LastPageUsed = pageIndex;
					pRefTable->Unlock();
					if (newObject)
						newObject->__nRefCount++; // this reference is not in use yet so we can just increment with no locks or fences
					break;
				}
				else if (pRefTable->Capacity)
				{
					int32_t dataIndex = _PageSizeInInstances - pRefTable->Capacity;
					newObject = &pRefTable->lstReferences[dataIndex];
					newObject->Instance = &pObjectTable->getInstanceEntry(dataIndex)->ActualInstance; // &pObjectTable->Instance[dataIndex].ActualObject;
					pRefTable->Capacity--;
					pRefTable->Unlock(); // no need for safety anymore
					newObject->Globals						= &pPage->Globals;
					newObject->__nRefCount					= 1;
#if defined ( DEBUG ) || defined( _DEBUG )
					newObject->Column							= dataIndex;
					pObjectTable->getInstanceEntry(dataIndex)->CheckPre	= 
					pObjectTable->getInstanceEntry(dataIndex)->CheckPost	=
					newObject->CheckPre = newObject->CheckPost			= BINFIBO;
#endif
					break;
				}
				else
					pRefTable->Unlock(); // no need for safety anymore

			}
			return newObject;
		}

		void releaseReferenceToPage(_TRef* p0)
		{
			SReferencePage<_TBase>* pStorage = getPage(p0->Globals->Row); //lstReferencePages[iRefTable];
#if defined ( DEBUG ) || defined( _DEBUG )
			if( pStorage->InstanceTable.isBufferOverrunInstance(*pStorage->InstanceTable.getInstanceEntry(p0->Column)) )
			{
				error_printf("AllocID: %u", uint32_t(p0->AllocID));
				_CrtDbgBreak();
			}
#endif
			SReferencePage<_TBase>::SRefTable* pRefTable	= &pStorage->RefTable;
			pRefTable->Lock();
			if( pRefTable->UnusedCount && 
				pRefTable->lstUnusedInstances[pRefTable->UnusedCount-1]->Instance <
				p0->Instance
				)
			{
				size_t prevPos = pRefTable->UnusedCount-1;
				pRefTable->lstUnusedInstances[pRefTable->UnusedCount] = pRefTable->lstUnusedInstances[prevPos];
				pRefTable->lstUnusedInstances[prevPos] = p0;
				pRefTable->UnusedCount++;
				//debug_printf("sorted out!");
			}
			else
				pRefTable->lstUnusedInstances[pRefTable->UnusedCount++] = p0;
			LastPageUsed = ((-1 == LastPageUsed)||(LastPageUsed < p0->Globals->Row)) ? p0->Globals->Row : LastPageUsed;
			pRefTable->Unlock();
#if defined(DEBUG) || defined(_DEBUG)
			__GWINTERLOCKEDINCREMENT(Counters.FreedRefs);
#endif
		}

		virtual void customDestruct(_TBase* p)
		{
			p->~_TBase();
		}

#if defined ( DEBUG ) || defined( _DEBUG )
		bool isBufferOverrunRef(const _TRef* p) const
		{
			if (BINFIBO != p->CheckPre)
			{
				error_printf("Memory was overwritten before the reference metadata.");
				error_printf("AllocID: %u", uint32_t(p->AllocID));
				return true;
			}
			else if (BINFIBO != p->CheckPost)
			{
				error_printf("Memory was overwritten after the reference metadata.");
				error_printf("AllocID: %u", uint32_t(p->AllocID));
				return true;
			}
			if (BINFIBO != p->Globals->CheckPre)
			{
				error_printf("Memory was overwritten before the globals section.");
				error_printf("AllocID: %u", uint32_t(p->AllocID));
				return true;
			}
			else if (BINFIBO != p->Globals->CheckPost)
			{
				error_printf("Memory was overwritten after the globals section.");
				error_printf("AllocID: %u", uint32_t(p->AllocID));
				return true;
			}
			return false;
		}
#endif
		void _printRefCountZero()
		{
			errmsg_refcountnull();
		};

	};

}


#endif // __GCORE_INSTANCE_MANAGER_COMMON_H

#include "GCore_constants.h"
#include "GCore_macros.h"
#include "GCore_printf.h"
#include <stdio.h>
#include <atomic>
#if defined(__linux__) || defined(ANDROID)
#define _CrtDbgBreak() do {} while(0)
#elif defined(WIN32) || defined(_WIN32) 
#include <crtdbg.h>
#endif

#ifndef _GBASE_PTR_H
#define _GBASE_PTR_H

namespace god
{
	template <typename _TBase> class gbase_ptr
	{
		typedef gcore_ref<_TBase> *_TRef;
	protected:
		//std::atomic<_T>		m_CoreInstance;

		_TRef					m_CoreInstance;
		static _TRef			INVALID;
	protected:
		//virtual void				_set(const _TRef& CoreInstance) = 0;
	public:
		gbase_ptr(void)
			:m_CoreInstance(0) {};

		gbase_ptr(const gbase_ptr<_TBase>& other)
		{
			this->m_CoreInstance = gacquire(other.m_CoreInstance);
		};
		virtual ~gbase_ptr(void)
		{
			grelease(&this->m_CoreInstance);
		};	// Warning! This class doesn't release the pointer!

		// methods -------------------------------------------------------------------------------
		//virtual _T					acquire(void) const = 0;
		virtual void				create(void)
		{
			this->_create();
		};
		virtual void				create(const _TBase& other)
		{
			this->_create(other);
		};
		virtual void				free(void)
		{
			_set(0);
		};
		virtual bool				valid(void) const
		{
			return 0 != m_CoreInstance;
		};
		virtual const _TRef			get_pointer(void) const
		{
			return m_CoreInstance;
		};
		virtual bool				am_I_owning(void) const
		{
			return m_CoreInstance == 0 || m_CoreInstance->__nRefCount == 1;
		};
		virtual _TRef				acquire(void) const
		{
			return gacquire(this->m_CoreInstance);
		};
		virtual void				acquire(const _TRef& CoreInstance)
		{
			if( CoreInstance != m_CoreInstance )
				_set(gacquire(CoreInstance));
		};
		// operators -------------------------------------------------------------------------------
		virtual gbase_ptr&			operator =(_TRef CoreInstance)
		{
			if (CoreInstance == this->m_CoreInstance)
			{
				grelease(&CoreInstance);
				return *this;
			}
			_set(CoreInstance);
			return *this;
		};
		virtual gbase_ptr&			operator =(const gbase_ptr<_TBase>& other)
		{
			if (other.m_CoreInstance == m_CoreInstance)
				return *this;
			_set(other.acquire());
			return *this;
		};
		virtual bool				operator==(const gbase_ptr<_TBase>& other) const
		{
			return m_CoreInstance == other.m_CoreInstance;
		};
		virtual bool				operator==(const _TRef& other) const
		{
			return m_CoreInstance == other;
		};
		virtual bool				operator!=(const gbase_ptr<_TBase>& other) const
		{
			return m_CoreInstance != other.m_CoreInstance;
		};
		virtual bool				operator!=(const _TRef& other) const
		{
			return m_CoreInstance != other;
		};
		virtual bool				operator!(void) const
		{
			return 0 == m_CoreInstance;
		};
		virtual _TBase*				operator->(void)
		{
			if (0 == this->m_CoreInstance)
				this->_create();
			return gget(this->m_CoreInstance);//->Data;
		};
		virtual const _TBase*		operator->(void) const
		{
			return gget(this->m_CoreInstance);
		};
		virtual _TBase*				get_address(void)
		{
			return this->m_CoreInstance ? this->m_CoreInstance->Instance : 0;
		};
		virtual const _TBase*		get_address(void) const
		{
			return this->m_CoreInstance ? this->m_CoreInstance->Instance : 0;
		};
		virtual uint32_t			get_size(void) const
		{
			return this->m_CoreInstance ? this->m_CoreInstance->__kDataSize : 0;
		};
	protected:
		virtual void				_create(void)
		{
			gcreate(&this->m_CoreInstance);
		};
		virtual void				_create(const _TBase& other)
		{
			gcreate(&this->m_CoreInstance, other);
		};
		virtual void				_set(const _TRef& CoreInstance)
		{
			_TRef old = this->m_CoreInstance;
			this->m_CoreInstance = CoreInstance;
			//GWINTERLOCKED_EXCHANGE(&this->m_CoreInstance, CoreInstance);
			grelease(&old);
		}
	};
}// namespace

#endif // __GBASE_PTR_H
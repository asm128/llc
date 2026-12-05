#include "GCore_constants.h"
#include "GCore_macros.h"
#include "GCore_printf.h"
#include <stdio.h>
#if defined(__linux__) || defined(ANDROID)
#define _CrtDbgBreak() do {} while(0)
#elif defined(WIN32) || defined(_WIN32) 
#include <crtdbg.h>
#endif

#ifndef _GINTERFACE_PTR_H
#define _GINTERFACE_PTR_H

namespace god
{
	template <typename _T> class gbase_ptr_old
	{
	protected:
		_T				m_CoreInstance;
		static _T		INVALID;
	protected:
		virtual void				_set(const _T& CoreInstance) = 0;
	public:
		gbase_ptr_old(void)
			:m_CoreInstance(0) {};
		virtual ~gbase_ptr_old(void)
		{};	// Warning! This class doesn't release the pointer!

			// methods -------------------------------------------------------------------------------
		virtual _T					acquire(void) const = 0;
		virtual void				free(void)
		{
			_set(0);
		};
		virtual bool				valid(void) const
		{
			return 0 != m_CoreInstance;
		};
		virtual const _T			get_pointer(void) const
		{
			return m_CoreInstance;
		};
		virtual bool				am_I_owning(void) const
		{
			return m_CoreInstance == 0 || m_CoreInstance->__nRefCount == 1;
		};
		// operators -------------------------------------------------------------------------------
		virtual gbase_ptr_old&			operator =(const gbase_ptr_old<_T>& other)
		{
			if (other.m_CoreInstance == m_CoreInstance)
				return *this;
			_set(other.acquire());
			return *this;
		};
		virtual bool				operator==(const gbase_ptr_old<_T>& other) const
		{
			return m_CoreInstance == other.m_CoreInstance;
		};
		virtual bool				operator==(const _T& other) const
		{
			return m_CoreInstance == other;
		};
		virtual bool				operator!=(const gbase_ptr_old<_T>& other) const
		{
			return m_CoreInstance != other.m_CoreInstance;
		};
		virtual bool				operator!=(const _T& other) const
		{
			return m_CoreInstance != other;
		};
		virtual bool				operator!(void) const
		{
			return 0 == m_CoreInstance;
		};
	};

	template <typename _T> class ginterface_ptr_safe_old : public gbase_ptr_old<_T>
	{
	public:
		ginterface_ptr_safe_old(void) {};
		ginterface_ptr_safe_old(const ginterface_ptr_safe_old<_T>& other)
		{
			this->m_CoreInstance = gacquireInterface(other.m_CoreInstance);
		};
		virtual ~ginterface_ptr_safe_old(void)
		{
			greleaseInterface(&this->m_CoreInstance);
		};
		virtual ginterface_ptr_safe_old&			operator =(_T CoreInstance)
		{
			if (CoreInstance == this->m_CoreInstance)
			{
				greleaseInterface(&CoreInstance);
				return *this;
			}
			_set(CoreInstance);
			return *this;
		};
		virtual ginterface_ptr_safe_old&			operator =(const ginterface_ptr_safe_old<_T>& other)
		{
			if (other.m_CoreInstance == this->m_CoreInstance)
				return *this;

			_set(other.acquire());
			return *this;
		};
		virtual _T					acquire(void) const
		{
			return gacquireInterface(this->m_CoreInstance);
		};
		virtual void				acquire(const _T& CoreInstance)
		{
			_set(gacquireInterface(CoreInstance));
		};
	protected:
		virtual void				_set(const _T& CoreInstance)
		{
			_T old = this->m_CoreInstance;
			this->m_CoreInstance = CoreInstance;
			//GWINTERLOCKED_EXCHANGE(&this->m_CoreInstance, CoreInstance);
			greleaseInterface(&old);
		}
	}; // ginterface_ptr_safe


	// ------------------------------------------------------------ gpod_ptr ------------------------------------------------------------  
#define GHPTR(TOKEN)			god::ginterface_ptr_old<GOSH(TOKEN)>
#define GHP(NameSpace, TOKEN)	god::ginterface_ptr_old<NameSpace::GOSH(TOKEN)>
	template <typename _T> class ginterface_ptr_old : public ginterface_ptr_safe_old<_T>
	{
	public:
		ginterface_ptr_old( void )
		{};
		ginterface_ptr_old( const ginterface_ptr_old<_T>& other )
			:ginterface_ptr_safe_old<_T>::ginterface_ptr_safe_old(other){};
		ginterface_ptr_old( _T CoreInstance )
		{
			this->m_CoreInstance = CoreInstance;
		};
		virtual ~ginterface_ptr_old( void )
		{};
		virtual _T*						operator &( void )
		{
			return &this->m_CoreInstance;
		};
		virtual const _T*				operator &( void ) const
		{
			return &this->m_CoreInstance;
		};
		virtual operator				_T&( void )
		{
			return this->m_CoreInstance;
		};
		virtual operator				const _T&( void ) const
		{
			return this->m_CoreInstance;
		};
		virtual ginterface_ptr_old&			operator =( const ginterface_ptr_old<_T>& other )
		{
			if( other.m_CoreInstance == this->m_CoreInstance )
				return *this;
			this->_set( other.acquire() );
			return *this;
		};
		virtual ginterface_ptr_old&			operator =( _T CoreInstance )
		{
			ginterface_ptr_safe_old<_T>::operator=(CoreInstance);
			return *this;
		};
		virtual const _T&				operator->( void ) const
		{
			// let's fail on reading uninitialized values
			return this->m_CoreInstance;
		};
	}; // ginterface_ptr


};

#endif // _GINTERFACE_PTR_H
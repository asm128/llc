#include "gbase_ptr.h"
#include <string.h>

#ifndef __GOBJ_PTR_H
#define __GOBJ_PTR_H

namespace god
{
	// ------------------------------------------------------------ gobj_ptr ------------------------------------------------------------  
//#define GRPTR(Token)			god::gobj_ptr<Token>
#define GRP(NameSpace, Token)	god::gobj_ptr<NameSpace::Token>
	template <typename _TBase> class gobj_ptr : public gbase_ptr<_TBase>
	{
		typedef gcore_ref<_TBase> *_TRef;
	public:
		gobj_ptr(void)
		{};
		gobj_ptr(const gbase_ptr<_TBase>& other)
			:gbase_ptr<_TBase>::gbase_ptr(other) {};
		gobj_ptr(const int initData)
		{};

		gobj_ptr(const _TBase* initData)
		{
			if (initData)
				gcreate(&this->m_CoreInstance, *initData);
		};
		gobj_ptr(const _TBase& initData)
		{
			gcreate(&this->m_CoreInstance, initData);
		};
		gobj_ptr(_TRef CoreInstance)
		{
			this->m_CoreInstance = CoreInstance;
		};
		virtual ~gobj_ptr(void)
		{};
		virtual _TRef*						operator &(void)
		{
			return &this->m_CoreInstance;
		};
		virtual const _TRef*				operator &(void) const
		{
			return &this->m_CoreInstance;
		};
		virtual operator _TRef&(void)
		{
			return this->m_CoreInstance;
		};
		virtual operator				const _TRef&(void) const
		{
			return this->m_CoreInstance;
		};
		virtual gobj_ptr&				operator =(const gbase_ptr<_TBase>& other)
		{
			gbase_ptr<_TBase>::operator=(other);
			return *this;
		};

		virtual gobj_ptr&				operator =(_TRef CoreInstance)
		{
			gbase_ptr<_TBase>::operator=(CoreInstance);
			return *this;
		};

	}; // gobj_ptr

	   // ------------------------------------------------------------ gpodx_ptr ------------------------------------------------------------  
//#define GENIUSR(Token) gpodx_ptr<Token>
	template<typename _TBase> class gobjx_ptr : public gobj_ptr<_TBase>
	{
		typedef gcore_ref<_TBase> *_TRef;
	public:
		gobjx_ptr(void)
			:onCreate(0), onUpdate(0), onFree(0)
		{};
		gobjx_ptr(const gbase_ptr<_TBase>& other)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			this->m_CoreInstance = gacquire(other.m_CoreInstance);
		};
		gobjx_ptr(const gobjx_ptr<_TBase>& other)
			:onCreate(other.onCreate), onUpdate(other.onUpdate), onFree(other.onFree)
		{
			this->m_CoreInstance = gacquire(other.m_CoreInstance);
		};
		gobjx_ptr(_TRef CoreInstance)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			this->m_CoreInstance = CoreInstance;
		};
		gobjx_ptr(const _TBase* initData)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			if (initData)
				gcreate(&this->m_CoreInstance, *initData);
		};
		gobjx_ptr(const _TBase& initData)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			gcreate(&this->m_CoreInstance, initData);
		};

		gobjx_ptr(void(*_onCreate)(_TBase *), void(*_onUpdate)(_TBase *), void(*_onFree)(_TBase *), _TRef other = 0)
			:onCreate(_onCreate), onUpdate(_onUpdate), onFree(_onFree)
		{
			this->m_CoreInstance = other;
		};
		gobjx_ptr(void(*_onCreate)(_TBase *), void(*_onUpdate)(_TBase *), void(*_onFree)(_TBase *), const god::gobj_ptr<_TBase>& other)
			:onCreate(_onCreate), onUpdate(_onUpdate), onFree(_onFree)
		{
			this->m_CoreInstance = gacquire(other);
		};
		virtual ~gobjx_ptr(void)
		{
			if (this->valid() && onFree)
				(*onFree)(gget(this->m_CoreInstance));
			if (m_History)
				free_history();
		};
		// operators ------------------------------------------------------------------------------------
		virtual gobjx_ptr&				operator =(const gbase_ptr<_TBase>& other)
		{
			if (other == this->m_CoreInstance
				&& other == m_History)
				return *this;
			_set(other.acquire());
			if (this->valid() && onUpdate)
				onUpdate(gget(this->m_CoreInstance));
			return *this;
		};
		virtual gobjx_ptr&				operator =(const gobjx_ptr<_TBase>& other)
		{ // we don't copy the handlers!
			return operator=((const gbase_ptr<_TBase>&) other);
		};
		virtual gobjx_ptr&				operator =(_TRef CoreInstance)
		{
			if (CoreInstance == this->m_CoreInstance
				&& CoreInstance == m_History)
			{
				gobjx_ptr<_TBase>(0, 0, onFree, CoreInstance);	// Catch the reference.
				return *this;
			}
			_set(CoreInstance);
			if (this->valid() && onUpdate)
				(*onUpdate)(gget(this->m_CoreInstance));
			return *this;
		};
		// methods ---------------------------------------------------------------------------------------
		virtual void					onCreateHandler(void(*Handler)(_TBase*))
		{
			onCreate = Handler;
		};
		virtual void					onUpdateHandler(void(*Handler)(_TBase*))
		{
			onUpdate = Handler;
		};
		virtual void					onFreeHandler(void(*Handler)(_TBase*))
		{
			onFree = Handler;
		};
		virtual void					free(void)
		{
			if (this->valid() && onFree)
				(*onFree)(gget(this->m_CoreInstance));
			_set(0);
		};
		virtual bool					am_I_owning(void) const
		{
			return gobj_ptr<_TBase>::am_I_owning()
				|| (this->m_CoreInstance->__nRefCount == 2 && m_History == this->m_CoreInstance);
		};
		virtual const gobj_ptr<_TBase>&	get_history(void) const
		{
			return m_History;
		};
		virtual void					roll_back(void)
		{	// Swap the pointers.
			_T oldInstance = this->m_CoreInstance;
			this->m_CoreInstance = m_History.acquire();
			m_History = oldInstance; // catch the reference
			if (this->valid() && onUpdate)
				(*onUpdate)(gget(this->m_CoreInstance));
		};
		virtual void					free_history(void)
		{
			gobjx_ptr<_TBase> old(0, 0, onFree, m_History);	// call destroy handlers for history contents and release the instance.
			m_History.free();
		};
	protected:
		virtual void					_create(void)
		{
			_T newInstance = 0;
			gcreate(&newInstance);
			_set(newInstance);
			if (this->valid() && onCreate)
				(*onCreate)(gget(this->m_CoreInstance));
		};
		virtual	void					_set(const _TRef& CoreInstance)
		{
			gobjx_ptr<_TBase> old(0, 0, onFree, m_History);	// call destroy handlers for history contents and release the instance.
			m_History = this->m_CoreInstance;
			this->m_CoreInstance = CoreInstance;
		}
		gobjx_ptr(void(*_onCreate)(_TBase *), void(*_onUpdate)(_TBase *), void(*_onFree)(_TBase *), god::gbase_ptr<_TBase>& other)
			:onCreate(_onCreate), onUpdate(_onUpdate), onFree(_onFree)
		{
			this->m_CoreInstance = gacquire(other);
		};

	private:
		gobj_ptr<_TBase>		m_History;	// history doesn't call update handlers.
		void(*onCreate)		(_TBase* instance);
		void(*onUpdate)		(_TBase* instance);
		void(*onFree)		(_TBase* instance);
	};


} // namespace

#endif // __GCORE_PTR

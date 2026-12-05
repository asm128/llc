#include "gbase_ptr.h"
#include <string.h>

#ifndef __GPOD_PTR_H
#define __GPOD_PTR_H

namespace god
{
	// ------------------------------------------------------------ gpod_ptr ------------------------------------------------------------  
//#define GRPTR(Token)			god::gpod_ptr<Token>
#define GRO(NameSpace, Token)	god::gpod_ptr<NameSpace::Token>
	template <typename _TBase> class gpod_ptr : public gbase_ptr<_TBase>
	{
		typedef gcore_ref<_TBase> *_TRef;
	public:
		gpod_ptr(void)
		{};
		gpod_ptr(const gbase_ptr<_TBase>& other)
			:gbase_ptr<_TBase>::gbase_ptr(other) {};
		gpod_ptr(const int initData)
		{};

		gpod_ptr(const _TBase* initData)
		{
			if (initData)
				gcreate(&this->m_CoreInstance, *initData);
		};
		gpod_ptr(const _TBase& initData)
		{
			gcreate(&this->m_CoreInstance, initData);
		};
		gpod_ptr(_TRef CoreInstance)
		{
			this->m_CoreInstance = CoreInstance;
		};
		virtual ~gpod_ptr(void)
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
		virtual gpod_ptr&				operator =(const gbase_ptr<_TBase>& other)
		{
			gbase_ptr<_TBase>::operator=(other);
			return *this;
		};

		virtual gpod_ptr&				operator =(const gpod_ptr<_TBase>& other)
		{
			if (other.m_CoreInstance == this->m_CoreInstance)
				return *this;
			this->_set(other.acquire());
			return *this;
		};
		virtual gpod_ptr&				operator =(_TRef CoreInstance)
		{
			gbase_ptr<_TBase>::operator=(CoreInstance);
			return *this;
		};
		// Clone in-place
		virtual void					unbind()
		{
			gclone(&m_CoreInstance, m_CoreInstance);
		};
		// For cloning in-place, use unbind()
		virtual void					clone(gpod_ptr<_TBase>& target) const
		{
			_TRef newInstance = 0;
			gclone(&newInstance, this->get_pointer());

			target = newInstance;

		};
		virtual int32_t					compare_data(_TRef other) const
		{
			return gcompare(other, this->m_CoreInstance);
		};
		virtual error_t					serialize(FILE* out_fp) const
		{
			return fileSerializeData(&this->m_CoreInstance, 1, out_fp) != 1;
		};
		virtual error_t					deserialize(FILE* in_fp)
		{
			return fileDeserializeData(&this->m_CoreInstance, 1, in_fp) != 1;
		};
		virtual error_t					serialize(void* out_fp, uint32_t* out_nReadBytes) const
		{
			if (0 == out_fp)
				return -1;
			uint32_t nReadBytes = memSerializeData(&this->m_CoreInstance, 1, out_fp);
			if (out_nReadBytes)
				*out_nReadBytes += nReadBytes;
			return 0;
		};
		virtual error_t					deserialize(const void* in_fp, uint32_t* out_nReadBytes)
		{
			if (0 == in_fp)
				return -1;
			uint32_t nReadBytes = memDeserializeData(&this->m_CoreInstance, 1, in_fp);
			if (out_nReadBytes)
				*out_nReadBytes += nReadBytes;
			return 0;
		};
		virtual error_t					write(FILE* out_fp, const _TBase* DefaultData = 0) const
		{
			return fileWriteData(&this->m_CoreInstance, 1, out_fp, DefaultData) != 1;
		};
		virtual error_t					read(FILE* in_fp)
		{
			return fileReadData(&this->m_CoreInstance, 1, in_fp) != 1;
		};
		virtual error_t					write(void* out_fp, uint32_t* out_nReadBytes, const _TBase* DefaultData = 0) const
		{
			if (0 == out_fp)
				return -1;
			uint32_t nReadBytes = memWriteData(&this->m_CoreInstance, 1, out_fp, DefaultData);
			if (out_nReadBytes)
				*out_nReadBytes += nReadBytes;
			return 0;
		};
		virtual error_t					read(const void* in_fp, uint32_t* out_nReadBytes)
		{
			if (0 == in_fp)
				return -1;
			uint32_t nReadBytes = memReadData(&this->m_CoreInstance, 1, in_fp);
			if (out_nReadBytes)
				*out_nReadBytes += nReadBytes;
			return 0;
		};
	}; // gpod_ptr

	   // ------------------------------------------------------------ gpodx_ptr ------------------------------------------------------------  
//#define GENIUSR(Token) gpodx_ptr<Token>
	template<typename _TBase> class gpodx_ptr : public gpod_ptr<_TBase>
	{
		typedef gcore_ref<_TBase> *_TRef;
	public:
		gpodx_ptr(void)
			:onCreate(0), onUpdate(0), onFree(0)
		{};
		gpodx_ptr(const gbase_ptr<_TBase>& other)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			this->m_CoreInstance = gacquire(other.m_CoreInstance);
		};
		gpodx_ptr(const gpodx_ptr<_TBase>& other)
			:onCreate(other.onCreate), onUpdate(other.onUpdate), onFree(other.onFree)
		{
			this->m_CoreInstance = gacquire(other.m_CoreInstance);
		};
		gpodx_ptr(_TRef CoreInstance)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			this->m_CoreInstance = CoreInstance;
		};
		gpodx_ptr(const _TBase* initData)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			if (initData)
				gcreate(&this->m_CoreInstance, *initData);
		};
		gpodx_ptr(const _TBase& initData)
			:onCreate(0), onUpdate(0), onFree(0)
		{
			gcreate(&this->m_CoreInstance, initData);
		};
		gpodx_ptr(void(*_onCreate)(_TBase *), void(*_onUpdate)(_TBase *), void(*_onFree)(_TBase *), _TRef other = 0)
			:onCreate(_onCreate), onUpdate(_onUpdate), onFree(_onFree)
		{
			this->m_CoreInstance = other;
		};
		gpodx_ptr(void(*_onCreate)(_TBase *), void(*_onUpdate)(_TBase *), void(*_onFree)(_TBase *), const god::gpod_ptr<_TBase>& other)
			:onCreate(_onCreate), onUpdate(_onUpdate), onFree(_onFree)
		{
			this->m_CoreInstance = gacquire(other);
		};
		virtual ~gpodx_ptr(void)
		{
			if (this->valid() && onFree)
				(*onFree)(gget(this->m_CoreInstance));
			if (m_History)
				free_history();
		};
		// operators ------------------------------------------------------------------------------------
		virtual gpodx_ptr&				operator =(const gbase_ptr<_TBase>& other)
		{
			if (other == this->m_CoreInstance
				&& other == m_History)
				return *this;
			_set(other.acquire());
			if (this->valid() && onUpdate)
				onUpdate(gget(this->m_CoreInstance));
			return *this;
		};
		virtual gpodx_ptr&				operator =(const gpodx_ptr<_TBase>& other)
		{ // we don't copy the handlers!
			return operator=((const gbase_ptr<_TBase>&) other);
		};
		virtual gpodx_ptr&				operator =(_TRef CoreInstance)
		{
			if (CoreInstance == this->m_CoreInstance
				&& CoreInstance == m_History)
			{
				gpodx_ptr<_TBase>(0, 0, onFree, CoreInstance);	// Catch the reference.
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
			return gpod_ptr<_TBase>::am_I_owning()
				|| (this->m_CoreInstance->__nRefCount == 2 && m_History == this->m_CoreInstance);
		};
		virtual const gpod_ptr<_TBase>&	get_history(void) const
		{
			return m_History;
		};
		virtual void					roll_back(void)
		{	// Swap the pointers.
			_TRef oldInstance = this->m_CoreInstance;
			this->m_CoreInstance = m_History.acquire();
			m_History = oldInstance; // catch the reference
			if (this->valid() && onUpdate)
				(*onUpdate)(gget(this->m_CoreInstance));
		};
		virtual void					free_history(void)
		{
			gpodx_ptr<_TBase> old(0, 0, onFree, m_History);	// call destroy handlers for history contents and release the instance.
			m_History.free();
		};
	protected:
		virtual void					_create(void)
		{
			_TRef newInstance = 0;
			gcreate(&newInstance);
			_set(newInstance);
			if (this->valid() && onCreate)
				(*onCreate)(gget(this->m_CoreInstance));
		};
		virtual	void					_set(const _TRef& CoreInstance)
		{
			gpodx_ptr<_TBase> old(0, 0, onFree, m_History);	// call destroy handlers for history contents and release the instance.
			m_History = this->m_CoreInstance;
			this->m_CoreInstance = CoreInstance;
		}
		gpodx_ptr(void(*_onCreate)(_TBase *), void(*_onUpdate)(_TBase *), void(*_onFree)(_TBase *), const god::gbase_ptr<_TBase>& other)
			:onCreate(_onCreate), onUpdate(_onUpdate), onFree(_onFree)
		{
			this->m_CoreInstance = gacquire(other);
		};

	private:
		gpod_ptr<_TBase>		m_History;	// history doesn't call update handlers.
		void(*onCreate)		(_TBase* instance);
		void(*onUpdate)		(_TBase* instance);
		void(*onFree)		(_TBase* instance);
	};


} // namespace

#endif // __GPOD_PTR

#include "llc_ref_pool.h"

#ifndef LLC_REF_POOL_QUICK_H
#define LLC_REF_POOL_QUICK_H

namespace llc {
    // NWOL manager's quick allocation stack layered over the GODS page tables.
    // A full quick stack is returned to the owning pages before another release.
    template<typename T, u2_t PageSize = get_page_size<T>()>
    class ref_pool_quick : public ref_pool<T, PageSize> {
        using base = ref_pool<T, PageSize>;

    public:
        using reference = typename base::reference;

    private:
        reference * QuickAllocActual[PageSize] = {};
        u2_t QuickAllocCount = {};

    public:
        template<typename... Args>
        reference * create(Args &&... args) {
            reference * result = nullptr;
            {
                lock_guard<mutex> guard{this->Lock};
                if(QuickAllocCount) {
                    result = QuickAllocActual[--QuickAllocCount];
                    result->References = 1;
                }
            }
            if(!result)
                result = base::allocate();
            return base::construct(result, std::forward<Args>(args)...);
        }

        void release(reference * & current) {
            reference * old = base::release_unrecycled(current);
            if(!old)
                return;
            lock_guard<mutex> guard{this->Lock};
            if(QuickAllocCount == PageSize) {
                for(u2_t i = 0; i < QuickAllocCount; ++i)
                    base::recycle_unlocked(QuickAllocActual[i]);
                QuickAllocCount = 0;
            }
            QuickAllocActual[QuickAllocCount++] = old;
        }

        u2_t quick_count() const noexcept { return QuickAllocCount; }
    };
}

#endif

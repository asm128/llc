#include "llc_array_pod.h"
#include "llc_mutex.h"
#include "llc_ref.h"

#include <new>
#include <utility>

#ifndef LLC_REF_POOL_H
#define LLC_REF_POOL_H

namespace llc {
    // Template form of the GODS page manager: each page owns an object table,
    // a reference table, and a LIFO table of released reference slots.
    template<typename T, u2_t PageSize = get_page_size<T>()>
    class ref_pool {
        static_assert(PageSize > 0);

    public:
        struct page;
        struct reference {
            T * Instance = {};
            refcount_vl References = {};
            page * Owner = {};
            u2_t Column = {};
        };

        struct page {
            struct instance_entry {
                alignas(T) u0_t Storage[sizeof(T)] = {};
            };
            instance_entry Instances[PageSize] = {};
            reference References[PageSize] = {};
            reference * Unused[PageSize] = {};
            u2_t Used = {};
            u2_t UnusedCount = {};
        };

    protected:
        array_pod<page *> Pages = {};
        mutex Lock = {};
        u2_t LastPageUsed = {};
        bool HasLastPage = {};
        u2_t Live = {};

        reference * from_page(page & selected) noexcept {
            reference * result = {};
            if(selected.UnusedCount)
                result = selected.Unused[--selected.UnusedCount];
            else if(selected.Used < PageSize) {
                const u2_t column = selected.Used++;
                result = &selected.References[column];
                result->Instance = reinterpret_cast<T *>(selected.Instances[column].Storage);
                result->Owner = &selected;
                result->Column = column;
            }
            if(result)
                result->References = 1;
            return result;
        }

    protected:
        reference * allocate() {
            lock_guard<mutex> guard{Lock};
            if(HasLastPage)
                if(reference * result = from_page(*Pages[LastPageUsed]))
                    return result;
            for(u2_t i = Pages.size(); i; --i)
                if(reference * result = from_page(*Pages[i - 1])) {
                    LastPageUsed = i - 1;
                    HasLastPage = true;
                    return result;
                }
            page * added = new(std::nothrow) page{};
            if(!added)
                return nullptr;
            if(Pages.push_back(added) < 0) {
                delete added;
                return nullptr;
            }
            LastPageUsed = Pages.size() - 1;
            HasLastPage = true;
            return from_page(*added);
        }

        void recycle_unlocked(reference * old) {
            page & owner = *old->Owner;
            owner.Unused[owner.UnusedCount++] = old;
            for(u2_t i = 0; i < Pages.size(); ++i)
                if(Pages[i] == &owner) {
                    LastPageUsed = i;
                    HasLastPage = true;
                    break;
                }
        }

        reference * release_unrecycled(reference * & current) {
            reference * old = current;
            current = nullptr;
            if(!old)
                return nullptr;
            {
                lock_guard<mutex> guard{Lock};
                if(--old->References)
                    return nullptr;
            }
            old->Instance->~T();
            {
                lock_guard<mutex> guard{Lock};
                --Live;
            }
            return old;
        }

        template<typename... Args>
        reference * construct(reference * result, Args &&... args) {
            if(!result)
                return nullptr;
#if defined(_CPPUNWIND) || defined(__EXCEPTIONS)
            try {
#endif
                new(result->Instance) T(std::forward<Args>(args)...);
#if defined(_CPPUNWIND) || defined(__EXCEPTIONS)
            }
            catch(...) {
                lock_guard<mutex> guard{Lock};
                result->References = 0;
                recycle_unlocked(result);
                throw;
            }
#endif
            lock_guard<mutex> guard{Lock};
            ++Live;
            return result;
        }

    public:
        ref_pool() = default;
        ref_pool(const ref_pool &) = delete;
        ref_pool & operator=(const ref_pool &) = delete;

        ~ref_pool() {
            for(u2_t i = 0; i < Pages.size(); ++i) {
                page * owned = Pages[i];
                for(u2_t j = 0; j < owned->Used; ++j)
                    if(owned->References[j].References)
                        owned->References[j].Instance->~T();
                delete owned;
            }
        }

        template<typename... Args>
        reference * create(Args &&... args) {
            return construct(allocate(), std::forward<Args>(args)...);
        }

        reference * acquire(reference * current) {
            if(current) {
                lock_guard<mutex> guard{Lock};
                ++current->References;
            }
            return current;
        }

        void release(reference * & current) {
            reference * old = release_unrecycled(current);
            if(old) {
                lock_guard<mutex> guard{Lock};
                recycle_unlocked(old);
            }
        }

        u2_t page_count() const noexcept { return Pages.size(); }
        u2_t live_count() const noexcept { return Live; }
        static constexpr u2_t page_size() noexcept { return PageSize; }
    };
}

#endif

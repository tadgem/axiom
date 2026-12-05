#pragma once
#include "Debug.hpp"
#undef MI_DEBUG
#include "mimalloc.h"

#define AXM_OVERRIDE_GLOBAL_NEW(ENABLE_MEMORY_TRACING, ENABLE_ASSERTIONS)                                              \
                                                                                                                       \
	void* operator new(std::size_t count)                                                                              \
	{                                                                                                                  \
		if (ENABLE_MEMORY_TRACING)                                                                                     \
		{                                                                                                              \
			AXM_STACK_TRACE();                                                                                         \
		}                                                                                                              \
		if (ENABLE_ASSERTIONS)                                                                                         \
		{                                                                                                              \
			AXM_ASSERT_NOT_REACHED();                                                                                  \
		}                                                                                                              \
		return mi_malloc(count);                                                                                       \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new(std::size_t count, const std::nothrow_t& tag) noexcept                                          \
	{                                                                                                                  \
		if (ENABLE_MEMORY_TRACING)                                                                                     \
		{                                                                                                              \
			AXM_STACK_TRACE();                                                                                         \
		}                                                                                                              \
		if (ENABLE_ASSERTIONS)                                                                                         \
		{                                                                                                              \
			AXM_ASSERT_NOT_REACHED();                                                                                  \
		}                                                                                                              \
		return mi_malloc(count);                                                                                       \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new[](std::size_t count)                                                                            \
	{                                                                                                                  \
		return operator new(count);                                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new[](std::size_t count, const std::nothrow_t& tag) noexcept                                        \
	{                                                                                                                  \
		return operator new(count, tag);                                                                               \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new(std::size_t count, std::align_val_t al)                                                         \
	{                                                                                                                  \
		if (ENABLE_MEMORY_TRACING)                                                                                     \
		{                                                                                                              \
			AXM_STACK_TRACE();                                                                                         \
		}                                                                                                              \
		if (ENABLE_ASSERTIONS)                                                                                         \
		{                                                                                                              \
			AXM_ASSERT_NOT_REACHED();                                                                                  \
		}                                                                                                              \
		return mi_malloc_aligned(count, static_cast<size_t>(al));                                                      \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new(std::size_t count, std::align_val_t al, const std::nothrow_t& tag) noexcept                     \
	{                                                                                                                  \
		if (ENABLE_MEMORY_TRACING)                                                                                     \
		{                                                                                                              \
			AXM_STACK_TRACE();                                                                                         \
		}                                                                                                              \
		if (ENABLE_ASSERTIONS)                                                                                         \
		{                                                                                                              \
			AXM_ASSERT_NOT_REACHED();                                                                                  \
		}                                                                                                              \
		return mi_malloc_aligned(count, static_cast<size_t>(al));                                                      \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new[](std::size_t count, std::align_val_t al)                                                       \
	{                                                                                                                  \
		return operator new(count, al);                                                                                \
	}                                                                                                                  \
                                                                                                                       \
	void* operator new[](std::size_t count, std::align_val_t al, const std::nothrow_t& tag) noexcept                   \
	{                                                                                                                  \
		return operator new(count, al);                                                                                \
	}                                                                                                                  \
	void operator delete(void* p) noexcept                                                                             \
	{                                                                                                                  \
		mi_free(p);                                                                                                    \
	}                                                                                                                  \
	void operator delete[](void* p) noexcept                                                                           \
	{                                                                                                                  \
		mi_free(p);                                                                                                    \
	}                                                                                                                  \
	void operator delete(void* p, const std::nothrow_t&) noexcept                                                      \
	{                                                                                                                  \
		mi_free(p);                                                                                                    \
	}                                                                                                                  \
	void operator delete[](void* p, const std::nothrow_t&) noexcept                                                    \
	{                                                                                                                  \
		mi_free(p);                                                                                                    \
	}                                                                                                                  \
	void operator delete(void* p, std::size_t n) noexcept                                                              \
	{                                                                                                                  \
		mi_free_size(p, n);                                                                                            \
	}                                                                                                                  \
	void operator delete[](void* p, std::size_t n) noexcept                                                            \
	{                                                                                                                  \
		mi_free_size(p, n);                                                                                            \
	}                                                                                                                  \
	void operator delete(void* p, std::align_val_t al) noexcept                                                        \
	{                                                                                                                  \
		mi_free_aligned(p, static_cast<size_t>(al));                                                                   \
	}                                                                                                                  \
	void operator delete[](void* p, std::align_val_t al) noexcept                                                      \
	{                                                                                                                  \
		mi_free_aligned(p, static_cast<size_t>(al));                                                                   \
	}                                                                                                                  \
	void operator delete(void* p, std::size_t n, std::align_val_t al) noexcept                                         \
	{                                                                                                                  \
		mi_free_size_aligned(p, n, static_cast<size_t>(al));                                                           \
	}                                                                                                                  \
	void operator delete[](void* p, std::size_t n, std::align_val_t al) noexcept                                       \
	{                                                                                                                  \
		mi_free_size_aligned(p, n, static_cast<size_t>(al));                                                           \
	}                                                                                                                  \
	void operator delete(void* p, std::align_val_t al, const std::nothrow_t&) noexcept                                 \
	{                                                                                                                  \
		mi_free_aligned(p, static_cast<size_t>(al));                                                                   \
	}                                                                                                                  \
	void operator delete[](void* p, std::align_val_t al, const std::nothrow_t&) noexcept                               \
	{                                                                                                                  \
		mi_free_aligned(p, static_cast<size_t>(al));                                                                   \
	}

#define AXM_NEW(Type, ...) new (mi_malloc(sizeof(Type))) Type(__VA_ARGS__)
#define AXM_DELETE(Type, Obj)                                                                                          \
	Obj->~Type();                                                                                                      \
	mi_free(Obj)

namespace axm
{
template <class T>
struct STLMimallocAllocator
{
	typedef T value_type;

	STLMimallocAllocator() {}  // default ctor not required by C++ Standard Library

	// A converting copy constructor:
	template <class U>
	STLMimallocAllocator(const STLMimallocAllocator<U>& o)
	{}
	template <class U>
	bool operator==(const STLMimallocAllocator<U>&) const
	{
		return true;
	}
	template <class U>
	bool operator!=(const STLMimallocAllocator<U>&) const
	{
		return false;
	}
	T*   allocate(const size_t n) const { return static_cast<T*>(mi_malloc(sizeof(T) * n)); }
	void deallocate(T* const p, size_t) const { mi_free((void*) p); }
};

template <typename T>
class mimalloc_default_delete
{
public:
	void operator()(T* p) const
	{
		p->~T();
		mi_free((void*) p);
	}
};
}  // namespace axm

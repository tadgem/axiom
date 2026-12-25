#pragma once

#include "Core/Alloc.hpp"
#include "vku/Allocator.h"

namespace axm
{
// Bridges Axiom's mimalloc-backed allocation policy into vku's allocator
// interface so both sides of the engine share one allocation backend.
class MimallocAllocator final : public vku::IAllocator
{
public:
	void* allocate(size_t size) override { return mi_malloc(size); }

	void  deallocate(void* addr) override { mi_free(addr); }
};
}  // namespace axm

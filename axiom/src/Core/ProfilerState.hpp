#pragma once

#include "Core/Profile.hpp"

namespace axm::profiler::detail
{
using ProfilerMap = HashMap<const char*, ProfilerItem>;

ProfilerMap&           Items();
Mutex&                 GetMutex();
DynArray<const char*>& SortedLabels();
bool&                  SortDirty();
}  // namespace axm::profiler::detail

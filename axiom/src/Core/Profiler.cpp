#include "Core/Profile.hpp"
#include "ProfilerState.hpp"

namespace axm::profiler::detail
{
static ProfilerMap           g_Items = {};
static Mutex                 g_ItemsMutex;
static DynArray<const char*> g_SortedLabels = {};
static bool                  g_SortDirty    = false;

ProfilerMap&                 Items()
{
	return g_Items;
}

Mutex& GetMutex()
{
	return g_ItemsMutex;
}

DynArray<const char*>& SortedLabels()
{
	return g_SortedLabels;
}

bool& SortDirty()
{
	return g_SortDirty;
}
}  // namespace axm::profiler::detail

axm::profiler::ScopedTimer::ScopedTimer(const char* label) : m_Label(label) {}

axm::profiler::ScopedTimer::~ScopedTimer()
{
	auto              duration = m_Timer.ElapsedNanosecondsF();

	auto&             items    = detail::Items();
	ScopedLock<Mutex> lock(detail::GetMutex());
	auto&             item = items[m_Label];
	item.m_ThisFrameDuration += duration;
	item.m_MeanDuration = (item.m_MeanDuration + duration) / 2.0;
	item.m_MinDuration  = item.m_Invocations == 0 ? duration : std::min(item.m_MinDuration, duration);
	item.m_MaxDuration  = std::max(item.m_MaxDuration, duration);
	item.m_Invocations++;
}

#pragma once
#include <source_location>

#include "Core/STL.hpp"
#include "Core/Timer.hpp"

namespace axm
{

class AxiomEngine;
namespace profiler
{

	class ScopedTimer
	{
	public:
		Timer       m_Timer;
		const char* m_Label;

		ScopedTimer(const char* label);
		// ScopedTimer(std::source_location loc = std::source_location::current());
		~ScopedTimer();
	};

	struct ProfilerItem
	{
		f64 m_MeanDuration      = 0.0;
		f64 m_ThisFrameDuration = 0.0;
		f64 m_MinDuration       = 0.0;
		f64 m_MaxDuration       = 0.0;
		i64 m_Invocations       = 0;
	};

	void ProfilerImGuiWindow(const AxiomEngine& e);
}  // namespace profiler
}  // namespace axm
#ifdef _MSC_VER
#define PROFILE_SCOPE() axm::profiler::ScopedTimer __FUNCTION__timer = axm::profiler::ScopedTimer(__FUNCTION__);
#else
#define PROFILE_SCOPE()                                                                                                \
	axm::profiler::ScopedTimer __PRETTY_FUNCTION__timer = axm::profiler::ScopedTimer(__PRETTY_FUNCTION__);
#endif

#define NAMED_SCOPE(name) axm::profiler::ScopedTimer name##timer = axm::profiler::ScopedTimer(#name);

#include "Core/Profile.hpp"

#include "Core/Engine.hpp"
#include "imgui.h"
namespace axm
{
static HashMap<const char*, profiler::ProfilerItem> g_ProfilerItems = {};
static Mutex                                        g_ProfilerItemsMutex;
}  // namespace axm
axm::profiler::ScopedTimer::ScopedTimer(const char* label) : m_Label(label) {}
// axm::profiler::ScopedTimer::ScopedTimer(std::source_location loc) : m_Label(loc.function_name()) { }

axm::profiler::ScopedTimer::~ScopedTimer()
{
	auto duration = m_Timer.ElapsedNanosecondsF();

	g_ProfilerItemsMutex.lock();
	if (!g_ProfilerItems.contains(m_Label))
	{
		g_ProfilerItems[m_Label] = ProfilerItem{};
	}

	g_ProfilerItems[m_Label].m_ThisFrameDuration += duration;
	g_ProfilerItems[m_Label].m_MeanDuration += duration;
	g_ProfilerItems[m_Label].m_MeanDuration /= 2;

	if (g_ProfilerItems[m_Label].m_MinDuration > duration)
	{
		g_ProfilerItems[m_Label].m_MinDuration = duration;
	}

	if (g_ProfilerItems[m_Label].m_MaxDuration < duration)
	{
		g_ProfilerItems[m_Label].m_MaxDuration = duration;
	}
	g_ProfilerItems[m_Label].m_Invocations++;
	g_ProfilerItemsMutex.unlock();
}

static axm::DynArray<const char*> g_ProfilerItemLabelsSorted;
static bool                       g_ProfilerSortDirty = false;

// Helper struct to allow profiler items to be sorted:
struct CompareItemsFromMap
{
	const axm::HashMap<const char*, axm::profiler::ProfilerItem>& Map;
	const ImGuiTableSortSpecs*                                    Specs;

	CompareItemsFromMap(const axm::HashMap<const char*, axm::profiler::ProfilerItem>& map,
	                    const ImGuiTableSortSpecs*                                    specs)
	    : Map(map), Specs(specs)
	{}
	bool operator()(const char* key_a, const char* key_b) const
	{
		using namespace axm;

		if (!Map.contains(key_a) || !Map.contains(key_b))
		{
			return false;
		}

		const profiler::ProfilerItem& a = Map.at(key_a);
		const profiler::ProfilerItem& b = Map.at(key_b);
		for (int n = 0; n < Specs->SpecsCount; n++)
		{
			const ImGuiTableColumnSortSpecs* spec  = &Specs->Specs[n];

			f64                              delta = 0;
			switch (spec->ColumnIndex)
			{
				case 1:  // Current Duration
					delta = (a.m_ThisFrameDuration - b.m_ThisFrameDuration);
					break;
				case 2:  // Mean Duration
					delta = (a.m_MeanDuration - b.m_MeanDuration);
					break;
				case 3:  // Min Duration
					delta = a.m_MinDuration - b.m_MinDuration;
					break;
				case 4:  // Max Duration
					delta = a.m_MaxDuration - b.m_MaxDuration;
					break;
				case 5:  // Invocations
					delta = a.m_Invocations - b.m_Invocations;
					break;
			}
			if (delta != 0)
			{
				if (spec->SortDirection == ImGuiSortDirection_Ascending)
				{
					return delta < 0.0f;
				}
				else
				{
					return delta > 0.0f;
				}
			}
		}
		// Fallback for stable sort
		return a.m_MeanDuration < b.m_MeanDuration;
	}
};

static constexpr int NUM_FRAME_TIME_PROFILER_SAMPLES = 512;

void                 ImGuiFrameTimeStats(f32 frameTime)
{
	static f32 samples[NUM_FRAME_TIME_PROFILER_SAMPLES];
	static int iCurrentSample        = 0;
	static int iNumSamples           = 0;
	static int iSampleOffset         = 0;
	static f32 fMaxFrameTimeValue    = 0;
	static int iMaxFrameSampleRecalc = 0;

	if (iCurrentSample < NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iCurrentSample++;
	}
	else
	{
		iCurrentSample = 0;
	}

	if (iNumSamples < NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iNumSamples++;
	}

	if (iNumSamples == NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iSampleOffset++;
	}

	if (frameTime > fMaxFrameTimeValue)
	{
		fMaxFrameTimeValue    = frameTime;
		iMaxFrameSampleRecalc = iCurrentSample + iSampleOffset;
	}

	if (iMaxFrameSampleRecalc == 0)
	{
		fMaxFrameTimeValue = 0;

		for (int i = 0; i < iNumSamples; ++i)
		{
			if (samples[i] > fMaxFrameTimeValue)
			{
				fMaxFrameTimeValue    = samples[i];
				iMaxFrameSampleRecalc = i + iSampleOffset;
			}
		}
	}

	if (iMaxFrameSampleRecalc > 0)
	{
		iMaxFrameSampleRecalc--;
	}

	samples[iCurrentSample] = frameTime;

	ImGui::PlotHistogram("Frame Time (ms)", &samples[0], iNumSamples, iSampleOffset, 0, 0, fMaxFrameTimeValue);
}

void ImGuiDeltaTimeStats(f32 fps)
{
	static f32 samples[NUM_FRAME_TIME_PROFILER_SAMPLES];
	static int iCurrentSample        = 0;
	static int iNumSamples           = 0;
	static int iSampleOffset         = 0;
	static f32 fMaxDeltaTimeValue    = 0;
	static int iMaxFrameSampleRecalc = 0;

	if (iCurrentSample < NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iCurrentSample++;
	}
	else
	{
		iCurrentSample = 0;
	}

	if (iNumSamples < NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iNumSamples++;
	}

	if (iNumSamples == NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iSampleOffset++;
	}

	if (fps > fMaxDeltaTimeValue)
	{
		fMaxDeltaTimeValue    = fps;
		iMaxFrameSampleRecalc = iCurrentSample + iSampleOffset;
	}

	if (iMaxFrameSampleRecalc == 0)
	{
		fMaxDeltaTimeValue = 0;

		for (int i = 0; i < iNumSamples; ++i)
		{
			if (samples[i] > fMaxDeltaTimeValue)
			{
				fMaxDeltaTimeValue    = samples[i];
				iMaxFrameSampleRecalc = i + iSampleOffset;
			}
		}
	}

	if (iMaxFrameSampleRecalc > 0)
	{
		iMaxFrameSampleRecalc--;
	}

	samples[iCurrentSample] = fps;

	ImGui::PlotLines("Delta Time (ms)", &samples[0], iNumSamples, iSampleOffset, "Frametime (ms)");
}

void ImGuiFramesPerSecondTimeStats(f32 fps)
{
	static f32 samples[NUM_FRAME_TIME_PROFILER_SAMPLES];
	static int iCurrentSample        = 0;
	static int iNumSamples           = 0;
	static int iSampleOffset         = 0;
	static f32 fMaxFpsValue          = 0;
	static int iMaxFrameSampleRecalc = 0;

	if (iCurrentSample < NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iCurrentSample++;
	}
	else
	{
		iCurrentSample = 0;
	}

	if (iNumSamples < NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iNumSamples++;
	}

	if (iNumSamples == NUM_FRAME_TIME_PROFILER_SAMPLES)
	{
		iSampleOffset++;
	}

	if (fps > fMaxFpsValue)
	{
		fMaxFpsValue          = fps;
		iMaxFrameSampleRecalc = iCurrentSample + iSampleOffset;
	}

	if (iMaxFrameSampleRecalc == 0)
	{
		fMaxFpsValue = 0;

		for (int i = 0; i < iNumSamples; ++i)
		{
			if (samples[i] > fMaxFpsValue)
			{
				fMaxFpsValue          = samples[i];
				iMaxFrameSampleRecalc = i + iSampleOffset;
			}
		}
	}

	if (iMaxFrameSampleRecalc > 0)
	{
		iMaxFrameSampleRecalc--;
	}

	samples[iCurrentSample] = fps;

	ImGui::PlotLines("FPS", &samples[0], iNumSamples, iSampleOffset);
}

void ImGuiMemoryStats()
{
	size_t elapsed, user_elapsed, system_elapsed, current_rss, peak_rss, current_committed_bytes, peak_committed_bytes,
	        page_faults;

	mi_process_info(&elapsed,
	                &user_elapsed,
	                &system_elapsed,
	                &current_rss,
	                &peak_rss,
	                &current_committed_bytes,
	                &peak_committed_bytes,
	                &page_faults);

	ImGui::Text("Committed : %llu mb, Peak : %llu mb",
	            current_committed_bytes / MEGABYTES(1),
	            peak_committed_bytes / MEGABYTES(1));
}

void axm::profiler::ProfilerImGuiWindow(const AxiomEngine& e)
{
	constexpr ImGuiTableFlags flags = ImGuiTableFlags_Resizable | ImGuiTableFlags_BordersOuter |
	                                  ImGuiTableFlags_BordersV | ImGuiTableFlags_Reorderable | ImGuiTableFlags_Sortable;

	ScopedLock<Mutex>         lock(g_ProfilerItemsMutex);

	if (g_ProfilerItemLabelsSorted.size() != g_ProfilerItems.size())
	{
		g_ProfilerItemLabelsSorted.clear();
		for (const auto& pair : g_ProfilerItems)
		{
			g_ProfilerItemLabelsSorted.push_back(pair.first);
		}
		// Rebuilt keys are unsorted; the table sort specs are handled once the
		// table is active below.
		g_ProfilerSortDirty = true;
	}

	ImGui::Begin("Axiom Profiler Stats");

	f32 deltaTime       = CAST(e.m_DeltaTime, f32);
	f32 frameTime       = CAST(e.m_FrameTime, f32);
	f32 framesPerSecond = CAST(1000.0f / e.m_FrameTime, f32);

	ImGui::Text("Delta Time : %.2f s, Frame Time : %.2f ms, FPS : %.2f", deltaTime, frameTime, framesPerSecond);

	ImGuiDeltaTimeStats(deltaTime);
	ImGuiFrameTimeStats(frameTime);

	ImGuiMemoryStats();

	if (ImGui::BeginTable("Axiom Profiler Stats", 6, flags))
	{
		ImGui::TableSetupColumn("Label");
		ImGui::TableSetupColumn("Duration (ms)");
		ImGui::TableSetupColumn("Mean Duration (ms)");
		ImGui::TableSetupColumn("Min Duration (ms)");
		ImGui::TableSetupColumn("Max Duration (ms)");
		ImGui::TableSetupColumn("Invocations this frame");

		if (ImGuiTableSortSpecs* sort_specs = ImGui::TableGetSortSpecs())
		{
			if (sort_specs->SpecsDirty || g_ProfilerSortDirty)
			{
				std::sort(g_ProfilerItemLabelsSorted.begin(),
				          g_ProfilerItemLabelsSorted.end(),
				          CompareItemsFromMap(g_ProfilerItems, sort_specs));
				sort_specs->SpecsDirty = false;  // Mark dirty flag as resolved
				g_ProfilerSortDirty    = false;
			}
		}

		ImGui::TableHeadersRow();
		for (const auto& label : g_ProfilerItemLabelsSorted)
		{
			auto& stats = g_ProfilerItems[label];
			ImGui::TableNextColumn();
			ImGui::TextUnformatted(label);
			ImGui::TableNextColumn();
			ImGui::Text("%.4f ms", stats.m_ThisFrameDuration / 1000000.0);
			ImGui::TableNextColumn();
			ImGui::Text("%.4f ms", stats.m_MeanDuration / 1000000.0);
			ImGui::TableNextColumn();
			ImGui::Text("%.4f ms", stats.m_MinDuration / 1000000.0);
			ImGui::TableNextColumn();
			ImGui::Text("%.4f ms", stats.m_MaxDuration / 1000000.0);
			ImGui::TableNextColumn();
			ImGui::Text("%lld", static_cast<long long>(stats.m_Invocations));
			ImGui::TableNextRow();
			stats.m_ThisFrameDuration = 0.0f;
			stats.m_Invocations       = 0;
		}
		ImGui::EndTable();
	}
	ImGui::End();
}

#pragma once
#include <type_traits>

#include "Core/STL.hpp"

namespace axm
{
template <typename StateEnum, typename TriggerEnum>
class FSM
{
	static_assert(std::is_enum<StateEnum>() && std::is_enum<TriggerEnum>());

protected:
	class Trigger
	{
	public:
		StateEnum   m_SrcState;
		StateEnum   m_DstState;
		TriggerEnum m_Trigger;
	};

	class State
	{
	public:
		StateEnum             m_State;
		Function<TriggerEnum> m_Update;
		Function<void>        m_Entry;
		Function<void>        m_Exit;
	};
	StateEnum         p_CurrentState;
	DynArray<State>   p_States;
	DynArray<Trigger> p_Triggers;

	State*            GetState(StateEnum state)
	{
		for (auto& s : p_States)
		{
			if (s.m_State == state)
				return &s;
		}
		return nullptr;
	}

	Trigger* GetTrigger(StateEnum srcState, TriggerEnum trigger)
	{
		for (auto& t : p_Triggers)
		{
			if (t.m_Trigger == trigger && t.m_SrcState == srcState)
				return &t;
		}

		return nullptr;
	}

	void HandleTrigger(State* currentState, TriggerEnum triggerEnum)
	{
		Trigger* t = GetTrigger(currentState->m_State, triggerEnum);
		if (t)
		{
			if (currentState->m_Exit)
			{
				currentState->m_Exit();
			}
			p_CurrentState   = t->m_DstState;
			State* new_state = GetState(p_CurrentState);
			if (!new_state)
			{
				AXM_LOG_ERROR("FSM : Could not find state entry for current state : {}",
				              static_cast<u32>(p_CurrentState));
				return;
			}
			if (new_state->m_Entry)
			{
				new_state->m_Entry();
			}
		}
	}

public:
	FSM(StateEnum startingState) : p_CurrentState(startingState), p_States(), p_Triggers() {}

	void AddState(StateEnum             state,
	              Function<TriggerEnum> update,
	              Function<void>        entry = nullptr,
	              Function<void>        exit  = nullptr)
	{
		for (const auto& s : p_States)
		{
			if (s.m_State == state)
			{
				return;
			}
		}

		p_States.push_back(State{.m_State = state, .m_Update = update, .m_Entry = entry, .m_Exit = exit});
	}

	void AddTrigger(StateEnum srcState, TriggerEnum triggerEnum, StateEnum dstState)
	{
		for (const auto& t : p_Triggers)
		{
			if (t.m_SrcState == srcState && t.m_Trigger == triggerEnum)
			{
				return;
			}
		}
		p_Triggers.push_back(Trigger{
		        .m_SrcState = srcState,
		        .m_DstState = dstState,
		        .m_Trigger  = triggerEnum,
		});
	}

	void Update()
	{
		State* current_state = GetState(p_CurrentState);
		AXM_ASSERT(current_state, "No state object for current state");
		TriggerEnum trigger_enum = current_state->m_Update();
		HandleTrigger(current_state, trigger_enum);
	}

	void ExternalTrigger(TriggerEnum triggerEnum) { HandleTrigger(GetState(p_CurrentState), triggerEnum); }
};
}  // namespace axm

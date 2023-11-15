//=== General Includes ===
#include "stdafx.h"
#include "EFiniteStateMachine.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/ENavGraphPathfinding.h"

using namespace Elite;

FiniteStateMachine::FiniteStateMachine(FSMState* startState, Blackboard* pBlackboard)
    : m_pCurrentState(nullptr),
    m_pBlackboard(pBlackboard)
{
    ChangeState(startState);
}

FiniteStateMachine::~FiniteStateMachine()
{
    SAFE_DELETE(m_pBlackboard);
}

void FiniteStateMachine::AddTransition(FSMState* startState, FSMState* toState, FSMCondition* condition)
{
    auto it = m_Transitions.find(startState);
    if (it == m_Transitions.end())
    {
        m_Transitions[startState] = Transitions();
    }
   
    m_Transitions[startState].push_back(std::make_pair(condition, toState));
}

void FiniteStateMachine::Update(float deltaTime)
{
    // FSM TODO:
    // Get the current state exists in m_Transitions
    auto transitionItr{ m_Transitions.find(m_pCurrentState) };

    // If it exists
    if (transitionItr != m_Transitions.end())
    {
        // Go over all transitions for this state
        for (TransitionStatePair pair : m_Transitions[m_pCurrentState])
        {
            // If the condition is true
            if (pair.first->Evaluate(m_pBlackboard))
            {
                // Change states
                ChangeState(pair.second);
                break;
            }
        }
    }


    // Update the current state if there is one
    if (m_pCurrentState)
    {
        m_pCurrentState->Update(m_pBlackboard, deltaTime);
    }

}

Blackboard* FiniteStateMachine::GetBlackboard() const
{
    return m_pBlackboard;
}

void FiniteStateMachine::ChangeState(FSMState* newState)
{
    // FSM TODO:
    // If there's a current state, exit it
    if (m_pCurrentState)
    {
        m_pCurrentState->OnExit(m_pBlackboard);
    }

    // Change the current state to the new one
    m_pCurrentState = newState;

    //TODO 3. Call the OnEnter of the new state
    if (m_pCurrentState)
    {
        m_pCurrentState->OnEnter(m_pBlackboard);
    }
}

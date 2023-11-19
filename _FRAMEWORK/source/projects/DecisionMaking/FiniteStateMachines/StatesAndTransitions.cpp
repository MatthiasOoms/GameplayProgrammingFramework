#include "stdafx.h"
#include "StatesAndTransitions.h"

#include "projects/Shared/NavigationColliderElement.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"
// FSM TODO:
#include "framework/EliteAI/EliteGraphs/EliteNavGraph/ENavGraph.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"
//------------
//---STATES---
//------------
void FSMStates::PatrolState::OnEnter(Blackboard* pBlackboard)
{
	pBlackboard->GetData("Agent", m_pGuard);
	pBlackboard->GetData("path", m_Path);
	m_pPathFollow = new PathFollow{};
	m_pPathFollow->SetPath(m_Path);
}

void FSMStates::PatrolState::OnExit(Blackboard* pBlackboard)
{
}

void FSMStates::PatrolState::Update(Blackboard* pBlackboard, float deltaTime)
{
	m_pGuard->SetSteeringBehavior(m_pPathFollow);
}

void FSMStates::ChaseState::OnEnter(Blackboard* pBlackboard)
{
}

void FSMStates::ChaseState::OnExit(Blackboard* pBlackboard)
{
}

void FSMStates::ChaseState::Update(Blackboard* pBlackboard, float deltaTime)
{
}

void FSMStates::SearchState::OnEnter(Blackboard* pBlackboard)
{
}

void FSMStates::SearchState::OnExit(Blackboard* pBlackboard)
{
}

void FSMStates::SearchState::Update(Blackboard* pBlackboard, float deltaTime)
{
}

//-----------------
//---TRANSITIONS---
//-----------------
bool FSMStates::IsTargetVisible::Evaluate(Blackboard* pBlackBoard) const
{
	return false;
}

bool FSMStates::IsTargetNotVisible::Evaluate(Blackboard* pBlackBoard) const
{
	return false;
}

bool FSMStates::IsSearchingTooLong::Evaluate(Blackboard* pBlackBoard) const
{
	return false;
}
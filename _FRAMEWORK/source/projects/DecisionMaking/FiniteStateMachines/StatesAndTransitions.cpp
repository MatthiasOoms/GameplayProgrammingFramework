#include "stdafx.h"
#include "StatesAndTransitions.h"

#include "projects/Shared/NavigationColliderElement.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"
// FSM TODO:

//------------
//---STATES---
//------------
void FSMState::PatrolState::OnEnter(Blackboard* pBlackboard)
{
}

void FSMState::PatrolState::OnExit(Blackboard* pBlackboard)
{
}

void FSMState::PatrolState::Update(Blackboard* pBlackboard, float deltaTime)
{
}

void FSMState::ChaseState::OnEnter(Blackboard* pBlackboard)
{
}

void FSMState::ChaseState::OnExit(Blackboard* pBlackboard)
{
}

void FSMState::ChaseState::Update(Blackboard* pBlackboard, float deltaTime)
{
}

void FSMState::SearchState::OnEnter(Blackboard* pBlackboard)
{
}

void FSMState::SearchState::OnExit(Blackboard* pBlackboard)
{
}

void FSMState::SearchState::Update(Blackboard* pBlackboard, float deltaTime)
{
}

//-----------------
//---TRANSITIONS---
//-----------------
bool FSMState::IsTargetVisible::Evaluate(Blackboard* pBlackBoard) const
{
	return false;
}

bool FSMState::IsSearchingTooLong::Evaluate(Blackboard* pBlackBoard) const
{
	return false;
}

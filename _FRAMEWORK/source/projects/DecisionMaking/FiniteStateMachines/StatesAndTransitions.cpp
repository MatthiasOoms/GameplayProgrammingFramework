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
	pBlackboard->GetData("Path", m_Path);
	pBlackboard->GetData("PathFollow", m_pPathFollow);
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
	pBlackboard->GetData("Target", m_pPlayer);
	pBlackboard->GetData("Agent", m_pGuard);
	m_pGuard->GetSeekBehavior()->SetTarget(m_pPlayer->GetPosition());
	m_pGuard->SetSteeringBehavior(m_pGuard->GetSeekBehavior());
}

void FSMStates::ChaseState::OnExit(Blackboard* pBlackboard)
{
}

void FSMStates::ChaseState::Update(Blackboard* pBlackboard, float deltaTime)
{
	m_pGuard->GetSeekBehavior()->SetTarget(m_pPlayer->GetPosition());
}

void FSMStates::SearchState::OnEnter(Blackboard* pBlackboard)
{
	float zero{}, maxTimer{ 3.f };
	pBlackboard->ChangeData("Timer", zero);
	pBlackboard->ChangeData("DeltaTime", zero);
	pBlackboard->ChangeData("MaxTimer", maxTimer);


	pBlackboard->GetData("Agent", m_pGuard);
	pBlackboard->GetData("Target", m_pPlayer);

	m_pTarget = new TargetData{ m_pPlayer->GetPosition() };

	Seek* pBehavior{ m_pGuard->GetSeekBehavior() };
	pBehavior->SetTarget(m_pPlayer->GetPosition());
	m_pGuard->SetSteeringBehavior(pBehavior);
}

void FSMStates::SearchState::OnExit(Blackboard* pBlackboard)
{
	float zero{};
	pBlackboard->ChangeData("Timer", zero);
	pBlackboard->ChangeData("DeltaTime", zero);
	pBlackboard->ChangeData("MaxTimer", zero);

	delete m_pTarget;
}

void FSMStates::SearchState::Update(Blackboard* pBlackboard, float deltaTime)
{
	float distance{ 3 }, currentDistance{ DistanceSquared(m_pGuard->GetPosition(), m_pTarget->Position) };
	if (currentDistance < distance * distance)
	{
		if (static_cast<Seek*>(m_pGuard->GetSteeringBehavior()))
		{
			m_pGuard->SetSteeringBehavior(m_pGuard->GetWanderBehavior());
		}
	}

	if (static_cast<Wander*>(m_pGuard->GetSteeringBehavior()))
	{
		pBlackboard->ChangeData("DeltaTime", deltaTime);
	}
}

//-----------------
//---TRANSITIONS---
//-----------------
bool FSMStates::IsTargetVisible::Evaluate(Blackboard* pBlackboard) const
{
	SmartAgent* guard;
	SteeringAgent* player;
	pBlackboard->GetData("Agent", guard);
	pBlackboard->GetData("Target", player);

	if (guard->HasLineOfSight(player->GetPosition()))
	{
		float radius{};
		pBlackboard->GetData("DetectionRadius", radius);
		if (DistanceSquared(guard->GetPosition(), player->GetPosition()) < radius * radius)
		{
			return true;
		}
	}
	return false;
}

bool FSMStates::IsTargetNotVisible::Evaluate(Blackboard* pBlackboard) const
{
	SmartAgent* guard;
	SteeringAgent* player;
	pBlackboard->GetData("Agent", guard);
	pBlackboard->GetData("Target", player);

	if (guard->HasLineOfSight(player->GetPosition()))
	{
		float radius{};
		pBlackboard->GetData("DetectionRadius", radius);
		if (DistanceSquared(guard->GetPosition(), player->GetPosition()) < radius * radius)
		{
			return false;
		}
	}
	return true;
}

bool FSMStates::IsSearchingTooLong::Evaluate(Blackboard* pBlackboard) const
{
	// Vars
	float deltaTime{}, timer{}, maxTimer{};

	// Get data
	pBlackboard->GetData("DeltaTime", deltaTime);
	pBlackboard->GetData("Timer", timer);
	pBlackboard->GetData("MaxTimer", maxTimer);

	// Update timer
	timer += deltaTime;

	// Save data
	pBlackboard->ChangeData("Timer", timer);

	if (timer >= maxTimer)
	{
		return true;
	}
	return false;
}
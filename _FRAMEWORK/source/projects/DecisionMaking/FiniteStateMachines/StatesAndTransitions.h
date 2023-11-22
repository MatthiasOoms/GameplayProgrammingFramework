/*=============================================================================*/
// Copyright 2020-2021 Elite Engine
/*=============================================================================*/
// StatesAndTransitions.h: Implementation of the state/transition classes
/*=============================================================================*/
#ifndef ELITE_APPLICATION_FSM_STATES_TRANSITIONS
#define ELITE_APPLICATION_FSM_STATES_TRANSITIONS

#include "projects/DecisionMaking/SmartAgent.h"
#include "projects/Movement/SteeringBehaviors/Steering/SteeringBehaviors.h"
#include "framework/EliteAI/EliteData/EBlackboard.h"


class PathFollow;


namespace FSMStates
{
	using namespace Elite;
	// FSM TODO:

	//------------
	//---STATES---
	//------------
	class PatrolState : public Elite::FSMState
	{
	public:
		PatrolState() {};
		~PatrolState() = default;
		virtual void OnEnter(Blackboard* pBlackboard) override;
		virtual void OnExit(Blackboard* pBlackboard) override;
		virtual void Update(Blackboard* pBlackboard, float deltaTime) override;

	private:
		std::vector<Elite::Vector2> m_Path;
		PathFollow* m_pPathFollow;
		SmartAgent* m_pGuard;
	};

	class ChaseState : public Elite::FSMState
	{
	public:
		ChaseState() {};
		~ChaseState() = default;
		virtual void OnEnter(Blackboard* pBlackboard) override;
		virtual void OnExit(Blackboard* pBlackboard) override;
		virtual void Update(Blackboard* pBlackboard, float deltaTime) override;

	private:
		SmartAgent* m_pGuard;
		SteeringAgent* m_pPlayer;
	};

	class SearchState : public Elite::FSMState
	{
	public:
		SearchState() {};
		~SearchState() = default;
		virtual void OnEnter(Blackboard* pBlackboard) override;
		virtual void OnExit(Blackboard* pBlackboard) override;
		virtual void Update(Blackboard* pBlackboard, float deltaTime) override;

	private:
		SmartAgent* m_pGuard;
		SteeringAgent* m_pPlayer;
		TargetData* m_pTarget;
	};

	//-----------------
	//---TRANSITIONS---
	//-----------------
	class IsTargetVisible : public FSMCondition
	{
	public:
		IsTargetVisible() {};
		~IsTargetVisible() = default;
		virtual bool Evaluate(Blackboard* pBlackboard) const override;

	private:
	};

	class IsTargetNotVisible : public FSMCondition
	{
	public:
		IsTargetNotVisible() {};
		~IsTargetNotVisible() = default;
		virtual bool Evaluate(Blackboard* pBlackboard) const override;

	private:
	};

	class IsSearchingTooLong : public FSMCondition
	{
	public:
		IsSearchingTooLong() {};
		~IsSearchingTooLong() = default;
		virtual bool Evaluate(Blackboard* pBlackboard) const override;

	private:
	};

}
#endif
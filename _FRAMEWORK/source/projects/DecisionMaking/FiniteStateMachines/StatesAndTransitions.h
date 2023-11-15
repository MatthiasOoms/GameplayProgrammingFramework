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

namespace FSMState
{
	using namespace Elite;
	// FSM TODO:

	//------------
	//---STATES---
	//------------
	class PatrolState : public FSMState
	{
	public:
		PatrolState() {};
		~PatrolState() = default;
		virtual void OnEnter(Blackboard* pBlackboard) override;
		virtual void OnExit(Blackboard* pBlackboard) override;
		virtual void Update(Blackboard* pBlackboard, float deltaTime) override;

	private:

	};

	class ChaseState : public FSMState
	{
	public:
		ChaseState() {};
		~ChaseState() = default;
		virtual void OnEnter(Blackboard* pBlackboard) override;
		virtual void OnExit(Blackboard* pBlackboard) override;
		virtual void Update(Blackboard* pBlackboard, float deltaTime) override;

	private:

	};

	class SearchState : public FSMState
	{
	public:
		SearchState() {};
		~SearchState() = default;
		virtual void OnEnter(Blackboard* pBlackboard) override;
		virtual void OnExit(Blackboard* pBlackboard) override;
		virtual void Update(Blackboard* pBlackboard, float deltaTime) override;

	private:

	};

	//-----------------
	//---TRANSITIONS---
	//-----------------
	class IsTargetVisible : public FSMCondition
	{
	public:
		IsTargetVisible() {};
		~IsTargetVisible() = default;
		virtual bool Evaluate(Blackboard* pBlackBoard) const override;

	private:

	};

	class IsSearchingTooLong : public FSMCondition
	{
	public:
		IsSearchingTooLong() {};
		~IsSearchingTooLong() = default;
		virtual bool Evaluate(Blackboard* pBlackBoard) const override;

	private:

	};

}
#endif
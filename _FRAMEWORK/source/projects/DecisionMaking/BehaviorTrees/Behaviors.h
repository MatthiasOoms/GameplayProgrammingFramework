/*=============================================================================*/
// Copyright 2020-2021 Elite Engine
/*=============================================================================*/
// Behaviors.h: Implementation of certain reusable behaviors for the BT version of the Agario Game
/*=============================================================================*/
#ifndef ELITE_APPLICATION_BEHAVIOR_TREE_BEHAVIORS
#define ELITE_APPLICATION_BEHAVIOR_TREE_BEHAVIORS
//-----------------------------------------------------------------
// Includes & Forward Declarations
//-----------------------------------------------------------------
#include "framework/EliteMath/EMath.h"
#include "framework/EliteAI/EliteDecisionMaking/EliteBehaviorTree/EBehaviorTree.h"
#include "projects/DecisionMaking/SmartAgent.h"
#include "projects/Movement/SteeringBehaviors/Steering/SteeringBehaviors.h"
#include "projects/Movement/SteeringBehaviors/PathFollow/PathFollowSteeringBehavior.h"

//-----------------------------------------------------------------
// Behaviors
//-----------------------------------------------------------------
// BT TODO:

namespace BT_Actions 
{
	Elite::BehaviorState ChangeToPatrol(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{};
		pBlackboard->GetData("Agent", pAgent);

		PathFollow* pPathFollow{};
		pBlackboard->GetData("PatrolBehavior", pPathFollow);

		std::vector<Elite::Vector2> path{};
		pBlackboard->GetData("PatrolPath", path);
		
		assert(pAgent && "No agent! I fail loudly!");
		assert(pPathFollow && "No pathFollowBehavior! I fail loudly!");

		if (!pAgent || !pPathFollow)
		{
			return Elite::BehaviorState::Failure;
		}

		pAgent->SetSteeringBehavior(pPathFollow);

		if (pPathFollow->HasArrived())
		{
			pPathFollow->SetPath(path);
		}
	}

	Elite::BehaviorState ChangeToChase(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{};
		pBlackboard->GetData("Agent", pAgent);

		PathFollow* pPathFollow{};
		pBlackboard->GetData("PatrolBehavior", pPathFollow);

		std::vector<Elite::Vector2> path{};
		pBlackboard->GetData("PatrolPath", path);

		assert(pAgent && "No agent! I fail loudly!");
		assert(pPathFollow && "No pathFollowBehavior! I fail loudly!");

		if (!pAgent || !pPathFollow)
		{
			return Elite::BehaviorState::Failure;
		}

		pAgent->SetSteeringBehavior(pPathFollow);

		if (pPathFollow->HasArrived())
		{
			pPathFollow->SetPath(path);
		}
	}

	Elite::BehaviorState ChangeToSearch(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pAgent{};
		pBlackboard->GetData("Agent", pAgent);

		PathFollow* pPathFollow{};
		pBlackboard->GetData("PatrolBehavior", pPathFollow);

		std::vector<Elite::Vector2> path{};
		pBlackboard->GetData("PatrolPath", path);

		assert(pAgent && "No agent! I fail loudly!");
		assert(pPathFollow && "No pathFollowBehavior! I fail loudly!");

		if (!pAgent || !pPathFollow)
		{
			return Elite::BehaviorState::Failure;
		}

		pAgent->SetSteeringBehavior(pPathFollow);

		if (pPathFollow->HasArrived())
		{
			pPathFollow->SetPath(path);
		}
	}
}

namespace BT_Conditions
{
	bool HasSeenPlayer(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pGuard{};
		pBlackboard->GetData("Agent", pGuard);

		SteeringAgent* pPlayer{};
		pBlackboard->GetData("TargetAgent", pPlayer);

		float detectRadius{};
		pBlackboard->GetData("DetectRadius", detectRadius);

		bool isInLineOfSight{ pGuard->HasLineOfSight(pPlayer->GetPosition()) };
		bool isInRadius{ DistanceSquared(pGuard->GetPosition(), pPlayer->GetPosition()) < detectRadius * detectRadius };

		return isInLineOfSight && isInRadius;
	}
}

#endif
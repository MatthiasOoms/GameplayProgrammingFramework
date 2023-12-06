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
		pBlackboard->ChangeData("IsChasing", false);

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
		pBlackboard->ChangeData("IsChasing", true);

		SmartAgent* pAgent{};
		pBlackboard->GetData("Agent", pAgent);

		SteeringAgent* pPlayer{};
		pBlackboard->GetData("TargetAgent", pPlayer);

		assert(pAgent && "No agent! I fail loudly!");
		assert(pPlayer && "No player! I fail loudly!");

		if (!pAgent || !pPlayer)
		{
			return Elite::BehaviorState::Failure;
		}

		pAgent->GetSeekBehavior()->SetTarget(pPlayer->GetPosition());
		pAgent->SetSteeringBehavior(pAgent->GetSeekBehavior());
	}

	Elite::BehaviorState ChangeToSearch(Elite::Blackboard* pBlackboard)
	{
		pBlackboard->ChangeData("IsChasing", false);

		SmartAgent* pAgent{};
		pBlackboard->GetData("Agent", pAgent);
		
		SteeringAgent* pPlayer{};
		pBlackboard->GetData("TargetAgent", pPlayer);

		assert(pAgent && "No agent! I fail loudly!");
		assert(pPlayer && "No player! I fail loudly!");

		if (!pAgent || !pPlayer)
		{
			return Elite::BehaviorState::Failure;
		}

		pBlackboard->ChangeData("SearchLocation", pPlayer->GetPosition());

		pAgent->GetSeekBehavior()->SetTarget(pPlayer->GetPosition());
		pAgent->SetSteeringBehavior(pAgent->GetSeekBehavior());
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

	bool HasLostPlayer(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pGuard{};
		pBlackboard->GetData("Agent", pGuard);

		SteeringAgent* pPlayer{};
		pBlackboard->GetData("TargetAgent", pPlayer);

		float detectRadius{};
		pBlackboard->GetData("DetectRadius", detectRadius);

		bool isOutLineOfSight{ !pGuard->HasLineOfSight(pPlayer->GetPosition()) };
		bool isOutRadius{ !DistanceSquared(pGuard->GetPosition(), pPlayer->GetPosition()) < detectRadius * detectRadius };

		return isOutLineOfSight || isOutRadius;
	}

	bool HasSearchedTooLong(Elite::Blackboard* pBlackboard)
	{
		using namespace std::chrono;

		SmartAgent* pGuard{};
		pBlackboard->GetData("Agent", pGuard);

		// If seeking
		if (pGuard->GetSteeringBehavior() == pGuard->GetSeekBehavior())
		{
			Elite::Vector2 searchPos{};
			pBlackboard->GetData("SearchLocation", searchPos);

			// If at last known player location
			float distance{ 3 }, currentDistance{ DistanceSquared(pGuard->GetPosition(), searchPos) };
			if (currentDistance < distance * distance)
			{
				// Wander
				steady_clock::time_point timer = steady_clock::now();
				pBlackboard->ChangeData("Timer", timer);
				pGuard->SetSteeringBehavior(pGuard->GetWanderBehavior());
			}
			return false;
		}
		// If wandering
		if (pGuard->GetSteeringBehavior() == pGuard->GetWanderBehavior())
		{
			int maxTime{};

			steady_clock::time_point start;
			pBlackboard->GetData("Timer", start);
			pBlackboard->GetData("MaxTimer", maxTime);

			steady_clock::time_point end = steady_clock::now();

			float dur_seconds = duration<float>(end - start).count();

			if (dur_seconds > maxTime)
			{
				return true;
			}
			return false;
		}
		return true;
	}

	bool IsChasingPlayer(Elite::Blackboard* pBlackboard)
	{
		bool isChasing{ false };
		pBlackboard->GetData("IsChasing", isChasing);
		return isChasing;
	}
}

#endif
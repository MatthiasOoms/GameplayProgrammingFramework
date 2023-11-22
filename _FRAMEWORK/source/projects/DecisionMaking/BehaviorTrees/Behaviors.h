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

		// Disables this check until I fix it
		return false;

		return isOutLineOfSight || isOutRadius;
	}

	bool HasSearchedTooLong(Elite::Blackboard* pBlackboard)
	{
		SmartAgent* pGuard{};
		pBlackboard->GetData("Agent", pGuard);

		// If seeking
		if (static_cast<Seek*>(pGuard->GetSteeringBehavior()))
		{
			Elite::Vector2 searchPos{};
			pBlackboard->GetData("SearchLocation", searchPos);

			// If at last known player location
			float distance{ 3 }, currentDistance{ DistanceSquared(pGuard->GetPosition(), searchPos) };
			if (currentDistance < distance * distance)
			{
				// Wander
				pGuard->SetSteeringBehavior(pGuard->GetWanderBehavior());
			}
		}
		// If wandering
		if (static_cast<Wander*>(pGuard->GetSteeringBehavior()))
		{
			// Do timer
			float timer{};
			pBlackboard->GetData("Timer", timer);
			float deltaT{};
			pBlackboard->GetData("DeltaTime", deltaT);
			float maxTimer{};
			pBlackboard->GetData("MaxTimer", maxTimer);

			timer += deltaT;

			pBlackboard->ChangeData("Timer", timer);

			// If time has passed
			if (timer > maxTimer)
			{
				pBlackboard->ChangeData("Timer", 0.f);
				return true;
			}
		}
		return false;
	}
}

#endif
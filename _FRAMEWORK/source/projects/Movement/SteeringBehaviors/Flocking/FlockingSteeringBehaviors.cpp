#include "stdafx.h"
#include "FlockingSteeringBehaviors.h"
#include "Flock.h"
#include "../SteeringAgent.h"
#include "../SteeringHelpers.h"
using namespace Elite;


//*******************
//COHESION (FLOCKING)
SteeringOutput Cohesion::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	if (m_pFlock->GetNrOfNeighbors() > 0)
	{
		m_Target = m_pFlock->GetAverageNeighborPos();
		return Seek::CalculateSteering(deltaT, pAgent);
	}
	return{};
}

//*********************
//SEPARATION (FLOCKING)
SteeringOutput Separation::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	const int neighbourCount{ m_pFlock->GetNrOfNeighbors() };
	Vector2 finalDirection{};

	if (neighbourCount > 0)
	{
		
		for (size_t idx{}; idx < neighbourCount; ++idx)
		{
			// Distance between agents as vector
			Vector2 direction{ pAgent->GetPosition() - m_pFlock->GetNeighbors()[idx]->GetPosition() };
			// Distance between agents as float
			float distance{ direction.Normalize() };
			// Direction calculation
			finalDirection += direction * m_pFlock->GetNeighborhoodRadius() * (1.0f - distance / m_pFlock->GetNeighborhoodRadius());
		}

		m_Target = pAgent->GetPosition() + finalDirection;

		return Seek::CalculateSteering(deltaT, pAgent);
	}
	return{};
}

//*************************
//VELOCITY MATCH (FLOCKING)
SteeringOutput VelocityMatch::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	if (m_pFlock->GetNrOfNeighbors() > 0)
	{
		SteeringOutput steering{};
		steering.LinearVelocity = m_pFlock->GetAverageNeighborVelocity();
		return steering;
	}
	return{};
}
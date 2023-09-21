//Precompiled Header [ALWAYS ON TOP IN CPP]
#include "stdafx.h"

//Includes
#include "SteeringBehaviors.h"
#include "../SteeringAgent.h"
#include "../Obstacle.h"
#include "framework\EliteMath\EMatrix2x3.h"
#include <limits>

// Own Includes
#include <random>

using namespace Elite;

//WANDER
//****
SteeringOutput Wander::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering = {};

	Vector2 circlePos{ pAgent->GetPosition() + pAgent->GetDirection() * m_MovementDistance };

	float randFloat{ randomFloat() };

	Vector2 targetPos{
		circlePos.x + m_MovementRadius * cosf(randFloat * 2 * 3.1415f),
		circlePos.y + m_MovementRadius * sinf(randFloat * 2 * 3.1415f)
	};

	Vector2 dir{ targetPos - pAgent->GetPosition()};
	dir.Normalize();

	steering.LinearVelocity = dir * pAgent->GetMaxLinearSpeed();

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawCircle(circlePos, m_MovementRadius, { 1.f, 0.f, 0.f }, 0.f);
		DEBUGRENDERER2D->DrawCircle(targetPos, 1, { 0.f, 1.f, 0.f }, 0.f);
		DEBUGRENDERER2D->DrawDirection(pAgent->GetPosition(), dir, m_MovementDistance, { 1.f, 0.f, 0.f }, 0.f);
	}

	return steering;
}

//SEEK
//****
SteeringOutput Seek::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering = {};

	Vector2 currentPos{pAgent->GetPosition()};
	Vector2 targetPos{m_Target.Position};

	Vector2 dir{ targetPos - currentPos };
	dir.Normalize();

	steering.LinearVelocity = dir * pAgent->GetMaxLinearSpeed();

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(currentPos, steering.LinearVelocity, 10.f, { 1.f, 0.f, 0.f });
	}

	return steering;
}

//FLEE
//****
SteeringOutput Flee::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering = {};

	Vector2 currentPos{ pAgent->GetPosition() };
	Vector2 targetPos{ m_Target.Position };

	Vector2 dir{ targetPos - currentPos };
	dir.Normalize();

	steering.LinearVelocity = -dir * pAgent->GetMaxLinearSpeed();

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(currentPos, steering.LinearVelocity, 10.f, { 1.f, 0.f, 0.f });
	}

	return steering;
}

//ARRIVE
//****
SteeringOutput Arrive::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering = {};

	Vector2 currentPos{ pAgent->GetPosition() };
	Vector2 targetPos{ m_Target.Position };

	Vector2 dir{ targetPos - currentPos };

	float speed{ pAgent->GetMaxLinearSpeed() };

	float distance{ dir.Magnitude() };
	float a{ distance - m_TargetRadius };
	float b{ m_SlowRadius - m_TargetRadius };


	if (distance < m_SlowRadius)
	{
		speed *= (a / b);
	}

	if (distance < m_TargetRadius)
	{
		speed = 0;
	}

	steering.LinearVelocity = dir.GetNormalized() * speed;

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawSegment(currentPos, currentPos + steering.LinearVelocity, { 1.f, 0.f, 0.f });
		DEBUGRENDERER2D->DrawCircle(currentPos, m_SlowRadius, { 1.f, 0.f, 0.f }, 0.f);
		DEBUGRENDERER2D->DrawCircle(currentPos, m_TargetRadius, { 0.f, 1.f, 0.f }, 0.f);
	}

	return steering;
}

//FACE
//****
SteeringOutput Face::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering{};

	pAgent->SetAutoOrient(false);

	Vector2 currentPos{ pAgent->GetPosition() };
	Vector2 targetPos{ m_Target.Position };

	Vector2 dir{ targetPos - currentPos };

	steering.AngularVelocity = VectorToOrientation(dir) - pAgent->GetRotation();

	return steering;
}

//PURSUIT
//****
SteeringOutput Pursuit::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering = {};

	Vector2 currentPos{ pAgent->GetPosition() + pAgent->GetLinearVelocity() };
	Vector2 targetPos{ m_Target.Position + m_Target.LinearVelocity };

	Vector2 dir{ targetPos - currentPos };

	dir.Normalize();

	steering.LinearVelocity = dir * pAgent->GetMaxLinearSpeed();

	if (m_Target.Position.Distance(targetPos) > pAgent->GetPosition().Distance(m_Target.Position))
	{
		steering.LinearVelocity = (m_Target.Position - pAgent->GetPosition()).GetNormalized() * pAgent->GetMaxLinearSpeed();
	}

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(currentPos, steering.LinearVelocity, 10.f, { 0.f, 1.f, 0.f });
		DEBUGRENDERER2D->DrawCircle(targetPos, 3, { 1.f, 0.f, 0.f }, 0.f);
	}

	return steering;
}

//Evade
//****
SteeringOutput Evade::CalculateSteering(float deltaT, SteeringAgent* pAgent)
{
	SteeringOutput steering = {};

	Vector2 currentPos{ pAgent->GetPosition() + pAgent->GetLinearVelocity() };
	Vector2 targetPos{ m_Target.Position + m_Target.LinearVelocity };

	Vector2 dir{ targetPos - currentPos };

	dir.Normalize();

	steering.LinearVelocity = -dir * pAgent->GetMaxLinearSpeed();

	if (m_Target.Position.Distance(targetPos) > pAgent->GetPosition().Distance(m_Target.Position))
	{
		steering.LinearVelocity = -(m_Target.Position - pAgent->GetPosition()).GetNormalized() * pAgent->GetMaxLinearSpeed();
	}

	if (pAgent->GetDebugRenderingEnabled())
	{
		DEBUGRENDERER2D->DrawDirection(currentPos, steering.LinearVelocity, 10.f, { 0.f, 1.f, 0.f });
		DEBUGRENDERER2D->DrawCircle(targetPos, 3, { 1.f, 0.f, 0.f }, 0.f);
	}

	return steering;
}

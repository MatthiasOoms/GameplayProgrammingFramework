#include "stdafx.h"
#include "Flock.h"

#include "../SteeringAgent.h"
#include "../Steering/SteeringBehaviors.h"
#include "../CombinedSteering/CombinedSteeringBehaviors.h"

using namespace Elite;
//Constructor & Destructor
Flock::Flock(
	int flockSize /*= 50*/, 
	float worldSize /*= 100.f*/, 
	SteeringAgent* pAgentToEvade /*= nullptr*/, 
	bool trimWorld /*= false*/)

	: m_WorldSize{ worldSize }
	, m_FlockSize{ flockSize }
	, m_TrimWorld { trimWorld }
	, m_pAgentToEvade{pAgentToEvade}
	, m_NeighborhoodRadius{ 15 }
	, m_NrOfNeighbors{0}
{
	m_Agents.resize(m_FlockSize);

	//TODO: initialize the flock and the memory pool
	m_Neighbors.resize(m_FlockSize - 1);

	for (size_t idx{}; idx < flockSize; ++idx)
	{
		m_Agents[idx] = new SteeringAgent();
	}
}

Flock::~Flock()
{
	//TODO: Cleanup any additional data

	SAFE_DELETE(m_pBlendedSteering);
	SAFE_DELETE(m_pPrioritySteering);

	for(auto pAgent: m_Agents)
	{
		SAFE_DELETE(pAgent);
	}
	m_Agents.clear();
	m_Neighbors.clear();
}

void Flock::Update(float deltaT)
{
	// TODO: update the flock
	// for every agent:
		// register the neighbors for this agent (-> fill the memory pool with the neighbors for the currently evaluated agent)
		// update the agent (-> the steeringbehaviors use the neighbors in the memory pool)
		// trim the agent to the world

	for (size_t idx{}; idx < m_FlockSize; ++idx)
	{
		// Clear neighborhood
		m_Neighbors.clear();
		m_NrOfNeighbors = 0;

		// Fill neighborhood and update
		RegisterNeighbors(m_Agents[idx]);
		m_Agents[idx]->Update(deltaT);
		m_Agents[idx]->TrimToWorld(m_TrimWorld);
	}
}

void Flock::Render(float deltaT)
{
	// TODO: Render all the agents in the flock
	for (size_t idx{}; idx < m_FlockSize; ++idx)
	{
		m_Agents[idx]->Render(deltaT);
	}

	if (true) //TODO: switch with imGUI checkbox
		RenderNeighborhood();
}

void Flock::UpdateAndRenderUI()
{
	//Setup
	int menuWidth = 235;
	int const width = DEBUGRENDERER2D->GetActiveCamera()->GetWidth();
	int const height = DEBUGRENDERER2D->GetActiveCamera()->GetHeight();
	bool windowActive = true;
	ImGui::SetNextWindowPos(ImVec2((float)width - menuWidth - 10, 10));
	ImGui::SetNextWindowSize(ImVec2((float)menuWidth, (float)height - 20));
	ImGui::Begin("Gameplay Programming", &windowActive, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
	ImGui::PushAllowKeyboardFocus(false);

	//Elements
	ImGui::Text("CONTROLS");
	ImGui::Indent();
	ImGui::Text("LMB: place target");
	ImGui::Text("RMB: move cam.");
	ImGui::Text("Scrollwheel: zoom cam.");
	ImGui::Unindent();

	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();
	ImGui::Spacing();

	ImGui::Text("STATS");
	ImGui::Indent();
	ImGui::Text("%.3f ms/frame", 1000.0f / ImGui::GetIO().Framerate);
	ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);
	ImGui::Unindent();

	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();

	ImGui::Text("Flocking");
	ImGui::Spacing();

	//TODO: implement ImGUI checkboxes for debug rendering here

	ImGui::Text("Behavior Weights");
	ImGui::Spacing();

	//TODO: implement ImGUI sliders for steering behavior weights here
	//End
	ImGui::PopAllowKeyboardFocus();
	ImGui::End();
	
}

void Flock::RenderNeighborhood()
{
	// TODO: Implement
	// Register the neighbors for the first agent in the flock
	// DebugRender the neighbors in the memory pool

	RegisterNeighbors(m_Agents[0]);

	for (size_t idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		m_Neighbors[idx]->SetDebugRenderingEnabled(true);
	}
}


void Flock::RegisterNeighbors(SteeringAgent* pAgent)
{
	// TODO: Implement
	for (size_t idx{}; idx < m_FlockSize; ++idx)
	{
		if (Vector2{ pAgent->GetPosition() - m_Agents[idx]->GetPosition()}.MagnitudeSquared() < Square(m_NeighborhoodRadius))
		{
			m_Neighbors[m_NrOfNeighbors] = m_Agents[idx];
			++m_NrOfNeighbors;
		}
	}
}

Vector2 Flock::GetAverageNeighborPos() const
{
	Vector2 avgPosition = Elite::ZeroVector2;

	// TODO: Implement
	for (size_t idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		avgPosition += m_Neighbors[idx]->GetPosition();
	}

	avgPosition /= m_NrOfNeighbors;
	
	return avgPosition;
}

Vector2 Flock::GetAverageNeighborVelocity() const
{
	Vector2 avgVelocity = Elite::ZeroVector2;
	
	// TODO: Implement
	for (size_t idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		avgVelocity += m_Neighbors[idx]->GetLinearVelocity();
	}

	avgVelocity /= m_NrOfNeighbors;

	return avgVelocity;
}
void Flock::SetTarget_Seek(const TargetData& target)
{
	// TODO: Implement
	m_pSeekBehavior->SetTarget(target);
}

float* Flock::GetWeight(ISteeringBehavior* pBehavior) 
{
	if (m_pBlendedSteering)
	{
		auto& weightedBehaviors = m_pBlendedSteering->GetWeightedBehaviorsRef();
		auto it = find_if(weightedBehaviors.begin(),
			weightedBehaviors.end(),
			[pBehavior](BlendedSteering::WeightedBehavior el)
			{
				return el.pBehavior == pBehavior;
			}
		);

		if(it!= weightedBehaviors.end())
			return &it->weight;
	}

	return nullptr;
}

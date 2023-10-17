#include "stdafx.h"
#include "Flock.h"

#include "../SteeringAgent.h"
#include "../Steering/SteeringBehaviors.h"
#include "../CombinedSteering/CombinedSteeringBehaviors.h"
#include "../SpacePartitioning/SpacePartitioning.h"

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
	, m_pAgentToEvade{ pAgentToEvade }
	, m_NeighborhoodRadius{ 15 }
	, m_NrOfNeighbors{ 0 }
{
	m_pSeekBehavior = new Seek();
	m_pEvadeBehavior = new Evade();
	m_pWanderBehavior = new Wander();
	m_pCohesionBehavior = new Cohesion(this);
	m_pSeparationBehavior = new Separation(this);
	m_pVelMatchBehavior = new VelocityMatch(this);

	const float weights{ 5 };
	m_pBlendedSteering = new BlendedSteering({
		BlendedSteering::WeightedBehavior{m_pCohesionBehavior, 1/weights},
		BlendedSteering::WeightedBehavior{m_pSeparationBehavior, 1/weights},
		BlendedSteering::WeightedBehavior{m_pVelMatchBehavior, 1/weights},
		BlendedSteering::WeightedBehavior{m_pSeekBehavior, 1/weights},
		BlendedSteering::WeightedBehavior{m_pWanderBehavior, 1/weights}
	});

	// TODO: Doesn't always evade when it needs to, fix this
	// Try using less agents to see when it doesn't work
	m_pPrioritySteering = new PrioritySteering({
		{m_pEvadeBehavior},
		{m_pBlendedSteering}
		});

	m_Agents.resize(m_FlockSize);

	// Initialize the flock and the memory pool
	m_Neighbors.resize(m_FlockSize - 1);

	const int maxEntities{ 5000 };
	m_pCellSpace = new CellSpace(m_WorldSize, m_WorldSize, m_NrPartitionsPerAxis, m_NrPartitionsPerAxis, maxEntities);

	for (size_t idx{}; idx < flockSize; ++idx)
	{
		m_Agents[idx] = new SteeringAgent();
		m_Agents[idx]->SetSteeringBehavior(m_pPrioritySteering);
		m_Agents[idx]->SetAutoOrient(true);
		m_Agents[idx]->SetMass(1.f);

		m_pCellSpace->AddAgent(m_Agents[idx]);
	}

	m_pAgentToEvade->SetSteeringBehavior(m_pWanderBehavior);
}

Flock::~Flock()
{
	// Cleanup any data

	SAFE_DELETE(m_pBlendedSteering);
	SAFE_DELETE(m_pPrioritySteering);

	SAFE_DELETE(m_pSeekBehavior);
	SAFE_DELETE(m_pWanderBehavior);
	SAFE_DELETE(m_pEvadeBehavior);
	SAFE_DELETE(m_pCohesionBehavior);
	SAFE_DELETE(m_pSeparationBehavior);
	SAFE_DELETE(m_pVelMatchBehavior);

	SAFE_DELETE(m_pCellSpace);

	for(auto pAgent: m_Agents)
	{
		SAFE_DELETE(pAgent);
	}

	m_Agents.clear();
	m_Neighbors.clear();
}

void Flock::Update(float deltaT)
{
	// Update the flock
	// for every agent:
		// register the neighbors for this agent (-> fill the memory pool with the neighbors for the currently evaluated agent)
		// update the agent (-> the steeringbehaviors use the neighbors in the memory pool)
		// trim the agent to the world
	TargetData target{};
	target.Position = m_pAgentToEvade->GetPosition();
	target.LinearVelocity = m_pAgentToEvade->GetLinearVelocity();
	m_pEvadeBehavior->SetTarget(target);

	for (size_t idx{}; idx < m_FlockSize; ++idx)
	{
		// Clear neighborhood
		for (size_t jdx = 0; jdx < m_NrOfNeighbors; jdx++)
		{
			m_Neighbors[jdx] = nullptr;
		}
		m_NrOfNeighbors = 0;

		// Fill neighborhood and update current agent
		RegisterNeighbors(m_Agents[idx]);
		m_Agents[idx]->Update(deltaT);

		// Trim to world
		if (m_TrimWorld)
		{
			m_Agents[idx]->TrimToWorld(m_WorldSize);
		}



		// Partitioning
		if (m_UsePartitioning)
		{
			m_pCellSpace->AgentPositionChanged(m_Agents[idx], m_Agents[idx]->GetPreviousPosition());
			m_NrOfNeighbors = m_pCellSpace->GetNrOfNeighbors();
		}
	}
}

void Flock::Render(float deltaT)
{
	// Render all the agents in the flock
	for (size_t idx{}; idx < m_FlockSize; ++idx)
	{
		// Render all and disable Debug Rendering
		m_Agents[idx]->Render(deltaT);
		m_Agents[idx]->SetDebugRenderingEnabled(false);
	}

	// Enable Debug Rendering if needed
	if (m_CanDebugRender) // imGUI checkbox
	{
		RenderNeighborhood();
	}

	if (m_UsePartitioning && m_DrawPartitioning)
	{
		m_pCellSpace->RenderCells();
	}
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

	// Implement ImGUI checkboxes for debug rendering here
	ImGui::Checkbox("Debug Rendering", &m_CanDebugRender);
	if (ImGui::Checkbox("Use Space Partitioning", &m_UsePartitioning))
	{
		if (m_UsePartitioning) m_pCellSpace->EmptyCells();
	}
	ImGui::Checkbox("Draw Space Partitioning", &m_DrawPartitioning);
	ImGui::Spacing();

	// Implement ImGUI sliders for steering behavior weights here
	if (ImGui::CollapsingHeader("Flock Weights"))
	{
		ImGui::SliderFloat("Cohesion", &m_pBlendedSteering->GetWeightedBehaviorsRef()[0].weight, 0.f, 1.f, "%.2");
		ImGui::SliderFloat("Seperation", &m_pBlendedSteering->GetWeightedBehaviorsRef()[1].weight, 0.f, 1.f, "%.2");
		ImGui::SliderFloat("Vel Match", &m_pBlendedSteering->GetWeightedBehaviorsRef()[2].weight, 0.f, 1.f, "%.2");
		ImGui::SliderFloat("Seek", &m_pBlendedSteering->GetWeightedBehaviorsRef()[3].weight, 0.f, 1.f, "%.2");
		ImGui::SliderFloat("Wander", &m_pBlendedSteering->GetWeightedBehaviorsRef()[4].weight, 0.f, 1.f, "%.2");
	}

	ImGui::Spacing();
	ImGui::SliderFloat("Neighborhood Radius", &m_NeighborhoodRadius, 5.f, 20.f, "%.2f");

	//End
	ImGui::PopAllowKeyboardFocus();
	ImGui::End();
	
}

void Flock::RenderNeighborhood()
{
	// Register the neighbors for the first agent in the flock
	// DebugRender the neighbors in the memory pool

	// Registers first agent's neighborhood, only visualises that one
	RegisterNeighbors(m_Agents[0]);

	for (size_t idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		m_Neighbors[idx]->SetDebugRenderingEnabled(m_CanDebugRender);
	}
}


void Flock::RegisterNeighbors(SteeringAgent* pAgent)
{
	if (m_UsePartitioning)
	{
		m_pCellSpace->RegisterNeighbors(pAgent, m_NeighborhoodRadius);
		return;
	}

	m_NrOfNeighbors = 0;

	for (size_t idx{}; idx < m_FlockSize; ++idx)
	{
		if (pAgent != m_Agents[idx])
		{
			if ((pAgent->GetPosition() - m_Agents[idx]->GetPosition()).Magnitude() < m_NeighborhoodRadius)
			{
				m_Neighbors[m_NrOfNeighbors] = m_Agents[idx];
				++m_NrOfNeighbors;
			}
		}
	}
}

Vector2 Flock::GetAverageNeighborPos() const
{
	Vector2 avgPosition = Elite::ZeroVector2;

	if (m_UsePartitioning)
	{
		for (size_t idx{}; idx < m_pCellSpace->GetNrOfNeighbors(); ++idx)
		{
			avgPosition += m_pCellSpace->GetNeighbors()[idx]->GetPosition();
		}

		return avgPosition;
	}

	for (size_t idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		avgPosition += m_Neighbors[idx]->GetPosition();
	}

	avgPosition /= static_cast<float>(m_NrOfNeighbors);

	return avgPosition;
}

Vector2 Flock::GetAverageNeighborVelocity() const
{
	Vector2 avgVelocity = Elite::ZeroVector2;

	if (m_UsePartitioning)
	{
		for (size_t idx{}; idx < m_pCellSpace->GetNrOfNeighbors(); ++idx)
		{
			avgVelocity += m_pCellSpace->GetNeighbors()[idx]->GetLinearVelocity();
		}

		return avgVelocity.GetNormalized() * m_pCellSpace->GetNeighbors()[0]->GetMaxLinearSpeed();
	}

	for (size_t idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		avgVelocity += m_Neighbors[idx]->GetLinearVelocity();
	}

	avgVelocity /= static_cast<float>(m_NrOfNeighbors);

	// Return average direction at max speed
	return avgVelocity.GetNormalized() * m_Neighbors[0]->GetMaxLinearSpeed();
}

void Flock::SetTarget_Seek(const TargetData& target)
{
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

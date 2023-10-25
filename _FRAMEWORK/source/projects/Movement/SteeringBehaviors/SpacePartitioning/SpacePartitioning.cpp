#include "stdafx.h"
#include "SpacePartitioning.h"
#include "projects\Movement\SteeringBehaviors\SteeringAgent.h"

// --- Cell ---
// ------------
Cell::Cell(float left, float bottom, float width, float height)
{
	boundingBox.bottomLeft = { left, bottom };
	boundingBox.width = width;
	boundingBox.height = height;
}

std::vector<Elite::Vector2> Cell::GetRectPoints() const
{
	auto left = boundingBox.bottomLeft.x;
	auto bottom = boundingBox.bottomLeft.y;
	auto width = boundingBox.width;
	auto height = boundingBox.height;

	std::vector<Elite::Vector2> rectPoints =
	{
		{ left , bottom  },
		{ left , bottom + height  },
		{ left + width , bottom + height },
		{ left + width , bottom  },
	};

	return rectPoints;
}

// --- Partitioned Space ---
// -------------------------
CellSpace::CellSpace(float width, float height, int rows, int cols, int maxEntities)
	: m_SpaceWidth(width)
	, m_SpaceHeight(height)
	, m_NrOfRows(rows)
	, m_NrOfCols(cols)
	, m_Neighbors(maxEntities)
	, m_NrOfNeighbors(0)
{
	// Calculate bounds of a cell
	m_CellWidth = width / cols;
	m_CellHeight = height / rows;

	// Create the cell grid
	for (int idx{}; idx < m_NrOfRows; ++idx)
	{
		for (int jdx{}; jdx < m_NrOfCols; ++jdx)
		{
			m_Cells.push_back(Cell{ jdx * m_CellWidth, idx * m_CellHeight, m_CellWidth, m_CellHeight });
		}
	}
}

void CellSpace::AddAgent(SteeringAgent* agent)
{
	//Add the agent to the correct cell
	m_Cells[PositionToIndex(agent->GetPosition())].agents.push_back(agent);
}

void CellSpace::AgentPositionChanged(SteeringAgent* agent, Elite::Vector2 oldPos)
{
	// Check if the agent needs to be moved to another cell.
	// Use the calculated index for oldPos and currentPos for this
	const int oldIdx{ PositionToIndex(oldPos) };
	const int newIdx{ PositionToIndex(agent->GetPosition()) };

	if (newIdx == oldIdx)
	{
		return;
	}

	m_Cells[oldIdx].agents.remove(agent);
	AddAgent(agent);
}

void CellSpace::RegisterNeighbors(SteeringAgent* pAgent, float neighborhoodRadius)
{
	// Register the neighbors for the provided agent
	// Only check the cells that are within the radius of the neighborhood
	const Elite::Vector2 currentPos{ pAgent->GetPosition() };
	const int currentCell{ PositionToIndex(currentPos) };

	std::cout << m_NrOfNeighbors << "AAA" << std::endl;

	// Clear neighbor count and list
	for (int idx{}; idx < m_NrOfNeighbors; ++idx)
	{
		std::cout << idx << "BBB" << std::endl;
		m_Neighbors[idx] = nullptr;
	}
	m_NrOfNeighbors = 0;

	// Get surrounding cells
	Elite::Vector2 botLeft{ 
		currentPos.x - neighborhoodRadius, 
		currentPos.y - neighborhoodRadius };
	Elite::Vector2 topRight{ 
		currentPos.x + neighborhoodRadius, 
		currentPos.y + neighborhoodRadius };

	// Stay within bounds
	if (botLeft.x < 0) botLeft.x = 0;
	if (botLeft.y < 0) botLeft.y = 0;
	if (topRight.x > m_NrOfCols * m_CellWidth) topRight.x = 0;
	if (topRight.y > m_NrOfRows * m_CellHeight) topRight.y = 0;

	// Go over cells within radius
	for (size_t col{}; col < (neighborhoodRadius * 2) / m_NrOfCols; ++col)
	{
		for (size_t row{}; row < (neighborhoodRadius * 2) / m_NrOfRows; ++row)
		{
			// Get data of the current cell
			const Elite::Vector2 pos{ (float)col, (float)row };
			const Cell& pCell{ m_Cells[PositionToIndex(pos)] };
			const std::list<SteeringAgent*>& pAgents{ pCell.agents };

			// Loop over agents in cell
			for (SteeringAgent* pOtherAgent : pAgents)
			{
				// If checked agent and neighbour are same agent, do nothing
				if (pOtherAgent == pAgent)
				{
					continue;
				}

				const float distanceSquared{ Elite::DistanceSquared(pOtherAgent->GetPosition(), pAgent->GetPosition()) };

				// If within radius, add to neighbours
				if (distanceSquared < Elite::Square(neighborhoodRadius))
				{
					// Add agent to list and increment count
					m_Neighbors[m_NrOfNeighbors++] = pOtherAgent;

					// Draw cirlce above neighbor
					if (pAgent->GetDebugRenderingEnabled())
						DEBUGRENDERER2D->DrawSolidCircle(
							pOtherAgent->GetPosition(),
							pOtherAgent->GetRadius(),
							pOtherAgent->GetLinearVelocity().GetNormalized(),
							{ 0.0f, 1.0f, 0.0f }, 0.0f);
				}
			}

			// Draw all neighboring cells
			if (pAgent->GetDebugRenderingEnabled())
			{
				const std::vector<Elite::Vector2> rectPoints{ pCell.GetRectPoints() };
				DEBUGRENDERER2D->DrawPolygon(rectPoints.data(), rectPoints.size(), Elite::Color{ 0.0f, 0.0f, 1.0f }, 0.0f);
			}
		}
	}
}

void CellSpace::EmptyCells()
{
	for (Cell& c : m_Cells)
		c.agents.clear();
}

void CellSpace::RenderCells() const
{
	//Render the cells with the number of agents inside of it
	//TIP: use DEBUGRENDERER2D->DrawPolygon(...) and Cell::GetRectPoints())
	//TIP: use DEBUGRENDERER2D->DrawString(...) 

	for (size_t idx{}; idx < m_Cells.size(); ++idx)
	{
		const std::vector<Elite::Vector2> rectPoints{ m_Cells[idx].GetRectPoints() };
		const float half{ 2.f };

		// Draw cells
		DEBUGRENDERER2D->DrawPolygon(rectPoints.data(), rectPoints.size(), {1.f, 0.f, 0.f}, 0.f);

		// Draw agent count
		// TODO: Fix Draw agent count
		DEBUGRENDERER2D->DrawString(Elite::Vector2{
			// / 2.f to center the drawing
			m_Cells[idx].boundingBox.bottomLeft.x + m_Cells[idx].boundingBox.width / half,
			m_Cells[idx].boundingBox.bottomLeft.y + m_Cells[idx].boundingBox.height / half },
			std::to_string(m_Cells[idx].agents.size()).c_str());
	}
}

int CellSpace::PositionToIndex(const Elite::Vector2 pos) const
{
	//TODO: Calculate the index of the cell based on the position
	int x = static_cast<int>(pos.x) % static_cast<int>(m_CellWidth);
	int y = static_cast<int>(pos.y) / m_CellHeight;

	// Stay within bounds
	if (y >= m_NrOfRows)
	{
		y = m_NrOfRows - 1;
	}
	if (y < 0)
	{
		y = 0;
	}

	if (x >= m_NrOfCols)
	{
		x = m_NrOfCols - 1;
	}
	if (x < 0)
	{
		x = 0;
	}
	// Return cell idx of position
	return y * m_NrOfRows + x;
}
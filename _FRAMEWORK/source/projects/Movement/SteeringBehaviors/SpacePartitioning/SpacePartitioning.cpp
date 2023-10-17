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
	//Calculate bounds of a cell
	m_CellWidth = width / cols;
	m_CellHeight = height / rows;

	//TODO: create the cells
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
	// TODO: Check if the agent needs to be moved to another cell.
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
	//TODO: Register the neighbors for the provided agent
	//Only check the cells that are within the radius of the neighborhood
	const int currentCell{ PositionToIndex(pAgent->GetPosition()) };
	const Elite::Vector2 currentPos{ pAgent->GetPosition() };

	
}

void CellSpace::EmptyCells()
{
	for (Cell& c : m_Cells)
		c.agents.clear();
}

void CellSpace::RenderCells() const
{
	//TODO: Render the cells with the number of agents inside of it
	//TIP: use DEBUGRENDERER2D->DrawPolygon(...) and Cell::GetRectPoints())
	//TIP: use DEBUGRENDERER2D->DrawString(...) 

	for (size_t idx{}; idx < m_Cells.size(); ++idx)
	{
		const std::vector<Elite::Vector2> rectPoints{ m_Cells[idx].GetRectPoints() };

		DEBUGRENDERER2D->DrawPolygon(rectPoints.data(), rectPoints.size(), {1.f, 0.f, 0.f}, 0.0f);

		DEBUGRENDERER2D->DrawString(Elite::Vector2{ 
			// / 2.f to center the drawing
			m_Cells[idx].boundingBox.bottomLeft.x + m_Cells[idx].boundingBox.width / 2.f, 
			m_Cells[idx].boundingBox.bottomLeft.y + m_Cells[idx].boundingBox.height / 2.f },
			std::to_string(m_Cells[idx].agents.size()).c_str());
	}
}

int CellSpace::PositionToIndex(const Elite::Vector2 pos) const
{
	//TODO: Calculate the index of the cell based on the position
	int x = static_cast<int>(pos.x) % static_cast<int>(m_CellWidth);
	int y = static_cast<int>(pos.y) / m_CellHeight;

	// Return cell idx of position
	return y * m_NrOfRows + x;
}
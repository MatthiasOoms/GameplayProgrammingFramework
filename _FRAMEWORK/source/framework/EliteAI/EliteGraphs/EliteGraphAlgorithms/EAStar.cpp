#include "stdafx.h"
#include "EAStar.h"

using namespace Elite;
AStar::AStar(Graph* pGraph, Heuristic hFunction)
	: m_pGraph(pGraph)
	, m_HeuristicFunction(hFunction)
{
}

std::vector<GraphNode*>AStar::FindPath(GraphNode* pStartNode, GraphNode* pGoalNode)
{
	std::vector<GraphNode*> path{};

	// List with open nodes
	std::list<NodeRecord> openList{};
	// List with closed nodes
	std::list<NodeRecord> closedList{};

	NodeRecord currentNodeRecord{ pStartNode };
	currentNodeRecord.pConnection = nullptr;
	currentNodeRecord.estimatedTotalCost = GetHeuristicCost(pStartNode, pGoalNode);
	currentNodeRecord.costSoFar = 0;

	// Add start node to open Queue
	openList.push_back(currentNodeRecord);

	// While there's open nodes
	while (!openList.empty())
	{
		// Get best NodeRecord
		currentNodeRecord = *std::min_element(openList.begin(), openList.end());
		
		// If current node is connected to GoalNode
		if (currentNodeRecord.pConnection->GetToNodeId() == pGoalNode->GetId())
		{
			continue;
		}
		
		// Get connections and loop over them
		auto connections{ m_pGraph->GetConnectionsFromNode(currentNodeRecord.pNode->GetId()) };
		for (GraphConnection* connection : connections)
		{
			// Get next node
			GraphNode* pNextNode{ m_pGraph->GetNode(connection->GetToNodeId()) };
			int costSoFar = currentNodeRecord.costSoFar + connection->GetCost();

			// If next node has already been checked
			if (std::find(closedList.begin(), closedList.end(), pNextNode) != std::end(closedList))
			{

			}
		}
	}

	// Return the fastest path
	return path;
}


float AStar::GetHeuristicCost(GraphNode* pStartNode, GraphNode* pEndNode) const
{
	Vector2 toDestination = m_pGraph->GetNodePos(pEndNode->GetId()) - m_pGraph->GetNodePos(pStartNode->GetId());
	return m_HeuristicFunction(abs(toDestination.x), abs(toDestination.y));
}
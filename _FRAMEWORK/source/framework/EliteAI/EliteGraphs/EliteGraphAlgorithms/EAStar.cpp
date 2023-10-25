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
			// Get next node and calculate cost
			GraphNode* pNextNode{ m_pGraph->GetNode(connection->GetToNodeId()) };
			int costSoFar = currentNodeRecord.costSoFar + connection->GetCost();

			// Go over all checked nodes
			for (const NodeRecord& record : closedList)
			{
				// If next node has already been checked
				if (pNextNode == record.pNode)
				{
					// If saved cost is cheaper, check next connection
					if (record.costSoFar < costSoFar)
					{
						continue;
					}
					// If saved cost is more expensive, remove the saved record
					else
					{
						closedList.remove(record);
					}
				}
			}

			// Go over all nodes in openList
			for (const NodeRecord& record : openList)
			{
				// See if node is in openlist
				if (pNextNode == record.pNode)
				{
					// If cost in openList is cheaper, do nothing
					if (record.costSoFar < costSoFar)
					{
						continue;
					}
					// If cost in openList is more expensive, remove it from the list
					else
					{
						closedList.remove(record);
					}
				}
			}
		}
		// Move current node from open to closed list
		openList.remove(currentNodeRecord);
		closedList.push_back(currentNodeRecord);
	}

	while (currentNodeRecord.pNode != pStartNode)
	{
		// Add current node to path
		path.push_back(currentNodeRecord.pNode);

		// Go over all checked nodes
		for (const NodeRecord& record : closedList)
		{
			// Find a record where the node is equal to the node that the current node connects from
			if (currentNodeRecord.pConnection->GetFromNodeId() == record.pNode->GetId())
			{
				currentNodeRecord = record;
				continue;
			}
		}
	}

	// Add final node to path
	path.push_back(currentNodeRecord.pNode);

	// Reverse
	std::reverse(path.begin(), path.end());

	// Return the fastest path
	return path;
}


float AStar::GetHeuristicCost(GraphNode* pStartNode, GraphNode* pEndNode) const
{
	Vector2 toDestination = m_pGraph->GetNodePos(pEndNode->GetId()) - m_pGraph->GetNodePos(pStartNode->GetId());
	return m_HeuristicFunction(abs(toDestination.x), abs(toDestination.y));
}
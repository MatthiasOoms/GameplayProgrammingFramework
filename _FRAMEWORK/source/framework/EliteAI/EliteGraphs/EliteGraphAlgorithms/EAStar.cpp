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

	// Create first record and add to open List
	NodeRecord currentNodeRecord{ pStartNode, nullptr, 0.f, GetHeuristicCost(pStartNode, pGoalNode) };
	openList.push_back(currentNodeRecord);

	// While there's open nodes
	while (!openList.empty())
	{
		// Get NodeRecord with lowest estimatedTotalCost
		currentNodeRecord = *std::min_element(openList.begin(), openList.end());
		
		// If current node is GoalNode
		if (currentNodeRecord.pNode == pGoalNode)
		{
			break;
		}
		
		// Get connections and loop over them
		for (GraphConnection* connection : m_pGraph->GetConnectionsFromNode(currentNodeRecord.pNode->GetId()))
		{
			// Get the node this connection points to
			GraphNode* pNextNode{ m_pGraph->GetNode(connection->GetToNodeId()) };
			const float costSoFar = currentNodeRecord.costSoFar + connection->GetCost();

			// Is this connection cheaper?
			bool isOldCheaper{ false };

			// Go over all checked nodes
			for (const NodeRecord& record : closedList)
			{
				// If next node has already been checked
				if (pNextNode == record.pNode)
				{
					// If old connection is cheaper, do nothing
					if (record.costSoFar <= costSoFar)
					{
						// Go to next connection
						isOldCheaper = true;
						break;
					}
					// When new connection is cheaper, remove, don't check further nodes
					closedList.erase(std::remove(closedList.begin(), closedList.end(), record));
					break;
				}
			}

			// If an old connection is cheaper
			if (isOldCheaper)
			{
				// Continue to the next connection
				continue;
			}

			// Go over all nodes in openList
			for (const NodeRecord& record : openList)
			{
				// See if node is in openlist
				if (pNextNode == record.pNode)
				{
					// If new connection is more expensive
					if (record.costSoFar <= costSoFar)
					{
						// Go to next connection
						isOldCheaper = true;
						break;
					}
					// When new connection is cheaper, remove, don't check further nodes
					openList.erase(std::remove(openList.begin(), openList.end(), record));
					break;
				}
			}

			// If an old connection is cheaper
			if (isOldCheaper)
			{
				// Continue to the next connection
				continue;
			}

			// make record of next node
			openList.push_back(NodeRecord{ pNextNode, connection, costSoFar, costSoFar + GetHeuristicCost(pNextNode, pGoalNode) });
		}

		// Move current node from open to closed list
		openList.erase(std::remove(openList.begin(), openList.end(), currentNodeRecord));
		closedList.push_back(currentNodeRecord);
	}

	// if the goal has not been reached after going over all openlist nodes
	if (currentNodeRecord.pNode != pGoalNode)
	{
		// Go over all existing records to find the closest node to the goal
		for (const NodeRecord& record : closedList)
		{
			// If the heuristic cost of the current node is higher than that of the checked node
			// Override currentNodeRecord with the node we're going over
			if (currentNodeRecord.estimatedTotalCost - currentNodeRecord.costSoFar > record.estimatedTotalCost - record.costSoFar)
			{
				currentNodeRecord = record;
			}
		}
	}

	// Reconstruct path from goal or closest point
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
				break;
			}
		}
	}

	// Add final node to path
	path.push_back(pStartNode);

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
#include "stdafx.h"
#include "EBFS.h"

#include "../EliteGraph/EGraph.h"
#include "../EliteGraph/EGraphNode.h"
#include "../EliteGraph/EGraphConnection.h"

using namespace Elite;

BFS::BFS(Graph* pGraph)
	: m_pGraph(pGraph)
{
}

//Breath First Search Algorithm searches for a path from the startNode to the destinationNode
std::vector<GraphNode*> BFS::FindPath(GraphNode* pStartNode, GraphNode* pDestinationNode)
{
	std::vector<GraphNode*> path{};

	// Queue of open nodes
	std::queue<GraphNode*> openList{};
	// Map with closed nodes
	std::map<GraphNode*, GraphNode*> closedList{};

	// Add start node to open Queue
	openList.push(pStartNode);

	// While there's open nodes
	while (!openList.empty())
	{
		// Get and remove node from Queue
		GraphNode* currentNode = openList.front();
		openList.pop();

		// If we find our destination, end
		if (currentNode == pDestinationNode)
		{
			break;
		}

		// Go over all connections of current node
		for (const GraphConnection* connection : m_pGraph->GetConnectionsFromNode(currentNode))
		{
			// Get next node id from connection
			GraphNode* nextNode{ m_pGraph->GetNode(connection->GetToNodeId()) };

			// If the closed Map contains nothing with key nextNode 
			// (if we find nothing with this key)
			if (!closedList.contains(nextNode))
			{
				// Put next node on queue
				openList.push(nextNode);
				// Put current node in closed Map with nextNode as key
				closedList[nextNode] = currentNode;
			}
		}
	}

	// If we went over all nodes and still haven't seen destinationNode
	// AKA If destination is unreachable, return path which is empty
	if (!closedList.contains(pDestinationNode))
	{
		return path;
	}

	// Start at destination
	GraphNode* currentNode = pDestinationNode;

	// Go from destination to start
	// Fill path variable
	while (currentNode != pStartNode)
	{
		path.push_back(currentNode);
		currentNode = closedList[currentNode];
	}
	path.push_back(pStartNode);

	// Reverse path
	std::reverse(path.begin(), path.end());

	return path;
}
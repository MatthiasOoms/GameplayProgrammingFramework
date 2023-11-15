#include "stdafx.h"

#include "ENavGraphPathfinding.h"
#include "framework/EliteAI/EliteGraphs/EliteGraphAlgorithms/EAStar.h"
#include "framework/EliteAI/EliteGraphs/EliteNavGraph/ENavGraph.h"

using namespace Elite;

std::vector<Vector2> NavMeshPathfinding::FindPath(Vector2 startPos, Vector2 endPos, NavGraph* pNavGraph, std::vector<Vector2>& debugNodePositions, std::vector<Portal>& debugPortals)
{
	//Create the path to return
	std::vector<Vector2> finalPath{};

	//Get the startTriangle and endTriangle
	const Triangle* pStartTriangle{ pNavGraph->GetNavMeshPolygon()->GetTriangleFromPosition(startPos) };
	const Triangle* pEndTriangle{ pNavGraph->GetNavMeshPolygon()->GetTriangleFromPosition(endPos) };

	//If we don't have a valid startTriangle or endTriangle -> return empty path
	if (pStartTriangle == nullptr || pEndTriangle == nullptr)
	{
		return finalPath;
	}
	
	//If the startTriangle and endTriangle are the same -> return straight line path
	if (pStartTriangle == pEndTriangle)
	{
		finalPath.push_back(startPos);
		finalPath.push_back(endPos);
		return finalPath;
	}

	//=> Start looking for a path
	//Clone the graph (returns shared_ptr!)
	std::shared_ptr<NavGraph> pGraphClone{ pNavGraph->Clone() };

	//Create extra node for the Start Node (Agent's position) and add it to the graph. 
	int invalid_line_id{ -1 };
	NavGraphNode* startNode{ new NavGraphNode{ invalid_line_id, startPos } };
	pGraphClone->AddNode(startNode);
	
	//Make connections between the Start Node and the startTriangle nodes.
	for (int lineIdx : pStartTriangle->metaData.IndexLines)
	{
		// Get ID of node on Triangle edge
		int nodeId{ pGraphClone->GetNodeIdFromLineIndex(lineIdx) };
		if (nodeId != invalid_node_id)
		{
			// Make connection from startPos to node on Triangle
			pGraphClone->AddConnection(new GraphConnection{
				startNode->GetId(), nodeId, Elite::Distance(startPos, pGraphClone->GetNodePos(nodeId))
				});
		}
	}

	//Create extra node for the End Node (endpos) and add it to the graph. 
	NavGraphNode* endNode{ new NavGraphNode{ endPos } };
	pGraphClone->AddNode(endNode);

	//Make connections between the End Node and the endTriangle nodes.
	for (int lineIdx : pEndTriangle->metaData.IndexLines)
	{
		// Get ID of node on Triangle edge
		int nodeId{ pGraphClone->GetNodeIdFromLineIndex(lineIdx) };
		if (nodeId != invalid_node_id)
		{
			// Make connection from startPos to node on Triangle
			pGraphClone->AddConnection(new GraphConnection{
				endNode->GetId(), nodeId, Elite::Distance(endPos, pGraphClone->GetNodePos(nodeId))
				});
		}
	}

	//Run AStar on the new graph
	Heuristic heuristic{ HeuristicFunctions::Euclidean };
	AStar pathfinder{ pGraphClone.get(), heuristic };

	// Get all nodes on path
	std::vector<GraphNode*> nodes{ pathfinder.FindPath(startNode, endNode) };
	// Get all positions of nodes
	for (size_t idx{}; idx < nodes.size(); ++idx)
	{
		// Store path positions
		finalPath.push_back(nodes[idx]->GetPosition());
	}
	debugNodePositions = finalPath;

	//Run optimiser on new graph, MAKE SURE the AStar path is working properly before starting the following section:
	debugPortals = SSFA::FindPortals(nodes, pNavGraph->GetNavMeshPolygon());
	finalPath = SSFA::OptimizePortals(debugPortals);

	return finalPath;
}

std::vector<Vector2> Elite::NavMeshPathfinding::FindPath(Vector2 startPos, Vector2 endPos, NavGraph* pNavGraph)
{
	std::vector<Vector2> debugNodePositions{};
	std::vector<Portal> debugPortals{};
	return FindPath(startPos, endPos, pNavGraph, debugNodePositions, debugPortals);
}

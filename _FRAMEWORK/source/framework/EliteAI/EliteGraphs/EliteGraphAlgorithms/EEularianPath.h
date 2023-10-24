#pragma once
#include <stack>
#include "../EliteGraph/EGraph.h"
#include "../EliteGraph/EGraphConnection.h"
#include "../EliteGraph/EGraphNode.h"
namespace Elite
{
	enum class Eulerianity
	{
		notEulerian,
		semiEulerian,
		eulerian,
	};

	class EulerianPath
	{
	public:

		EulerianPath(Graph* pGraph);

		Eulerianity IsEulerian() const;
		std::vector<GraphNode*> FindPath(Eulerianity& eulerianity) const;

	private:
		void VisitAllNodesDFS(const std::vector<GraphNode*>& pNodes, std::vector<bool>& visited, int startIndex) const;
		bool IsConnected() const;

		Graph* m_pGraph;
	};

	inline EulerianPath::EulerianPath(Graph* pGraph)
		: m_pGraph(pGraph)
	{
	}

	inline Eulerianity EulerianPath::IsEulerian() const
	{

		// If the graph is not connected, there can be no Eulerian Trail
		if (!IsConnected)
		{
			return Eulerianity::notEulerian;
		}

		// Count nodes with odd degree 
		auto nodes{ m_pGraph->GetAllActiveNodes() };
		int oddCount{ 0 };

		for (size_t idx{}; idx < nodes.size(); ++idx)
		{
			auto& connections = m_pGraph->GetConnectionsFromNode(nodes[idx]);

			if (connections.size() % 2 == 1)
			{
				++oddCount;
			}
		}

		// A connected graph with more than 2 nodes with an odd degree (an odd amount of connections) is not Eulerian
		if (oddCount > 2)
		{
			return Eulerianity::notEulerian;
		}

		// A connected graph with exactly 2 nodes with an odd degree is Semi-Eulerian (unless there are only 2 nodes)
		// An Euler trail can be made, but only starting and ending in these 2 nodes
		if (oddCount == 2)
		{
			return Eulerianity::semiEulerian;
		}

		// A connected graph with no odd nodes is Eulerian
		return Eulerianity::eulerian;
	}

	inline std::vector<GraphNode*> EulerianPath::FindPath(Eulerianity& eulerianity) const
	{
		// Get a copy of the graph because this algorithm involves removing edges
		auto graphCopy = m_pGraph->Clone();
		auto path = std::vector<GraphNode*>();
		int nrOfNodes = graphCopy->GetAmountOfNodes();

		// Check if there can be an Euler path
		// If this graph is not eulerian, return the empty path
		
		// Find a valid starting index for the algorithm

		// Start algorithm loop
		std::stack<int> nodeStack;


		std::reverse(path.begin(), path.end()); // reverses order of the path
		return path;
	}


	inline void EulerianPath::VisitAllNodesDFS(const std::vector<GraphNode*>& pNodes, std::vector<bool>& visited, int startIndex ) const
	{
		// mark the visited node
		visited[startIndex] = true;

		// recursively visit any valid connected nodes that were not visited before
		// Go over all Connections
		for (auto connection : m_pGraph->GetConnectionsFromNode(startIndex))
		{
			// If the node has never been visited
			if (!visited[connection->GetToNodeId()])
			{
				// Go over all of its connections
				VisitAllNodesDFS(pNodes, visited, connection->GetToNodeId());
			}
		}
	}

	inline bool EulerianPath::IsConnected() const
	{
		auto activeNodes = m_pGraph->GetAllActiveNodes();
		vector<bool> visitedNodes(m_pGraph->GetAmountOfNodes(), false);
		
		
		if (activeNodes.size() == 0)
			return false;

		// Choose a node
		int startNode{ 0 };
		auto node = activeNodes[startNode];

		// Go over all nodes
		for (GraphNode* node : activeNodes)
		{
			// If any disconnected nodes, return false
			int connections = m_pGraph->GetConnectionsFromNode(node).size();
			if (connections <= 0)
			{
				return false;
			}
		}

		// start a depth-first-search traversal from the node that has at least one connection
		VisitAllNodesDFS(activeNodes, visitedNodes, node->GetId());

		// Go over all active nodes
		for (size_t idx{}; idx < activeNodes.size(); ++idx)
		{
			// if a node was never visited, this graph is not connected, return false
			if (!visitedNodes[activeNodes[idx]->GetId()])
			{
				return false;
			}
		}

		return true;
	}

}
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
		if (!IsConnected())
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
		int currentNodeId{ invalid_node_id };
		
		auto activeNodes{ graphCopy->GetAllActiveNodes() };

		// Check if there can be an Euler path
		// Find a valid starting index for the algorithm
		switch (eulerianity)
		{
		case Eulerianity::eulerian:
			// If no odd connections, get any node
			currentNodeId = activeNodes[0]->GetId();
			break;

		case Eulerianity::semiEulerian:
			// If 2 odd connections
			for (GraphNode* node : activeNodes)
			{
				// Get connections of current node
				auto connections = m_pGraph->GetConnectionsFromNode(node->GetId());
				// If amount of connections is uneven
				if (connections.size() & 1)
				{
					currentNodeId = node->GetId();
					break;
				}
			}
			break;
		case Eulerianity::notEulerian:
			// If this graph is not eulerian, return the empty path
			return path;
			break;
		}

		// Start algorithm loop
		// Make empty stack
		std::stack<int> nodeStack;

		// While current node has connections OR we have nodes to check
		while (graphCopy->GetConnectionsFromNode(currentNodeId).size() > 0 || nodeStack.size() > 0)
		{
			// Get all connections of current node
			auto connections{ graphCopy->GetConnectionsFromNode(currentNodeId) };

			// If I have connections
			if (connections.size() > 0)
			{
				// Put current node on stack
				nodeStack.push(currentNodeId);

				// Take any neighbour
				auto neighbourConnection{ connections[0] };
				// Set as current node
				currentNodeId = neighbourConnection->GetToNodeId();

				// Get rid of the used connection
				graphCopy->RemoveConnection(neighbourConnection);
			}
			// When no connections
			else
			{
				// Put current node in path
				path.push_back(m_pGraph->GetNode(currentNodeId));
				
				// Take last node in stack as current node
				currentNodeId = nodeStack.top();

				// Remove last node from the stack
				nodeStack.pop();
			}
		}
		// Add final node
		path.push_back(m_pGraph->GetNode(currentNodeId));

		// reverses order of the path
		std::reverse(path.begin(), path.end()); 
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
		// Get all active nodes
		auto activeNodes = m_pGraph->GetAllActiveNodes();
		
		// If no active nodes, return false
		if (activeNodes.size() == 0)
		{
			return false;
		}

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

		// Create boolean vector with size of AmountOfNodes
		std::vector<bool> visitedNodes(m_pGraph->GetAmountOfNodes(), false);
		// start a depth-first-search traversal from the node that has at least one connection
		VisitAllNodesDFS(activeNodes, visitedNodes, node->GetId());

		// Go over all active nodes
		for (GraphNode* node : activeNodes)
		{
			// if a node was never visited, this graph is not connected, return false
			if (!visitedNodes[node->GetId()])
			{
				return false;
			}
		}

		// If all have been visited, return true
		return true;
	}
}
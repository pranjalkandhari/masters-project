#include <bits/stdc++.h>
#define ll double

using namespace std;

void dijkstra(vector<vector<pair<double, int> > > graph, int S, vector<double> &distances) {	
	set<int> set_A; // Nodes whos minimum path lenght have been found.
	set_A.insert(S);
	int last_A = S;

	// The set (priority queue) of nodes from which next node to be added in set A will be found.
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> set_B_pq;
	
	// Set C: Remaining nodes not in set A and B.i

	// Running dijistra's algorithm:

	while(set_A.size() < graph.size()) { // In the original paper the loop closes when a specific node is found.
		// Step 1:
		for (int i=0; i<graph[last_A].size(); i++) {
			if (distances[last_A] + graph[last_A][i].second < distances[graph[last_A][i].first])
			{
                set_B_pq.push(make_pair(distances[last_A] + graph[last_A][i].second, graph[last_A][i].first));
				distances[graph[last_A][i].first] = distances[last_A] + graph[last_A][i].second;
			}
		}

		// Step 2:
		pair<double, int> min_dist_node_pair = set_B_pq.top();
        set_B_pq.pop();
		set_A.insert(min_dist_node_pair.second);
		last_A = min_dist_node_pair.second;
	}
}

vector<int> dijkstra(vector<vector<pair<int, int>>> &adj, int src) {
    // Code here
    int V = adj.size();
    vector<double> distances;
	for (int i=0; i<V; i++) {
		if (i == src) {
			distances.push_back(0);
		} else {
			distances.push_back(INT_MAX);
		}
	}
    vector<vector<pair<double, int> > > graph;
    for (const auto& adjList : adj) {
        vector<pair<double, int>> graphList;
        for (const auto& edge : adjList) {
            graphList.emplace_back(static_cast<double>(edge.first), edge.second);
        }
        graph.push_back(graphList);
    }

    dijkstra(graph, src, distances);
    vector<int> ans;
    for (int i=0; i<distances.size(); i++) {
        ans.push_back(int(distances[i]));
    }
    return ans;
}

#include <iostream>
#include <queue>
#include <vector>
#include <utility>
#include <functional> // For std::function

using namespace std;

int main() {
    // Lambda comparator: orders the nodes based on the second element of the pair.
    auto cmp = [](const pair<int, double>& a, const pair<int, double>& b) {
        return a.second > b.second;
    };

    // Create a priority_queue with the lambda comparator.
    priority_queue<
        pair<int, double>,
        vector<pair<int, double>>,
        decltype(cmp)
    > pq(cmp);

    // Add elements to the priority_queue
    pq.push({1, 3.5});
    pq.push({2, 1.2});
    pq.push({3, 4.0});
    pq.push({4, 2.8});

    cout << "Top element (min by second value): (" 
         << pq.top().first << ", " << pq.top().second << ")" << endl;

    while (!pq.empty()) {
        auto node = pq.top();
        cout << "(" << node.first << ", " << node.second << ")" << endl;
        pq.pop();
    }

    return 0;
}


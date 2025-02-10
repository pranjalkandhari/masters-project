#include <bits/stdc++.h>
using namespace std;

void dijkstra(vector<vector<pair<int, double> > > graph, int src, vector<double> &distances) {

    distances[src] = 0;

	set<int> set_A; // Nodes whos minimum path lenght have been found.
	set_A.insert(src);
	int last_A = src;

	// The set (priority queue) of nodes from which next node to be added in set A will be found:
    auto cmp = [](const pair<int, double>& a, const pair<int, double>& b) {
        return a.second > b.second;
    };

    // Create a priority_queue with the lambda comparator.
    priority_queue<pair<int, double>, vector<pair<int, double>>, decltype(cmp)> set_B_pq(cmp);
	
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
		pair<int, double> min_dist_node_pair = set_B_pq.top();
        set_B_pq.pop();
		set_A.insert(min_dist_node_pair.second);
		last_A = min_dist_node_pair.second;
	}
}

set<int> find_maximal_distance_r_independent_set(vector<vector<pair<int, double> > > graph, double r) {
    set<int> S; // The distance-r independent set
    set<int> T; // Set of elements that not yet processed
    for (int i=0; i<graph.size(); i++) { // Adding all elements to T.
        T.insert(i);
    }
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances

    while (T.size() > 0) {
        // Finding random number from the set T.
        srand(static_cast<unsigned>(time(0)));
        // Generate a random index within the range of the set size
        int random_index = rand() % T.size();
        // Get the random element by iterating to the random index
        auto it = T.begin();
        advance(it, random_index); // Move the iterator to the random index
        int v = *it; // v: andom number from the set T.

        T.erase(v);
        if (distances[v] > r) {
            S.insert(v);
            dijkstra(graph, v, distances);
        }
    }
    return S;
}

// Returns a vector with k nodes: k centers.
set<int> find_k_centers(vector<vector<pair<int, double> > > graph, int k) {
    cout<<"find_k_centers"<<endl;
    if (k == 0) {
        return set<int>();
    }
    if (k > graph.size()) {
        cout<<"INVALID INPUT | k > V"<<endl;
        cout<<"graph.size(): "<<graph.size()<<endl;
        return set<int>();
    }
    // Finding k centers using maximal distance-r independent set:
    // Using binary search:
    double start = 0;
    double end = 13000; // Diameter of earth for max distance in Kilometers.
    double mid = (start+end)/2;
    set<int> k_centers;
    double max_distance_from_k_centers = -1;
    while(start<=end) {
        cout<<"START: "<<start<<endl;
        cout<<"END: "<<end<<endl;
        mid = (start+end)/2;
        set<int> maximal_distance_r_independent_set = find_maximal_distance_r_independent_set(graph, mid);
        if (maximal_distance_r_independent_set.size() <= k) {
            cout<<"maximal_distance_r_independent_set.size(): "<<maximal_distance_r_independent_set.size()<<endl;
            max_distance_from_k_centers = mid;
            k_centers = maximal_distance_r_independent_set;
            end = mid - 1;
        } else {
            start = mid + 1;
        }
    }
    cout<<"Best (minimized) maximum distance from k centers is: "<<max_distance_from_k_centers<<endl;
    // If the set is smaller than k. We add extra elements. If can only improve the answer.
    for (int i=0; i<graph.size() && k_centers.size()<k; i++) {
        k_centers.insert(i);
    }
    return k_centers;
}

#include <bits/stdc++.h>
using namespace std;

void dijkstra(vector<vector<pair<int, double> > > &graph, int src, vector<double> &distances) {
    
    set<int> set_A; // Set of nodes whos shortest distance has been found.

    auto cmp = [](const pair<int, double>& a, const pair<int, double>& b) {
        return a.second > b.second;
    };

    // Create a priority_queue with the lambda comparator.
    priority_queue<pair<int, double>, vector<pair<int, double>>, decltype(cmp)> set_B_pq(cmp); // Priority queue to store node, total_distance next to consider.
    
    distances[src] = 0;
    set_A.insert(src);

    // Add neighbours of source in set B (priority queue):
    for (int i=0; i<graph[src].size(); i++) {
        set_B_pq.push(graph[src][i]);
    }

    while(set_B_pq.size() > 0) {
        // Get and remove the smallest value element in the set B priority queue:
        pair<int, double> smallest_node = set_B_pq.top();
        set_B_pq.pop();
        // Now we check if this smallest element improves our distance from src.
        if (smallest_node.second < distances[smallest_node.first]) {
            // Smallest node goes into the set A as we are sure this the smallest distance to reach it from the source.
            set_A.insert(smallest_node.first);

            distances[smallest_node.first] = smallest_node.second;
            
            // Now add neighbours of the smallest node to set B priority queue:
            for (int i=0; i<graph[smallest_node.first].size(); i++) {
                if ( set_A.find(graph[smallest_node.first][i].first) == set_A.end()) {
                    set_B_pq.push(make_pair(graph[smallest_node.first][i].first, smallest_node.second + graph[smallest_node.first][i].second));
                }
            }
        } else {
            // The smallest node is already in set A.
        }
    }
}

set<int> find_maximal_distance_r_independent_set(vector<vector<pair<int, double> > > &graph, double r) {
    // cout<<"r: "<<r<<endl;
    // cout<<"graph.size(): "<<graph.size()<<endl;
    
    set<int> S; // The distance-r independent set
    
    vector<int> T_list; // Set of elements that not yet processed
    for (int i=0; i<graph.size(); i++) { // Adding all elements to T.
        T_list.push_back(i);
    }
    // Create a random device and a random number generator
    std::random_device rd; // Seed generator
    std::mt19937 rng(rd()); // Random number generator

    // Shuffle the vector
    std::shuffle(T_list.begin(), T_list.end(), rng);
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances

    stack<int> T_stack;
    for (int i=0; i<T_list.size(); i++) {
        T_stack.push(T_list[i]);
    }

    while (T_stack.size() > 0) {
        int v = T_stack.top();
        T_stack.pop();
        if (distances[v] > r) {
            S.insert(v);
            dijkstra(graph, v, distances);
        } else {
            //cout<<"distances[v]: "<<distances[v]<<endl;
        }
    }
    return S;
}


// Returns a vector with k nodes: k centers.
set<int> find_k_centers(vector<vector<pair<int, double> > > &graph, int k, int a, int s, int e) {
    // cout<<"find_k_centers"<<endl;
    if (k == 0) {
        return set<int>();
    }
    if (k > graph.size()) {
        cout<<"INVALID INPUT | k > V"<<endl;
        cout<<"graph.size(): "<<graph.size()<<endl;
        return set<int>();
    }

    if (a == 1) {
        // Finding k centers using maximal distance-r independent set:
        // Using binary search:
        double start = 0;
        double end = 13000; // Diameter of earth for max distance in Kilometers.
        double mid = (start+end)/2;
        set<int> k_centers;
        double max_distance_from_k_centers = -1;
        while(start<=end) {
            cout<<"start: "<<start<<endl;
            cout<<"end: "<<end<<endl;
            cout<<"mid: "<<mid<<endl;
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
            cout<<"-----"<<endl;
        }
        cout<<"Best (minimized) maximum distance from k centers is: "<<max_distance_from_k_centers<<endl;
        // If the set is smaller than k. We add extra elements. If can only improve the answer.
        for (int i=0; i<graph.size() && k_centers.size()<k; i++) {
            k_centers.insert(i);
        }
        return k_centers;
    }
    return set<int>(); // This is a placeholder. We can add more algorithms here.
}

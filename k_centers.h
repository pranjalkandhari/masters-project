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

set<int> find_maximal_distance_r_independent_set(vector<vector<pair<int, double> > > &graph, double r, bool compute_starting_point = false) {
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
    
    if (compute_starting_point) {
        // Logic to find good starting point: Randomly try for a center of the whole graph as a starting point.
        int dijistra_tries = 3;
        double min_max_distance = numeric_limits<double>::max();
        int starting_point = 0;
        while (dijistra_tries--) {
            std::uniform_int_distribution<std::size_t> dist(0, T_list.size() - 1);
            std::size_t random_index = dist(rng);
            vector<double> start_point_distances(graph.size(), numeric_limits<double>::max());
            dijkstra(graph, random_index, start_point_distances);
            double max_distance = 0;
            for (int i=0; i<start_point_distances.size(); i++) {
                if (start_point_distances[i] > max_distance) {
                    max_distance = start_point_distances[i];
                }
            }
            if (max_distance < min_max_distance) {
                min_max_distance = max_distance;
                starting_point = random_index;
            }
        }
        // Put the starting point on the start of the T list:
        T_list[starting_point] = T_list[0];
        T_list[0] = starting_point;
        // cout<<"****************"<<endl;
        // cout<<"starting_point: "<<starting_point<<endl;
    }
    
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
            // cout<<"start: "<<start<<endl;
            // cout<<"end: "<<end<<endl;
            // cout<<"mid: "<<mid<<endl;
            mid = (start+end)/2;
            bool compute_starting_point = false;
            if (s == 2) {
                compute_starting_point = true;
            }
            set<int> maximal_distance_r_independent_set = find_maximal_distance_r_independent_set(graph, mid, compute_starting_point);
            if (maximal_distance_r_independent_set.size() <= k) {
                //cout<<"maximal_distance_r_independent_set.size(): "<<maximal_distance_r_independent_set.size()<<endl;
                max_distance_from_k_centers = mid;
                k_centers = maximal_distance_r_independent_set;
                end = mid - 1;
            } else {
                start = mid + 1;
            }
            //cout<<"-----"<<endl;
        }
        //cout<<"Best (minimized) maximum distance from k centers is: "<<max_distance_from_k_centers<<endl;
        // If the set is smaller than k. We add extra elements. If can only improve the answer.
        if (e == 1) {
            // Here we just add the numbers sequencially
            for (int i=0; i<graph.size() && k_centers.size()<k; i++) {
                k_centers.insert(i);
            }
        } else if (e == 2 && k_centers.size() < k) {
            // Here we use the remaining nodes with in the order of distances (highest to lowest) from the centers
            vector<double> distances_from_centers(graph.size(), numeric_limits<double>::max());
            for (int center: k_centers) {
                dijkstra(graph, center, distances_from_centers);
            }
            
            // Now we have our vector with distances from the center.
            // We sort the nodes on the basis of distance in decending order
            std::vector<int> nodes(distances_from_centers.size());
            // Fill with node indices: 0, 1, 2, ...
            std::iota(nodes.begin(), nodes.end(), 0);
            // Sort nodes based on corresponding distances, descending order
            std::sort(nodes.begin(), nodes.end(), [&](int a, int b) {
                return distances_from_centers[a] > distances_from_centers[b];
            });

            // Now we fill our k_centers with the nodes in decending order of distance:
            for (int i=0; i<nodes.size() && k_centers.size()<k; i++) {
                k_centers.insert(nodes[i]);
            }
        }
        
        return k_centers;
    } else if (a == 2) {
        // Gonzalez's ALgorithm
    }
    return set<int>(); // This is a placeholder. We can add more algorithms here.
}

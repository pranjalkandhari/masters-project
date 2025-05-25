#include <bits/stdc++.h>
#include "common_functions.h"
using namespace std;


// find_maximal_distance_r_independent_set: Returns a set of nodes such that the distance between any two nodes is greater than r.
set<int> find_maximal_distance_r_independent_set(vector<vector<pair<int, double> > > &graph, double r, bool compute_starting_point = false);

// k_centers_using_mdri: uses Maximal distance-r independent set to find k centers.
set<int> k_centers_using_mdri(vector<vector<pair<int, double> > > &graph, int k, int s);


set<int> find_maximal_distance_r_independent_set(vector<vector<pair<int, double> > > &graph, double r, bool compute_starting_point) {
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
        // If compute_starting_point is true, we find a better starting node instead of choosing one randomly.
        int starting_point = find_good_starting_node(graph);
        // Put the starting point on the start of the T list:
        T_list[starting_point] = T_list[0];
        T_list[0] = starting_point;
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
        }
    }
    return S;
}


set<int> k_centers_using_mdri(vector<vector<pair<int, double> > > &graph, int k, int s) {
    // Finding k centers using maximal distance-r independent set.
    // Our aim is to find the maximum r such that the size of the r-independent set is <= k.
    // Using binary search:
    double start = 0;
    double end = 13000; // Diameter of earth for max distance in Kilometers.
    double mid = (start+end)/2;
    
    set<int> k_centers;
    double max_distance_from_k_centers = -1;
    while(start<=end) {
        mid = (start+end)/2;
        
        bool compute_starting_point = false;
        if (s == 2) {
            compute_starting_point = true;
        }
        
        set<int> maximal_distance_r_independent_set = find_maximal_distance_r_independent_set(graph, mid, compute_starting_point);
        if (maximal_distance_r_independent_set.size() <= k) {
            max_distance_from_k_centers = mid;
            k_centers = maximal_distance_r_independent_set;
            end = mid - 1;
        } else {
            start = mid + 1;
        }
    }
    return k_centers;
}

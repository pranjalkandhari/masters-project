#include <bits/stdc++.h>
#include "dijkstra.h"
using namespace std;


set<int> find_maximal_distance_r_independent_set(vector<vector<pair<int, double> > > &graph, double r, bool compute_starting_point = false) {
    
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
    // Finding k centers using maximal distance-r independent set:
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
#include <bits/stdc++.h>
#include "common_functions.h"
using namespace std;

set<int> gonzalez_algorithm(vector<vector<pair<int, double> > > &graph, int k, int s) {
    // Finding k centers using Gonzalez's ALgorithm:
    int starting_point = 0;

    // Random number generation setup:
    random_device rd;  // Seed source
    mt19937 gen(rd()); // Mersenne Twister RNG
    uniform_int_distribution<> dist(0, graph.size() - 1);

    if (s == 1) {
        // Using radnom index.
        starting_point = dist(gen);
    } else if (s == 2) {
        starting_point = find_good_starting_node(graph);
    }

    // Adding starting node to k_centers:
    set<int> k_centers;
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances
    
    int new_center = starting_point;
    while (k_centers.size() < k) {
        k_centers.insert(new_center);
        dijkstra(graph, new_center, distances);
        // Finding max distance node for new center:
        double max_distance = -1;
        int furthest_node = -1;
        for (int i=0; i<distances.size(); i++) {
            if (distances[i] > max_distance) {
                max_distance = distances[i];
                furthest_node = i;
            }
        }
        new_center = furthest_node;
    }
    return k_centers;
}

#include <bits/stdc++.h>
#include "dijkstra.h"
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
        // Finding a good starting point: a good center:
        int dijistra_tries = 3;
        double min_max_distance = numeric_limits<double>::max();
        while (dijistra_tries--) {
            int random_index = dist(gen);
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

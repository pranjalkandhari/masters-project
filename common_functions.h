
#pragma once
#include <bits/stdc++.h>
using namespace std;


// dijkstra implements the Dijkstra's algorithm.
void dijkstra(vector<vector<pair<int, double> > > &graph, int src, vector<double> &distances);

// find_good_starting_node finds a node that might be a good candidate to include in the k-centers.
int find_good_starting_node (vector<vector<pair<int, double> > > &graph);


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


int find_good_starting_node (vector<vector<pair<int, double> > > &graph) {
    // Random number generation setup:
    random_device rd;  // Seed source
    mt19937 gen(rd()); // Mersenne Twister RNG
    uniform_int_distribution<> dist(0, graph.size() - 1);
    
    int dijkstra_tries = 3;
    int starting_point = 0;
    double min_max_distance = numeric_limits<double>::max();
    
    while (dijkstra_tries--) {
        std::uniform_int_distribution<std::size_t> dist(0, graph.size() - 1);
        std::size_t random_index = dist(gen);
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
    return starting_point;
}

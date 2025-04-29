#include <bits/stdc++.h>
#define ll double

using namespace std;

void dijkstra(vector<vector<pair<int, double> > > graph, int src, vector<double> &distances) {
    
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


void printDistances(const vector<double> &distances) {
    for (double d : distances) {
        if (d == numeric_limits<double>::infinity())
            cout << "INF ";
        else
            cout << d << " ";
    }
    cout << endl;
}

int find_bucket_index(double distance, double alpha, int B = -1) {
    // B: Number of buckets.
    // B == -1 for 1st time when we do not know the number of buckets.
    if (distance == numeric_limits<double>::max() && B != -1) {
        return B;
    }
    double log_distance_base_alpha = log(distance)/log(alpha);
    int bucket_index = static_cast<int>(ceil(log_distance_base_alpha));
    return bucket_index;
}

int main() {

    double epsilon = 0.02;
    double alpha = 1 + (0.5*epsilon); // alpha = 1 + (0.5*epsilon). For a 2*alpha = 2.02 approximation.
    
    cout<<"alpha: "<<alpha<<endl;

    cout<<"numeric_limits<double>::max(): "<<numeric_limits<double>::max()<<endl;

    cout<<"Max possible bucket size: "<<find_bucket_index(numeric_limits<double>::max(), alpha)<<endl;

    unordered_set<int> s;
    for (int i=1; i<100; i++) {
        s.insert(i);
    }

    for (int element: s) {
        cout<<element<<endl;
    }

    // Test case 1: Single node, no edges
    // {
    //     vector<vector<pair<int, double> > > graph(1);
    //     vector<double> distances(1, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 2: Two nodes, one edge
    // {
    //     vector<vector<pair<int, double> > > graph(2);
    //     graph[0].push_back({1, 5.0}); // Edge from 0 to 1 with weight 5.0
    //     vector<double> distances(2, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 3: Three nodes, bidirectional edges
    // {
    //     vector<vector<pair<int, double> > > graph(3);
    //     graph[0].push_back({1, 2.0}); // Edge from 0 to 1 with weight 2.0
    //     graph[1].push_back({0, 2.0}); // Edge from 1 to 0 with weight 2.0
    //     graph[1].push_back({2, 3.0}); // Edge from 1 to 2 with weight 3.0
    //     graph[2].push_back({1, 3.0}); // Edge from 2 to 1 with weight 3.0
    //     vector<double> distances(3, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 4: Disconnected graph
    // {
    //     vector<vector<pair<int, double> > > graph(4);
    //     graph[0].push_back({1, 1.0});
    //     graph[2].push_back({3, 4.0});
    //     vector<double> distances(4, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 5: Fully connected graph
    // {
    //     vector<vector<pair<int, double> > > graph(3);
    //     graph[0].push_back({1, 1.0});
    //     graph[0].push_back({2, 4.0});
    //     graph[1].push_back({0, 1.0});
    //     graph[1].push_back({2, 2.0});
    //     graph[2].push_back({0, 4.0});
    //     graph[2].push_back({1, 2.0});
    //     vector<double> distances(3, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 6: Large weights
    // {
    //     vector<vector<pair<int, double> > > graph(3);
    //     graph[0].push_back({1, 100000.0});
    //     graph[1].push_back({2, 500000.0});
    //     vector<double> distances(3, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 8: No edges
    // {
    //     vector<vector<pair<int, double> > > graph(5); // 5 nodes, no edges
    //     vector<double> distances(5, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 9: Single path
    // {
    //     vector<vector<pair<int, double> > > graph(4);
    //     graph[0].push_back({1, 1.0});
    //     graph[1].push_back({2, 2.0});
    //     graph[2].push_back({3, 3.0});
    //     vector<double> distances(4, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // // Test case 10: Multiple paths to the same node
    // {
    //     vector<vector<pair<int, double> > > graph(4);
    //     graph[0].push_back({1, 1.0});
    //     graph[0].push_back({2, 5.0});
    //     graph[1].push_back({2, 1.0});
    //     graph[2].push_back({3, 2.0});
    //     graph[1].push_back({3, 4.0});
    //     vector<double> distances(4, numeric_limits<double>::infinity());
    //     dijkstra(graph, 0, distances);
    //     printDistances(distances);
    // }

    // auto cmp = [](const pair<int, double>& a, const pair<int, double>& b) {
    //     return a.second > b.second;
    // };

    // // Create a priority_queue with the lambda comparator.
    // priority_queue<
    //     pair<int, double>,
    //     vector<pair<int, double>>,
    //     decltype(cmp)
    // > pq(cmp);

    // // Add elements to the priority_queue
    // pq.push({1, 3.5});
    // pq.push({2, 1.2});
    // pq.push({3, 4.0});
    // pq.push({4, 2.8});

    // cout << "Top element (min by second value): (" 
    //      << pq.top().first << ", " << pq.top().second << ")" << endl;

    // while (!pq.empty()) {
    //     auto node = pq.top();
    //     cout << "(" << node.first << ", " << node.second << ")" << endl;
    //     pq.pop();
    // }

    return 0;
}


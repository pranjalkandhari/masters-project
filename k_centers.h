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
        } else {
            //cout<<"distances[v]: "<<distances[v]<<endl;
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
        if (furthest_node == -1 || furthest_node == new_center) {
            cout<<"**********************"<<endl;
            cout<<"furthest_node: "<<furthest_node<<endl;
            cout<<"new_center: "<<new_center<<endl;
        }
        new_center = furthest_node;
    }
    return k_centers;
}


void augmented_dijkstra(vector<vector<pair<int, double> > > &graph, int src, vector<double> &distances, 
    vector<vector<int>> &buckets, double alpha, int B, vector<pair<int, int>> node_bucket_register) {
    // Buckets: vector of buckets.    
    // Bucket: 1 bucket is a set of all nodes at log (base alpha) (distance)
}

int find_bucket_index(double distance, double alpha, int B = -1) {
    // B: Number of buckets.
    // B == -1 for 1st time when we do not know the number of buckets.
    if (distance == numeric_limits<double>::max() && B != -1) {
        return B-1;
    }
    cout<<"distance: "<<distance<<endl;
    cout<<"log(distance): "<<log(distance)<<endl;
    cout<<"log(alpha): "<<log(alpha)<<endl;
    double log_distance_base_alpha = log(distance)/log(alpha);
    int bucket_index = static_cast<int>(ceil(log_distance_base_alpha));
    return bucket_index;
}

set<int> alpha_approximate_gonzalez_algorithm(vector<vector<pair<int, double> > > &graph, int k, int s) {
    // double epsilon = 0.2; // epsilon = 0.2 for alpha = 1.1.
    // double alpha = 1 + (0.5*epsilon); // alpha = 1 + (0.5*epsilon). For a 2*alpha = 2.2 approximation of k-centers problem.
    double alpha = 1.1;
    if (s == 2) {
        alpha = 1.01;
    }
    cout<<"alpha: "<<alpha<<endl;
    double epsilon = 2*(alpha-1);
    cout<<"episilon: "<<epsilon<<endl;

    // Finding the upper bound on max distance in the graph:
    vector<double> distances_for_upper_bound(graph.size(), numeric_limits<double>::max()); // Array of distances
    dijkstra(graph, 0, distances_for_upper_bound);
    double max_distance_from_0 = 0;
    for (int i=0; i<distances_for_upper_bound.size(); i++) {
        if (distances_for_upper_bound[i] > max_distance_from_0) {
            max_distance_from_0 = distances_for_upper_bound[i];
        }
    }
    double upper_bound_distance = (2*max_distance_from_0);

    cout<<"upper_bound_distance: "<<upper_bound_distance<<endl;

    // B: Number of buckets
    int B = find_bucket_index(upper_bound_distance, alpha) + 2;
    // There is 1 extra bucket at the end to store the node at infinite (numeric_limits<double>::max()) distance.

    // Now we create an vector of B buckets.
    // Single bucket is an array (vector). 
    // To remove an element from a bucket (vector) we choose a random element, swap with the last element and pop_back().
    // So adding and removing elements are O(1) operations.
    vector<vector<int>> buckets(B);
    cout<<"B: "<<B<<endl;

    vector<pair<int, int>> node_bucket_register(graph.size()); // node -> (bucket_number, position in bucket).

    // Filling all elements in the last (Bth) bucket since all elements are at distance infinity right now:
    for (int i=0; i<graph.size(); i++) {
        buckets[B-1].push_back(i);
        node_bucket_register[i] = make_pair(B-1, i);
    }

    set<int> k_centers; // set S: set of k centers.
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances
    int b_max = B-1;

    while (k_centers.size() < k) {

        // Setting b_max to last (furthest) non-empty bucket.
        while (buckets[b_max].size() == 0) {
            b_max--;
        }

        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distrib(0, buckets[b_max].size() - 1);
        int random_index = distrib(gen);

        int v = buckets[b_max][random_index];
        k_centers.insert(v);
        augmented_dijkstra(graph, v, distances, buckets, alpha, B, node_bucket_register);
    }

    return set<int>();
}


// Returns a vector with k nodes: k centers.
set<int> find_k_centers(vector<vector<pair<int, double> > > &graph, int k, int a, int s) {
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
        return k_centers_using_mdri(graph, k, s);
    } else if (a == 2) {
        return gonzalez_algorithm(graph, k, s);
    } if (a == 3) {
        return alpha_approximate_gonzalez_algorithm(graph, k, s);
    }
    return set<int>();
}

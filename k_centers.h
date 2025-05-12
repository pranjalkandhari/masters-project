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
        new_center = furthest_node;
    }
    return k_centers;
}


int find_bucket_index(double distance, double alpha, int B = -1) {
    // B: Number of buckets.
    // B == -1 for 1st time when we do not know the number of buckets.
    if (distance == numeric_limits<double>::max() && B != -1) {
        return B-1;
    }
    if (distance == 0) {
        return 0;
    }
    // cout<<"distance: "<<distance<<endl;
    // cout<<"log(distance): "<<log(distance)<<endl;
    // cout<<"log(alpha): "<<log(alpha)<<endl;
    double log_distance_base_alpha = log(distance)/log(alpha);
    int bucket_index = static_cast<int>(ceil(log_distance_base_alpha));
    return bucket_index;
}


class Bucket {
private:
    static vector<pair<int,int>> node_bucket_register;
    vector<int> nodes;
    const int bucket_id;
public:

    Bucket(int id) : bucket_id(id) {}

    static void initialize_node_register(int n) {
        for (int i = 0; i < n; ++i) {
            node_bucket_register.push_back({-1, -1});
        }
    }

    static pair<int, int> get_node_position (int node) {
        return node_bucket_register[node];
    }

    // Removes node on the given index and returns the removed node. =
    int remove_node (int node_index) {
        
        int n = nodes.size();
        if (n <=0 ) {
            cout<<"ERROR nodes is empty"<<endl;
        }
        assert(n>0);
        int node_to_remove = nodes[node_index];
        nodes[node_index] = nodes[n-1]; // Putting last element on the index to be removed.
        int node_to_update = nodes[node_index];
        node_bucket_register[node_to_update] = {bucket_id, node_index};
        nodes.pop_back(); // Removing the last element.
        node_bucket_register[node_to_remove] = {-1, -1};
        return node_to_remove;
    }
    
    // This function removes a random element from the bucket are returns the removed lement.
    int remove_random_node () {
        assert(nodes.size() > 0);
        int n = nodes.size();

        // Getting random index:
        static std::random_device rd;
        static std::mt19937 gen(rd());  // Mersenne Twister engine
        // Define the distribution: range 0 to n-1
        std::uniform_int_distribution<> dis(0, n - 1);
        int random_index = dis(gen);  // get random index

        // Removing element on random index:  
        return remove_node(random_index);
    }

    void add_node (int node) {
        nodes.push_back(node);
        int n = nodes.size();
        node_bucket_register[node] = {bucket_id, n - 1};
    }

    int size() {
        return nodes.size();
    }

    int get_node_on_index(int index) {
        return nodes[index];
    }
};
vector<pair<int, int>> Bucket::node_bucket_register;


void change_bucket(vector<Bucket> &buckets, int node, int new_bucket_id) {
    pair<int, int> current_position = Bucket::get_node_position(node);
    int current_bucket_id = current_position.first;
    int current_index = current_position.second;

    if (current_bucket_id == -1 || current_index == -1) {
        cout << "ERROR: Node " << node << " is not in any bucket." << endl;
        return;
    }

    // Remove the node from its current bucket
    buckets[current_bucket_id].remove_node(current_index);

    // Add the node to the new bucket
    buckets[new_bucket_id].add_node(node);
}

void augmented_dijkstra(vector<vector<pair<int, double> > > &graph, int src, vector<double> &distances, 
    vector<Bucket> &buckets, double alpha, int B) {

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
            int v = smallest_node.first;
            
            // Now add neighbours of the smallest node to set B priority queue:
            for (int i=0; i<graph[smallest_node.first].size(); i++) {
                if ( set_A.find(graph[smallest_node.first][i].first) == set_A.end()) {
                    set_B_pq.push(make_pair(graph[smallest_node.first][i].first, smallest_node.second + graph[smallest_node.first][i].second));
                }
            }

            // Adjusting buckets of v:          
            // Removing v from it's old bucket.
            pair<int, int> old_v_position = Bucket::get_node_position(v);
            int old_v_bucket = old_v_position.first;
            int old_v_index = old_v_position.second;
            assert(old_v_bucket != -1 && old_v_index != -1);
            buckets[old_v_bucket].remove_node(old_v_index);

            // Adding v to it's new bucket based on updated distance.
            int new_bucket = find_bucket_index(distances[v], alpha, B);
            buckets[new_bucket].add_node(v);
        } else {
            // The smallest node is already in set A.
        }
    }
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
    // To remove an element from a bucket (vector) we choose a random element, swap with the last element and popback().
    // So adding and removing elements are O(1) operations.
    vector<Bucket> buckets;
    Bucket::initialize_node_register(graph.size());  // Initializes node_bucket_register with size = number of nodes.

    // Initializing buckets:
    for (int bucket_id=0; bucket_id<B; bucket_id++) {
        Bucket new_bucket(bucket_id);
        buckets.push_back(new_bucket);
    }

    // Putting all nodes in the last bucket:
    for (int node=0; node<graph.size(); node++) {
        buckets[B-1].add_node(node);
    }
    cout<<"B: "<<B<<endl;

    // This loop insures node has bucket/position = -1 in the begining.
    for (int node=0; node<graph.size(); node++) {
        pair<int, int> node_position = Bucket::get_node_position(node);
        if (node_position.first == -1 || node_position.second == -1) {
            cout<<"ERROR initializing bucket"<<endl;
            return set<int>();
        }
    }

    set<int> k_centers; // set S: set of k centers.
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances
    int b_max = B-1;
    int maximum_b_max = -1;
    int b_max_update_ctr = 0;
    while (k_centers.size() < k) {
        // Setting b_max to last (furthest) non-empty bucket.
        while (buckets[b_max].size() == 0) {
            b_max--;
        }
        int v = buckets[b_max].remove_random_node();
        buckets[0].add_node(v);
        k_centers.insert(v);
        augmented_dijkstra(graph, v, distances, buckets, alpha, B);
    }

    return set<int>();
}

// Returns a vector with k nodes: k centers.
set<int> find_k_centers(vector<vector<pair<int, double> > > &graph, int k, int a, int s) {
    cout<<"find_k_centers"<<endl;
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

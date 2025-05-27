#include <bits/stdc++.h>
namespace fs = std::filesystem;
#define ll long long
using namespace std;

int NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS = 1;

double haversine(double lat1, double lon1, double lat2, double lon2);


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


int find_bucket_index(double distance, double alpha, int B = -1) {
    // B: Number of buckets.
    // B == -1 for 1st time when we do not know the number of buckets.
    if (distance == numeric_limits<double>::max() && B != -1) {
        return B-1;
    }
    double log_distance_base_alpha = log(distance)/log(alpha);
    int bucket_index = static_cast<int>(ceil(log_distance_base_alpha));
    return bucket_index;
}


class bucket {
private:
    static vector<pair<int,int>> node_bucket_register;
    vector<int> nodes;
    const int bucket_id;
public:

    bucket(int id) : bucket_id(id) {}

    static void initialize_node_register(int n) {
        for (int i = 0; i < n; ++i) {
            node_bucket_register.push_back({-1,-1});
        }
    }

    static pair<int, int> get_node_position (int node) {
        return node_bucket_register[node];
    }


    // Removes node on the given index and returns the removed node. =
    int remove_node (int node_index) {
        int n = nodes.size();
        int node_to_remove = nodes[node_index];
        nodes[node_index] = nodes[n-1]; // Putting last element on the index to be removed.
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
};
vector<pair<int, int>> bucket::node_bucket_register;


void augmented_dijkstra(vector<vector<pair<int, double> > > &graph, int src, vector<double> &distances, 
    vector<bucket> &buckets, double alpha, int B) {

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

            // Adjusting buckets of v:
            int v = smallest_node.first;
            // Removing v from it's old bucket.
            pair<int, int> old_v_position = bucket::get_node_position(v);
            int old_v_bucket = old_v_position.first;
            int old_v_index = old_v_position.second;
            if (old_v_bucket == -1 || old_v_index == -1) {
                cout<<"ERROR: Invalid position returned"<<endl;
            }
            assert(old_v_bucket != -1);
            assert(old_v_index != -1);
            buckets[old_v_bucket].remove_node(old_v_index);

            // Adding v to it's new bucket based on updated distance.
            int new_bucket = find_bucket_index(distances[v], alpha, B);
            buckets[new_bucket].add_node(v);
        } else {
            // The smallest node is already in set A.
        }
    }
}


int main() {
    string path = "data/road_networks/";
    vector<string> graph_files;

    try {
        for (const auto &entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                graph_files.push_back(entry.path().filename().string());
            }
        }

        // Sort file names alphabetically
        sort(graph_files.begin(), graph_files.end());

        // Print sorted file names
        // cout << "Sorted .txt files:\n";
        // for (const auto &file : graph_files) {
        //     cout << file << endl;
        // }
    } catch (const fs::filesystem_error &e) {
        cerr << "Error: " << e.what() << endl;
    }


    int file_ctr = 1;
    for (string file: graph_files) {
        // Running the both dijkstra function for 1 graph.
        // Input:
        if (file_ctr > 1) {
            break;
        }
        file_ctr++;
        string file_path = path + file;
        cout<<"file: "<<file<<endl;
        freopen(file_path.c_str(), "r", stdin);
        int V,E;
        cin>>V>>E;
        // cout<<"V: "<<V<<endl;
        // cout<<"E: "<<E<<endl;
        map<int, pair<double, double> > vertex_coordinate_map;
        // Inputing the vertices with their coordinates
        for (int i=0; i<V; i++) {
            int id;
            double latitude, longitude;
            cin>>id>>latitude>>longitude;
            vertex_coordinate_map[id] = make_pair(latitude, longitude);
        }

        // Inputing the edges:
        vector<vector<pair<int,double> > > graph(V, vector<pair<int,double> >());
        set<pair<int, int> > edge_list;
        for (int i=0; i<E; i++) {
            int a,b;
            cin>>a>>b;

            double lat1 = vertex_coordinate_map[a].first;
            double lon1 = vertex_coordinate_map[a].second;
            double lat2 = vertex_coordinate_map[b].first;
            double lon2 = vertex_coordinate_map[b].second;

            // Weight is the Euclidean distance between 2 points.
            double weight = haversine(lat1, lon1, lat2, lon2); // Distance in kilometers.
            weight *= 1000;
            
            graph[a].push_back(make_pair(b, weight));
            graph[b].push_back(make_pair(a, weight));
            
            // Ordering a and b and adding edge to the edge list:
            if (a > b) {
                int temp = a;
                a = b;
                b = temp;
            }
            edge_list.insert(make_pair(a,b));
        }

        for (int try_index = 1; try_index <= NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS; try_index++) {
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> distrib(0, graph.size() - 1);
            int src = distrib(gen);
            
            // Calling dijkstra
            vector<double> distances1(graph.size(), numeric_limits<double>::max());
            dijkstra(graph, src, distances1);
            
            // Calling augmented dijkstra:
            vector<double> distances2(graph.size(), numeric_limits<double>::max());
            double alpha = 1.1;
            vector<double> distances_for_upper_bound(graph.size(), numeric_limits<double>::max()); // Array of distances
            dijkstra(graph, 0, distances_for_upper_bound);
            double max_distance_from_0 = 0;
            for (int i=0; i<distances_for_upper_bound.size(); i++) {
                if (distances_for_upper_bound[i] > max_distance_from_0) {
                    max_distance_from_0 = distances_for_upper_bound[i];
                }
            }
            double upper_bound_distance = (2*max_distance_from_0);
            int B = find_bucket_index(upper_bound_distance, alpha) + 2;
            
            vector<bucket> buckets;
            bucket::initialize_node_register(graph.size());  // Initializes node_bucket_register with size = number of nodes.

            // Initializing buckets:
            for (int bucket_id=0; bucket_id<B; bucket_id++) {
                bucket new_bucket(bucket_id);
                buckets.push_back(new_bucket);
            }

            // Putting all nodes in the last bucket:
            for (int node=0; node<graph.size(); node++) {
                buckets[B-1].add_node(node);
            }

            augmented_dijkstra(graph, src, distances2, buckets, alpha, B);

            // Comparing distances1 and distances2:
            bool match = true;
            for (int i=0; i<graph.size(); i++) {
                if (distances1[i] != distances2[i]){
                    match = false;
                    cout<<"MISMATCH"<<endl;
                    cout<<"distances1[i]: "<<distances1[i]<<endl;
                    cout<<"distances2[i]: "<<distances2[i]<<endl;
                    break;
                }
            }
        }
    }
}


double haversine(double lat1, double lon1, double lat2, double lon2) {
    // This function is taken from GFG: https://www.geeksforgeeks.org/haversine-formula-to-find-distance-between-two-points-on-a-sphere/
    // distance between latitudes
    // and longitudes
    double dLat = (lat2 - lat1) *
                    M_PI / 180.0;
    double dLon = (lon2 - lon1) * 
                    M_PI / 180.0;

    // convert to radians
    lat1 = (lat1) * M_PI / 180.0;
    lat2 = (lat2) * M_PI / 180.0;

    // apply formulae
    double a = pow(sin(dLat / 2), 2) + 
                pow(sin(dLon / 2), 2) * 
                cos(lat1) * cos(lat2);
    double rad = 6371;
    double c = 2 * asin(sqrt(a));
    return rad * c;
}

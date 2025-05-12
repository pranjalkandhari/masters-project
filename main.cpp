#include <bits/stdc++.h>
#include "k_centers.h"
namespace fs = std::filesystem;
#define ll long long
using namespace std;

double haversine(double lat1, double lon1, double lat2, double lon2);

void generate_output_file(map<int, pair<double, double> > &vertex_coordinate_map, set<int> &k_centers, string output_file_path, 
    set<pair<int, int>> &edge_list, long long time_in_ms, double max_distance_from_centers, int max_distance_center, vector<double> &distances,
    bool generate_only_meta_data = false, string meta_data_file_name = "");

pair<double, double> find_average_and_median_distance(vector<double> local_distances);

// Algorithms, 1: mdri, 2: Gonzalez algorithm
set<int> set_of_a = {3};

// Starting point of the algorithm, 1: random, 2:
set<int> set_of_s = {1,2};

// Ending extra node addition. 1: Sequential, 2:
set<int> set_of_e = {1,2};

// Set of k values
set<int> set_of_k = {1, 2, 5, 10, 20, 50, 100, 200, 500, 1000};
// set<int> set_of_k = {1, 2};

int NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS = 1;

string VISUALIZING_APP_OUTPUTS_PATH = "visualising_app/outputs/";

string META_DATA_OUTPUT_FILE = "visualising_app/meta_data.txt";

bool FIND_MAX_DISTANCE = true; // This runs dijkstra k times.

bool GENERATE_OUTPUT = true;

int main() {
    string path = "data/road_networks/";
    vector<string> graph_files;

    ofstream meta_out_file(META_DATA_OUTPUT_FILE);

    if (!meta_out_file.is_open()) {
        std::cerr << "Error opening file: " << META_DATA_OUTPUT_FILE << std::endl;
        return 1;
    }

    try {
        for (const auto &entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                graph_files.push_back(entry.path().filename().string());
            }
        }

        // Sort file names alphabetically
        sort(graph_files.begin(), graph_files.end());

        // Print sorted file names
        cout << "Sorted .txt files:\n";
        for (const auto &file : graph_files) {
            cout << file << endl;
        }
    } catch (const fs::filesystem_error &e) {
        cerr << "Error: " << e.what() << endl;
    }



    for (string file: graph_files) {
        for (int a: set_of_a) {
            for (int s: set_of_s) {
                for (int k: set_of_k) {
                    cout<<"k: "<<k<<endl;
                    // Running the algorithm for 1 graph.
                    // Input:
                    string file_path = path + file;
                    cout<<"file: "<<file<<endl;
                    freopen(file_path.c_str(), "r", stdin);
                    int V,E;
                    cin>>V>>E;
                    if (V <=k ) {
                        continue;
                    }
                    cout<<"V: "<<V<<endl;
                    cout<<"E: "<<E<<endl;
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
        
                    // Now our graph and vertex_coordinate_map are ready.
                    
                    // Calling find_k_centers with execution time calculation:
                    set<int> k_centers;
                    double max_distance = -1;
                    int max_distance_center = -1;
                    chrono::milliseconds duration;
                    vector<double> distances(graph.size(), numeric_limits<double>::max());
                    
                    double minimum_max_distance = numeric_limits<double>::max();
                    double avg_max_distance = 0;
                    
                    for (int random_call_index=1; random_call_index<=NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS; random_call_index++) {
                        
                        auto start = chrono::high_resolution_clock::now();
                        set<int> local_original_k_centers = find_k_centers(graph, k, a, s);
                        set<int> local_k_centers = local_original_k_centers;

                        // Adding remaing nodes sequencially:
                        for (int i=0; i<graph.size() && local_k_centers.size()<k; i++) {
                            local_k_centers.insert(i);
                        }
                        //cout<<"local_k_centers.size(): "<<local_k_centers.size()<<endl;
                        auto end = chrono::high_resolution_clock::now();
                        chrono::milliseconds local_duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                        //cout<<"Execution time: "<<local_duration.count()<<" ms."<<endl;
            
                        vector<double> local_distances(graph.size(), numeric_limits<double>::max());
                        double local_max_distance = -1;
                        int local_max_distance_center = -1;
                        if (FIND_MAX_DISTANCE) {
                            for (int center: local_k_centers) {
                                dijkstra(graph, center, local_distances);
                            }
                            for (int i=0; i<local_distances.size(); i++) {
                                if (local_distances[i] > local_max_distance) {
                                    local_max_distance = local_distances[i];
                                    local_max_distance_center = i;
                                }
                            }
                        }
                        pair<double, double> avg_median_distances = find_average_and_median_distance(local_distances);
                        meta_out_file<<"file = "<<file<<"\n";
                        meta_out_file<<"V = "<<V<<"\n";
                        meta_out_file<<"E = "<<E<<"\n";
                        meta_out_file<<"a = "<<a<<"\n";
                        meta_out_file<<"s = "<<s<<"\n";
                        meta_out_file<<"e = 1"<<"\n";
                        meta_out_file<<"k = "<<k<<"\n";
                        meta_out_file<<"random_call_index = "<<random_call_index<<"\n";
                        meta_out_file<<"time_in_ms = "<<local_duration.count()<<"\n";
                        meta_out_file<<"max_distance_from_centers = "<<local_max_distance<<"\n";
                        meta_out_file<<"max_distance_center = "<<local_max_distance_center<<"\n";
                        meta_out_file<<"average_distance = "<<avg_median_distances.first<<"\n";
                        meta_out_file<<"median_distance = "<<avg_median_distances.second<<"\n";
                        meta_out_file<<"==============================="<<"\n";


                        // No we have local_max_distance:
                        if (local_max_distance < minimum_max_distance) {
                            minimum_max_distance = local_max_distance;
                            k_centers = local_original_k_centers;
                            max_distance = minimum_max_distance;
                            max_distance_center = local_max_distance_center;
                            distances = local_distances;
                            duration = local_duration;
                        }
                        avg_max_distance += local_max_distance;
                    }
                    
                    avg_max_distance /= NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS;
                    cout<<"max_distance: "<<max_distance<<endl;
                    cout<<"max_distance_center: "<<max_distance_center<<endl;
                    cout<<"avg_max_distance: "<<avg_max_distance<<endl;
                    string filename = file;
                    string extension = "";
                    string new_file_name = "";
                    size_t last_dot = filename.find_last_of('.');
        
                    if (last_dot != std::string::npos) {
                        new_file_name = filename.substr(0, last_dot);
                        extension = filename.substr(last_dot, filename.size());
                    }

                    set<int> original_k_centers = k_centers;
                    string original_new_file_name = new_file_name;

                    for (int e: set_of_e) {
                        k_centers = original_k_centers;
                        new_file_name = original_new_file_name;
                        new_file_name = new_file_name + 
                        "_a" + to_string(a) +  
                        "_s" + to_string(s) + 
                        "_e" + to_string(e) + 
                        "_k" + to_string(k)
                        + extension;

                        if (e == 1) {
                            // Here we just add the numbers sequencially
                            for (int i=0; i<graph.size() && k_centers.size()<k; i++) {
                                k_centers.insert(i);
                            }
                            generate_output_file(vertex_coordinate_map, k_centers, VISUALIZING_APP_OUTPUTS_PATH + new_file_name, edge_list, duration.count(), 
                            max_distance, max_distance_center, distances);
                        }
                        else if (a == 1 && e == 2 && k_centers.size() < k) {
                            // Here we use the remaining nodes with in the order of distances (highest to lowest) from the centers
                            cout<<"new_file_name: "<<new_file_name<<endl;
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

                            // Finding max distance with choosen end points:
                            vector<double> local_distances(graph.size(), numeric_limits<double>::max());
                            double local_max_distance = -1;
                            int local_max_distance_center = -1;
                            if (FIND_MAX_DISTANCE) {
                                for (int center: k_centers) {
                                    dijkstra(graph, center, local_distances);
                                }
                                for (int i=0; i<local_distances.size(); i++) {
                                    if (local_distances[i] > local_max_distance) {
                                        local_max_distance = local_distances[i];
                                        local_max_distance_center = i;
                                    }
                                }
                            }
                            generate_output_file(vertex_coordinate_map, k_centers, VISUALIZING_APP_OUTPUTS_PATH + new_file_name, edge_list, duration.count(), 
                            local_max_distance, local_max_distance_center, local_distances);

                            pair<double, double> avg_median_distances = find_average_and_median_distance(local_distances);
                            meta_out_file<<"file = "<<file<<"\n";
                            meta_out_file<<"V = "<<V<<"\n";
                            meta_out_file<<"E = "<<E<<"\n";
                            meta_out_file<<"a = "<<a<<"\n";
                            meta_out_file<<"s = "<<s<<"\n";
                            meta_out_file<<"e = 2"<<"\n";
                            meta_out_file<<"k = "<<k<<"\n";
                            meta_out_file<<"random_call_index = 1"<<"\n";
                            meta_out_file<<"time_in_ms = -1"<<"\n";
                            meta_out_file<<"max_distance_from_centers = "<<local_max_distance<<"\n";
                            meta_out_file<<"max_distance_center = "<<local_max_distance_center<<"\n";
                            meta_out_file<<"average_distance = "<<avg_median_distances.first<<"\n";
                            meta_out_file<<"median_distance = "<<avg_median_distances.second<<"\n";
                            meta_out_file<<"==============================="<<"\n";
                        }
                    }
                    cout<<"==============================="<<endl;
                }
            }
        }
        //break;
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


void generate_output_file(map<int, pair<double, double> > &vertex_coordinate_map, set<int> &k_centers, string output_file_path,
    set<pair<int, int>> &edge_list, long long time_in_ms, double max_distance_from_centers, int max_distance_center, vector<double> &distances,
    bool generate_only_meta_data, string meta_data_file_name) {

    // Output file name format: filename_a<a#>_s<s#>_e<e#>_k<k#>.txt Any name apart from this format will NOT work.

    if (!GENERATE_OUTPUT) {
        return;
    }

    ofstream outFile(output_file_path);
    if (!outFile) {
        cerr<<"Error opening file: "<<output_file_path<<endl;
        return;
    }

    double total_distance = 0;
    vector<double> distances_copy;
    for (int i=0; i<distances.size(); i++) {
        total_distance += distances[i];
        distances_copy.push_back(distances[i]);
    }

    double average_distance = 0;
    double median_distance = 0;
    if (distances.size() > 0) {
        average_distance = total_distance/distances.size();
        sort(distances_copy.begin(), distances_copy.end());
        if (distances_copy.size()%2 == 1) {
            median_distance = distances_copy[distances_copy.size()/2];
        } else {
            median_distance = (distances_copy[distances_copy.size()/2] + distances_copy[(distances_copy.size()/2)-1])/2;
        }
    }

    if (generate_only_meta_data) {
        outFile<<"file = "<<meta_data_file_name<<"\n";
    }

    outFile<<"k = "<<k_centers.size()<<"\n";
    outFile<<"V = "<<vertex_coordinate_map.size()<<"\n";
    outFile<<"E = "<<edge_list.size()<<"\n";
    outFile<<"time_in_ms = "<<time_in_ms<<"\n";
    outFile<<"max_distance_from_centers = "<<max_distance_from_centers<<"\n";
    outFile<<"max_distance_center = "<<max_distance_center<<"\n";
    outFile<<"average_distance = "<<average_distance<<"\n";
    outFile<<"median_distance = "<<median_distance<<"\n";

    if (generate_only_meta_data) {
        outFile<<"==========================\n";
        outFile.close();
        return;
    }
    

    for (int num : k_centers) {
        outFile << num << '\n';
    }
    
    for (auto vertex_coordinate_pair: vertex_coordinate_map) {
        int vertex = vertex_coordinate_pair.first;
        pair<double, double> coordinate = vertex_coordinate_pair.second;
        outFile<<vertex<<" "<<coordinate.first<<" "<<coordinate.second<<"\n";
    }

    for (pair<int, int> edge: edge_list) {
        outFile<<edge.first<<" "<<edge.second<<"\n";
    }

    outFile.close();
}


pair<double, double> find_average_and_median_distance(vector<double> local_distances) {
    double local_average_distance = 0;
    double local_median_distance = 0;
    vector<double> local_distances_copy = local_distances;
    double local_total_distance = 0;
    for (double distance: local_distances) {
        local_total_distance +=distance;
    }
    if (local_distances.size() > 0) {
        local_average_distance = local_total_distance/local_distances.size();
        sort(local_distances_copy.begin(), local_distances_copy.end());
        if (local_distances_copy.size()%2 == 1) {
            local_median_distance = local_distances_copy[local_distances_copy.size()/2];
        } else {
            local_median_distance = (local_distances_copy[local_distances_copy.size()/2] + local_distances_copy[(local_distances_copy.size()/2)-1])/2;
        }
    }
    return make_pair(local_average_distance, local_median_distance);
}

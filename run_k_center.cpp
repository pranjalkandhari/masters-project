#include <bits/stdc++.h>
#include "mdri.h"
#include "gonzalez.h"
#include "alpha_approximate_gonzalez.h"
namespace fs = std::filesystem;
#define ll long long
using namespace std;

set<int> find_k_centers(vector<vector<pair<int, double> > > &graph, int k, int a, int s);

double haversine(double lat1, double lon1, double lat2, double lon2);

void generate_output_file(map<int, pair<double, double> > &vertex_coordinate_map, set<int> &k_centers, string output_file_path, 
    set<pair<int, int>> &edge_list, long long time_in_ms, double max_distance_from_centers, int max_distance_center, vector<double> &distances,
    bool generate_only_meta_data = false, string meta_data_file_name = "");

string make_output_file_path(string file, int a, int s, int e, int k, bool return_only_file_name = false);

pair<double, int> write_metadata(vector<vector<pair<int, double> > > &graph, set<int> &local_k_centers,
    std::ofstream& meta_out_file, string file, int V, int E, int a, int s, int e, int k, 
    int random_call_index, chrono::milliseconds duration, vector<double> &distances);

pair<double, double> find_average_and_median_distance(vector<double> local_distances);

bool is_already_processed(set<string> existing_output_files, string file, int a, int s, int k) {
    string output_file_name = make_output_file_path(file, a, s, 1, k, true);

    if (a == 1) {
        string output_file_name_e2 = make_output_file_path(file, a, s, 2, k, true);
        
        if (existing_output_files.find(output_file_name) != existing_output_files.end() && 
        existing_output_files.find(output_file_name_e2) != existing_output_files.end()) {
            return true;
        } else {
            return false;
        }
    }

    if (existing_output_files.find(output_file_name) != existing_output_files.end()) {
        return true;
    }
    
    return false;
}

// Algorithms, 1: mdri, 2: Gonzalez algorithm, 3: ALpha-approximate gonazalez algorithm.
set<int> set_of_a = {1, 3};

// Starting point of the algorithm, 1: random, 2: Choosen
set<int> set_of_s = {1, 2};

// Ending extra node addition. 1: Sequential, 2. Only for mdri algorithm. Since it might return a set with less than k node.
set<int> set_of_e = {1, 2};

// Set of k values
set<int> set_of_k = {1, 2, 5, 10, 20, 50, 100, 200, 500, 1000};
// set<int> set_of_k = {1, 2};

int NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS = 10;

string VISUALIZING_APP_OUTPUTS_PATH = "visualising_app/outputs/";

string META_DATA_OUTPUT_FILE = "visualising_app/meta_data.txt";

bool FIND_MAX_DISTANCE = true; // This runs dijkstra k times.

bool GENERATE_OUTPUT = true;

int main() {

    // Finding exsiting files in the output folder:
    set<string> existing_output_files;

    for (const auto &entry : fs::directory_iterator(VISUALIZING_APP_OUTPUTS_PATH)) {
        if (entry.is_regular_file()) {
            existing_output_files.insert(entry.path().filename().string());
        }
    }

    // Printint exisiting output files:
    cout<<"EXISTING OUTPUT FILES:"<<endl;
    for (const auto &name : existing_output_files) {
        cout<<name<<'\n';
    }

    string path = "data/road_networks/";
    vector<string> graph_files;

    ofstream meta_out_file(META_DATA_OUTPUT_FILE, std::ios::app);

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
                    // Running the algorithm for 1 graph.
                    // Input:
                    string file_path = path + file;
                    cout<<"file: "<<file<<endl;

                    if (is_already_processed(existing_output_files, file, a, s, k)) {
                        cout<<"File is ALREADY PROCESSED"<<endl;
                        cout<<"===================="<<endl;
                        continue;
                    }

                    freopen(file_path.c_str(), "r", stdin);
                    int V,E;
                    cin>>V>>E;
                    if (V <=k ) {
                        continue;
                    }
                    cout<<"V: "<<V<<endl;
                    cout<<"E: "<<E<<endl;
                    
                    cout<<"Algorithm: ";
                    if (a == 1) {
                        cout<<"MDRI";
                    } else if (a == 2) {
                        cout << "Gonzalez";
                    } else if (a == 3) {
                        cout << "Alpha-approximate Gonzalez";
                    }
                    cout<<endl;

                    cout << "Starting point: ";
                    if (s == 1) {
                        cout << "Random";
                    } else if (s == 2) {
                        cout << "Chosen";
                    }
                    cout<<endl;

                    cout<<"k: "<<k<<endl;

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

                    // Making multiple random calls.
                    set<int> best_k_centers;
                    
                    double minimum_max_distance = numeric_limits<double>::max();
                    double minimum_max_distance_e2 = numeric_limits<double>::max();
                    
                    double minimum_max_distance_center = -1;
                    double minimum_max_distance_center_e2 = -1;

                    vector<double> best_distances;
                    vector<double> best_distances_e2;
                    
                    chrono::milliseconds best_duration; // Best duration may NOT be the fastest. It is corresponding to best_k_centers
                    chrono::milliseconds best_duration_e2;
                    // best_k_centers is only valid for mdri algorithm and it smallest based on sequential ending nodes.
                    // best_k_centers might NOT be the best result for choosen ending nodes.
                    set<int> best_k_centers_e2; 
                    
                    for (int random_call = 1; random_call <= NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS; random_call++) {
                        auto start = chrono::high_resolution_clock::now();
                        set<int> k_centers = find_k_centers(graph, k, a, s);
                        auto end = chrono::high_resolution_clock::now();
                        chrono::milliseconds duration = chrono::duration_cast<chrono::milliseconds>(end - start);

                        if (a == 1) {
                            // Sequentially addition of nodes to k_centers.
                            set<int> k_centers_e1 = k_centers;
                            auto start_e1 = chrono::high_resolution_clock::now();
                            for (int node=0; node<graph.size() && k_centers_e1.size()<k; node++) {
                                k_centers_e1.insert(node);
                            }
                            vector<double> distances;
                            auto end_e1 = chrono::high_resolution_clock::now();
                            chrono::milliseconds duration_e1 = chrono::duration_cast<chrono::milliseconds>(end_e1 - start_e1);
                            pair<double, double> max_distance_e1_pair = write_metadata(graph, k_centers_e1, meta_out_file, file,
                            V, E, a, s, 1, k, random_call, duration + duration_e1, distances);

                            // Adding nodes based on max distance 
                            set<int> k_centers_e2 = k_centers;
                            vector<double> distances_from_centers(graph.size(), numeric_limits<double>::max());
                            for (int center: k_centers) {
                                dijkstra(graph, center, distances_from_centers);
                            }
                            
                            // Now we have our vector with distances from the center.
                            // We sort the nodes on the basis of distance in decending order
                            auto start_e2 = chrono::high_resolution_clock::now();
                            std::vector<int> nodes(distances_from_centers.size());
                            // Fill with node indices: 0, 1, 2, ...
                            std::iota(nodes.begin(), nodes.end(), 0);
                            // Sort nodes based on corresponding distances, descending order
                            std::sort(nodes.begin(), nodes.end(), [&](int a, int b) {
                                return distances_from_centers[a] > distances_from_centers[b];
                            });
                
                            // Now we fill our k_centers with the nodes in decending order of distance:
                            for (int i=0; i<nodes.size() && k_centers_e2.size()<k; i++) {
                                k_centers_e2.insert(nodes[i]);
                            }
                            vector<double> distances_e2;
                            auto end_e2 = chrono::high_resolution_clock::now();
                            chrono::milliseconds duration_e2 = chrono::duration_cast<chrono::milliseconds>(end_e2 - start_e2);
                            pair<double, double> max_distance_e2_pair = write_metadata(graph, k_centers_e2, meta_out_file, file,
                            V, E, a, s, 2, k, random_call, duration + duration_e2, distances_e2);

                            if (max_distance_e1_pair.first < minimum_max_distance) {
                                minimum_max_distance = max_distance_e1_pair.first;
                                minimum_max_distance_center = max_distance_e1_pair.second;
                                best_k_centers = k_centers_e1;
                                best_duration = duration + duration_e1;
                                best_distances = distances;

                                minimum_max_distance_e2 = max_distance_e2_pair.first;
                                minimum_max_distance_center_e2 = max_distance_e2_pair.second;
                                best_k_centers_e2 = k_centers_e2;
                                best_duration_e2 = duration + duration_e2;
                                best_distances_e2 = distances_e2;
                            }
                        } else {
                            // k_center's size should be equal to k so no addition of ending node.
                            // Adding metadata:
                            vector<double> distances;
                            pair<double, double> max_distance_pair = write_metadata(graph, k_centers, meta_out_file, file,
                            V, E, a, s, 1, k, random_call, duration, distances);
                            if (max_distance_pair.first < minimum_max_distance) {
                                minimum_max_distance = max_distance_pair.first;
                                minimum_max_distance_center = max_distance_pair.second;
                                best_k_centers = k_centers;
                                best_duration = duration;
                                best_distances = distances;
                            }
                        }
                    }

                    if (GENERATE_OUTPUT) {
                        // We have best_k_centers, minimum_max_distance and minimum_max_distance_center. (And all 3 for a=2, e=2).
                        generate_output_file(vertex_coordinate_map, best_k_centers, make_output_file_path(file, a, s, 1, k), edge_list,
                        best_duration.count(), minimum_max_distance, minimum_max_distance_center, best_distances);

                        if (a == 1) {
                            generate_output_file(vertex_coordinate_map, best_k_centers_e2, make_output_file_path(file, a, s, 2, k), 
                            edge_list,
                            best_duration_e2.count(), minimum_max_distance_e2, minimum_max_distance_center_e2, best_distances_e2);
                        }
                    }
                    cout<<NUMBER_OF_TRIES_IN_RANDOMIZED_ALGORITHMS<<" random runs of the algorithm completed."<<endl;
                    cout<<"minimum_max_distance: "<<minimum_max_distance<<endl;
                    cout<<"best_duration (ms): "<<(best_duration.count())<<endl;
                    if (a == 1) {                        
                        cout<<"minimum_max_distance_e2: "<<minimum_max_distance_e2<<endl;
                        cout<<"best_duration_e2 (ms): "<<(best_duration_e2.count())<<endl;
                    }
                    cout<<"===================="<<endl;
                }
            }
        }
    }
}


// Returns a vector with k nodes: k centers.
set<int> find_k_centers(vector<vector<pair<int, double> > > &graph, int k, int a, int s) {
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


string make_output_file_path(string file, int a, int s, int e, int k, bool return_only_file_name) {
    string filename = file;
    string extension = "";
    string new_file_name = "";
    size_t last_dot = filename.find_last_of('.');

    if (last_dot != std::string::npos) {
        new_file_name = filename.substr(0, last_dot);
        extension = filename.substr(last_dot, filename.size());
    }
    string original_new_file_name = new_file_name;
    new_file_name = original_new_file_name;
    new_file_name = new_file_name + 
    "_a" + to_string(a) +  
    "_s" + to_string(s) + 
    "_e" + to_string(e) + 
    "_k" + to_string(k)
    + extension;

    if (return_only_file_name) {
        return new_file_name;
    }

    return (VISUALIZING_APP_OUTPUTS_PATH + new_file_name);
}


pair<double, int> write_metadata(vector<vector<pair<int, double> > > &graph, set<int> &local_k_centers,
    std::ofstream& meta_out_file, string file, int V, int E, int a, int s, int e, int k, 
    int random_call_index, chrono::milliseconds duration, vector<double> &distances) {
    
    meta_out_file<<"==============================="<<"\n";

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

    distances = local_distances;

    pair<double, double> avg_median_distances = find_average_and_median_distance(local_distances);

    meta_out_file<<"file = "<<file<<"\n";
    meta_out_file<<"V = "<<V<<"\n";
    meta_out_file<<"E = "<<E<<"\n";
    meta_out_file<<"a = "<<a<<"\n";
    meta_out_file<<"s = "<<s<<"\n";
    meta_out_file<<"e = "<<e<<"\n";
    meta_out_file<<"k = "<<k<<"\n";
    meta_out_file<<"random_call_index = "<<random_call_index<<"\n";
    meta_out_file<<"time_in_ms = "<<duration.count()<<"\n";
    meta_out_file<<"max_distance_from_centers = "<<local_max_distance<<"\n";
    meta_out_file<<"max_distance_center = "<<local_max_distance_center<<"\n";
    meta_out_file<<"average_distance = "<<avg_median_distances.first<<"\n";
    meta_out_file<<"median_distance = "<<avg_median_distances.second<<"\n";
    meta_out_file<<"==============================="<<"\n";

    return {local_max_distance, local_max_distance_center};
}

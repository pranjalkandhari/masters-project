#include <bits/stdc++.h>
#include "k_centers.h"
namespace fs = std::filesystem;
#define ll long long
using namespace std;

double haversine(double lat1, double lon1, double lat2, double lon2);

void generate_output_file(map<int, pair<double, double> > &vertex_coordinate_map, set<int> &k_centers, string output_file_path, 
    set<pair<int, int>> &edge_list, long long time_in_ms, double max_distance_from_centers, int max_distance_center, vector<double> &distances);

// Algorithms, 1: mdri, 2: Gonzalez algorithm
set<int> set_of_a = {1};

// Starting point of the algorithm, 1: random, 2:
set<int> set_of_s = {1, 2};

// Ending extra node addition. 1: Sequential, 2:
set<int> set_of_e = {1, 2};

// Set of k values
set<int> set_of_k = {1, 2, 5, 10, 20, 50, 100, 200, 500, 1000};

string VISUALIZING_APP_OUTPUTS_PATH = "visualising_app/outputs/";

bool FIND_MAX_DISTANCE = true; // This runs dijkstra k times.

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
                for (int e: set_of_e) {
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
                            //cout<<"weight: "<<weight<<endl;
                            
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
                        auto start = chrono::high_resolution_clock::now();
                        
                        set<int> k_centers = find_k_centers(graph, k, a, s, e);
                        
                        auto end = chrono::high_resolution_clock::now();
                        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                        cout<<"Execution time: "<<duration.count()<<" ms."<<endl;
            
                        double max_distance = -1;
                        int max_distance_center = -1;
            
                        vector<double> distances(graph.size(), numeric_limits<double>::max());
                        if (FIND_MAX_DISTANCE) {
                            for (int center: k_centers) {
                                dijkstra(graph, center, distances);
                            }
                            for (int i=0; i<distances.size(); i++) {
                                if (distances[i] > max_distance) {
                                    max_distance = distances[i];
                                    max_distance_center = i;
                                }
                            }
                            cout<<"max_distance: "<<max_distance<<endl;
                            cout<<"max_distance_center: "<<max_distance_center<<endl;
                        }
                        
                        string filename = file;
                        string extension = "";
                        string new_file_name = "";
                        size_t last_dot = filename.find_last_of('.');
            
                        if (last_dot != std::string::npos) {
                            new_file_name = filename.substr(0, last_dot);
                            extension = filename.substr(last_dot, filename.size());
                        }
            
                        new_file_name = new_file_name + 
                        "_a" + to_string(a) + 
                        "_s" + to_string(s) + 
                        "_e" + to_string(e) + 
                        "_k" + to_string(k) 
                        + extension;
            
                        generate_output_file(vertex_coordinate_map, k_centers, path + "outputs/" + new_file_name, edge_list, duration.count(), 
                        max_distance, max_distance_center, distances);
                        generate_output_file(vertex_coordinate_map, k_centers, VISUALIZING_APP_OUTPUTS_PATH + new_file_name, edge_list, duration.count(), 
                        max_distance, max_distance_center, distances);
            
                        cout<<"==============================="<<endl;
                    }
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
    set<pair<int, int>> &edge_list, long long time_in_ms, double max_distance_from_centers, int max_distance_center, vector<double> &distances) {

    // Output file name format: filename_a<a#>_s<s#>_e<e#>_k<k#>.txt Any name apart from this format will NOT work.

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

    outFile<<"k = "<<k_centers.size()<<"\n";
    outFile<<"V = "<<vertex_coordinate_map.size()<<"\n";
    outFile<<"E = "<<edge_list.size()<<"\n";
    outFile<<"time_in_ms = "<<time_in_ms<<"\n";
    outFile<<"max_distance_from_centers = "<<max_distance_from_centers<<"\n";
    outFile<<"max_distance_center = "<<max_distance_center<<"\n";
    outFile<<"average_distance = "<<average_distance<<"\n";
    outFile<<"median_distance = "<<median_distance<<"\n";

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

#include <bits/stdc++.h>
#include "k_centers.h"
namespace fs = std::filesystem;
#define ll long long
using namespace std;

double haversine(double lat1, double lon1, double lat2, double lon2);

void generate_output_file(map<int, pair<double, double> > &vertex_coordinate_map, set<int> &k_centers, string output_file_path, set<pair<int, int>> &edge_list);

string VISUALIZING_APP_OUTPUTS_PATH = "visualising_app/outputs/";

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
        // Running the algorithm for 1 graph.
        // Input:
        string file_path = path + file;
        cout<<"file: "<<file<<endl;
        freopen(file_path.c_str(), "r", stdin);
        int V,E;
        cin>>V>>E;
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
        
        set<int> k_centers = find_k_centers(graph, 100);
        
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
        cout<<"Execution time: "<<duration.count()<<" ms."<<endl;
        
        generate_output_file(vertex_coordinate_map, k_centers, path + "outputs/out" + file, edge_list);
        generate_output_file(vertex_coordinate_map, k_centers, VISUALIZING_APP_OUTPUTS_PATH + file, edge_list);

        cout<<"==============================="<<endl;
        break;
    }
}


double haversine(double lat1, double lon1, double lat2, double lon2) {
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


void generate_output_file(map<int, pair<double, double> > &vertex_coordinate_map, set<int> &k_centers, string output_file_path, set<pair<int, int>> &edge_list) {
    ofstream outFile(output_file_path);
    if (!outFile) {
        cerr<<"Error opening file: "<<output_file_path<<endl;
        return;
    }

    outFile<<"k = "<<k_centers.size()<<"\n";
    outFile<<"V = "<<vertex_coordinate_map.size()<<"\n";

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

#include <bits/stdc++.h>
#include "k_centers.h"
namespace fs = std::filesystem;
#define ll long long
using namespace std;

// Function to convert degrees to radians
double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

// Function to calculate Haversine distance between 2 points
double haversine(double lat1, double lon1, double lat2, double lon2) {
    // Radius of the Earth in kilometers
    const double R = 6371.0;

    // Convert latitude and longitude from degrees to radians
    lat1 = toRadians(lat1);
    lon1 = toRadians(lon1);
    lat2 = toRadians(lat2);
    lon2 = toRadians(lon2);

    // Differences in latitude and longitude
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    // Haversine formula
    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = R * c;

    return distance; // Distance in kilometers
}

int main() {
    string path = "data/road_networks/";
    vector<string> graph_files;

    try {
        for (const auto &entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                graph_files.push_back(path + entry.path().filename().string());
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
        cout<<"file: "<<file<<endl;
        freopen(file.c_str(), "r", stdin);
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
        for (int i=0; i<E; i++) {
            int a,b;
            cin>>a>>b;

            double lat1 = vertex_coordinate_map[a].first;
            double lon1 = vertex_coordinate_map[a].second;
            double lat2 = vertex_coordinate_map[b].first;
            double lon2 = vertex_coordinate_map[b].second; 

            // Weight is the Euclidean distance between 2 points.
            double weight = haversine(lat1, lon1, lat2, lon2); // Distance in kilometers.
            
            graph[a].push_back(make_pair(b, weight));
            graph[b].push_back(make_pair(a, weight));
        }
        // Now our graph and vertex_coordinate_map are ready.
        find_k_centers(graph, 100);
        cout<<"==============================="<<endl;
        break;
    }
}

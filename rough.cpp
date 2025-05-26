#include <bits/stdc++.h>
#include "mdri.h"
#include "gonzalez.h"
#include "alpha_approximate_gonzalez.h"
namespace fs = std::filesystem;
#define ll long long
using namespace std;

float total_degree_of_all_graphs = 0;
int degree_ctr = 0;

int main() {

    string path = "data/road_networks/";
    vector<string> graph_files;

    try {
        for (const auto &entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                graph_files.push_back(entry.path().filename().string());
            }
        }

        // Sort file names alphabetically:
        sort(graph_files.begin(), graph_files.end());

        // Print sorted file names:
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

        freopen(file_path.c_str(), "r", stdin);
        int V,E;
        cin>>V>>E;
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
            double weight = -1; // Distance in kilometers.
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
        // cout<<graph.size()<<endl;

        // Finding average degree of the graph.
        int total_degree = 0;
        for (const auto& neighbors : graph) {
            total_degree += neighbors.size();
        }
        double average_degree = (double)total_degree / graph.size();
        // cout << average_degree <<" + ";
        total_degree_of_all_graphs += average_degree;
        degree_ctr++;
    }
    cout<<(total_degree_of_all_graphs/degree_ctr)<<endl;
    cout<<endl;
}

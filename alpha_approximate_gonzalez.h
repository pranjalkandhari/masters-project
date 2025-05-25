#include <bits/stdc++.h>
#include "common_functions.h"
using namespace std;


// An object of Bucket represents a bucket to store node in it.
// Bucket has functionality to add, remove, and get a random node in O(1) time.
class Bucket;

// alpha_approximate_gonzalez_algorithm implements the alpha-approximation of the Gonzalez algorithm.
set<int> alpha_approximate_gonzalez_algorithm(vector<vector<pair<int, double>>> &graph, int k, int s);

// augmented_dijkstra is Dijkstra's algorithm with added functionality to keep the nodes in their correct buckets.
void augmented_dijkstra(vector<vector<pair<int, double>>> &graph, int src, vector<double> &distances,
                        vector<Bucket> &buckets, double alpha, int B);

// find_bucket_index finds the correct bucket for a given distance.
// The distance corresponds to a node's distance from the k-centers.
int find_bucket_index(double distance, double alpha, int B = -1);


class Bucket
{
private:
    // node_bucket_register keeps track of the correct position of the nodes (node -> (bucket ID, index in bucket)). 
    static vector<pair<int, int>> node_bucket_register;
    vector<int> nodes;
    const int bucket_id;

public:
    Bucket(int id) : bucket_id(id) {}

    static void initialize_node_register(int n)
    {
        node_bucket_register.clear();
        for (int i = 0; i < n; ++i)
        {
            node_bucket_register.push_back({-1, -1});
        }
    }

    static pair<int, int> get_node_position(int node)
    {
        assert(node >= 0 && node < node_bucket_register.size());
        return node_bucket_register[node];
    }

    // Removes node on the given index and returns the removed node.
    int remove_node(int node_index)
    {
        /*
        remove_node removes the node at the given index.
        Since the nodes are stored in a vector, it swaps the node to remove with the last node in the list of nodes in the bucket.
        This works because the order of nodes in the bucket does not matter.
        Also, vectors are used instead of sets so that random nodes can be selected in O(1) time with good randomness.
        */
        
        if (node_index < 0 || node_index >= static_cast<int>(nodes.size()))
        {
            throw std::out_of_range("Bucket::remove_node bad index");
        }

        assert(node_index >= 0 && node_index < nodes.size());
        int n = nodes.size();
        if (n <= 0)
        {
            cout << "ERROR nodes is empty" << endl;
        }
        assert(n > 0);
        assert(node_index < nodes.size());
        int node_to_remove = nodes[node_index];
        nodes[node_index] = nodes[n - 1]; // Putting last element on the index to be removed.
        int node_to_update = nodes[node_index];
        node_bucket_register[node_to_update] = {bucket_id, node_index};
        nodes.pop_back(); // Removing the last element.
        node_bucket_register[node_to_remove] = {-1, -1};
        return node_to_remove;
    }

    // remove_random_node removes a random element from the bucket are returns the removed element.
    int remove_random_node()
    {

        assert(nodes.size() > 0);
        int n = nodes.size();

        // Getting random index:
        static std::random_device rd;
        static std::mt19937 gen(rd()); // Mersenne Twister engine
        // Define the distribution: range 0 to n-1
        std::uniform_int_distribution<> dis(0, n - 1);
        int random_index = dis(gen); // get random index

        // Removing element on random index:
        return remove_node(random_index);
    }

    // add_node adds the nodes to the bucket.
    void add_node(int node)
    {
        assert(node >= 0 && node < node_bucket_register.size());
        nodes.push_back(node);
        int n = nodes.size();
        node_bucket_register[node] = {bucket_id, n - 1};
    }

    int size()
    {
        return nodes.size();
    }

    int get_node_on_index(int index)
    {
        assert(index >= 0 && index < nodes.size());
        return nodes[index];
    }
};
vector<pair<int, int>> Bucket::node_bucket_register;


set<int> alpha_approximate_gonzalez_algorithm(vector<vector<pair<int, double>>> &graph, int k, int s)
{
    double alpha = 1.01;

    // Finding the upper bound on max distance in the graph:
    vector<double> distances_for_upper_bound(graph.size(), numeric_limits<double>::max()); // Array of distances
    dijkstra(graph, 0, distances_for_upper_bound);
    double max_distance_from_0 = 0;
    for (int i = 0; i < distances_for_upper_bound.size(); i++)
    {
        if (distances_for_upper_bound[i] > max_distance_from_0)
        {
            max_distance_from_0 = distances_for_upper_bound[i];
        }
    }
    double upper_bound_distance = (2 * max_distance_from_0);

    // B: Number of buckets
    int B = find_bucket_index(upper_bound_distance, alpha) + 2;
    // There is 1 extra bucket at the end to store the node at infinite (numeric_limits<double>::max()) distance.

    // Now we create an vector of B buckets.
    // Single bucket is an array (vector).
    // To remove an element from a bucket (vector) we choose a random element, swap with the last element and popback().
    // So adding and removing elements are O(1) operations.
    vector<Bucket> buckets;
    Bucket::initialize_node_register(graph.size()); // Initializes node_bucket_register with size = number of nodes.

    // Initializing buckets:
    for (int bucket_id = 0; bucket_id < B; bucket_id++)
    {
        Bucket new_bucket(bucket_id);
        buckets.push_back(new_bucket);
    }

    // Putting all nodes in the last bucket:
    for (int node = 0; node < graph.size(); node++)
    {
        buckets[B - 1].add_node(node);
    }

    // This loop insures node has bucket/position = -1 in the begining.
    for (int node = 0; node < graph.size(); node++)
    {
        pair<int, int> node_position = Bucket::get_node_position(node);
        if (node_position.first == -1 || node_position.second == -1)
        {
            cout << "ERROR initializing bucket" << endl;
            return set<int>();
        }
    }

    set<int> k_centers; // set S: set of k centers.
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances
    int b_max = B - 1;
    int maximum_b_max = -1;
    int b_max_update_ctr = 0;
    bool is_starting_node = true;
    while (k_centers.size() < k)
    {
        // Setting b_max to last (furthest) non-empty bucket.
        while (buckets[b_max].size() == 0)
        {
            b_max--;
        }
        int v = -1;
        if (s == 2 && is_starting_node)
        {
            is_starting_node = false;
            v = find_good_starting_node(graph);
            buckets[b_max].remove_node(v); // For the 1st iteration node = its index.
        }
        else
        {
            v = buckets[b_max].remove_random_node();
        }
        buckets[0].add_node(v);
        k_centers.insert(v);
        augmented_dijkstra(graph, v, distances, buckets, alpha, B);
    }
    return k_centers;
}


void augmented_dijkstra(vector<vector<pair<int, double>>> &graph, int src, vector<double> &distances,
                        vector<Bucket> &buckets, double alpha, int B)
{
    set<int> set_A; // Set of nodes whos shortest distance has been found.

    auto cmp = [](const pair<int, double> &a, const pair<int, double> &b)
    {
        return a.second > b.second;
    };

    // Create a priority_queue with the lambda comparator.
    priority_queue<pair<int, double>, vector<pair<int, double>>, decltype(cmp)> set_B_pq(cmp); // Priority queue to store node, total_distance next to consider.

    distances[src] = 0;
    set_A.insert(src);

    // Add neighbours of source in set B (priority queue):
    for (int i = 0; i < graph[src].size(); i++)
    {
        set_B_pq.push(graph[src][i]);
    }
    while (set_B_pq.size() > 0)
    {
        // Get and remove the smallest value element in the set B priority queue:
        pair<int, double> smallest_node = set_B_pq.top();
        set_B_pq.pop();
        // Now we check if this smallest element improves our distance from src.
        if (smallest_node.second < distances[smallest_node.first])
        {
            // Smallest node goes into the set A as we are sure this the smallest distance to reach it from the source.
            set_A.insert(smallest_node.first);

            distances[smallest_node.first] = smallest_node.second;
            int v = smallest_node.first;

            // Now add neighbours of the smallest node to set B priority queue:
            for (int i = 0; i < graph[smallest_node.first].size(); i++)
            {
                if (set_A.find(graph[smallest_node.first][i].first) == set_A.end())
                {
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
            assert(old_v_bucket < B);
            assert(new_bucket < B);
        }
        else
        {
            // The smallest node is already in set A.
        }
    }
}

int find_bucket_index(double distance, double alpha, int B)
{
    // B: Number of buckets.
    // B == -1 for 1st time when we do not know the number of buckets.
    if (distance == numeric_limits<double>::max() && B != -1)
    {
        return B - 1;
    }
    if (distance < 1)
    {
        return 0;
    }
    
    double log_distance_base_alpha = log(distance) / log(alpha);
    int bucket_index = static_cast<int>(ceil(log_distance_base_alpha));
    if (B == -1)
    {
        return bucket_index;
    }
    
    assert(bucket_index < B);
    return bucket_index;
}

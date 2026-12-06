#ifndef OMAR_ELSHERIF_PROJECT5
#define OMAR_ELSHERIF_PROJECT5

#include <array>
#include <string>
#include <vector>

using namespace std;

struct TreeNode {
    int id;
    double delay;
    TreeNode* left_child;
    TreeNode* right_child;
};

struct Edge {
    int u;
    int v;
};


inline float latency(TreeNode* v) {
    if(v == nullptr) return 0.0;
    return max(latency(v->left_child), latency(v->right_child))+v->delay;
}

void dfs_dp(int u, int parent, const vector<vector<int>>& adj,
            const vector<int>& costs, vector<array<long long, 3>>& dp,
            vector<int>& forced_child);
void dfs_reconstruct(int u, int parent, int state,
                     const vector<vector<int>>& adj,
                     const vector<array<long long, 3>>& dp,
                     const vector<int>& forced_child,
                     vector<int>& chosen_nodes);
vector<double> dfs_tree_opt(TreeNode* v, const vector<double>& node_upgrade,
                            unsigned int upgrade_budget);

pair<int, vector<int>> light_post_problem(int n, const vector<Edge>& edges, const vector<int>& costs);
vector<pair<unsigned int,string>> smallest_subset_sum(unsigned int n, unsigned int t, const vector<pair<unsigned int, string>>& values);
double tree_optimization(int n, TreeNode* root, vector<double>& node_upgrade, unsigned int upgrade_budget);


#endif

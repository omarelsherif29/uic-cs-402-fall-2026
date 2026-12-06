#include <vector>
#include <string>
#include <array>
#include <algorithm>


// be sure to change FIRSTNAME and LASTNAME with your own first and last name
#include "Omar_Elsherif_project5.h"

using namespace std;


/****************
 * INSTRUCTIONS *
 ****************
 *
 * - Replace all instances of "Firstname_Lastname" with your firstname and
 *   your last name. This include the .h and .cpp files, along with the
 *   header guards at the top of the .h file.
 *
 * - Implement solutions to the problems described below.
 *   You must follow the specifications as written below.
 *
 * - Certain function signatures may not be modified (as it will affect auto
 *   grading). These functions will be specified.
 *
 * - You are allowed to add helper functions. Be sure to add the appropriate
 *   function prototypes in "Firstname_Lastname_project5.h."
 *
 * - If you are working in a group, please modify the comments directly below.
 *   
 * - IMPORTANT: If you are working in a group, every member is expected to submit their
 *   source code individually.
 *
 */



/* Problem 1: Light Post Problem (Trees + Dynamic Programming)
 *
 * 25 points
 *
 * This problem is an extension of the Binary Tree Cameras problem from LeetCode 
 * we did in class (https://leetcode.com/problems/binary-tree-cameras/description/).
 *
 * Problem: You are given an "unrooted" tree (i.e., an undirected graph with no 
 * cycles and exactly n-1 edges for n nodes). Any node could be picked arbitrarily
 * as the root. Moreover, this is a general tree in that a node can have any
 * number of children.
 *
 * You need to select a subset of nodes to place light towers to illuminate all
 * nodes. When a light tower is placed on a node, it illuminates:
 *  - The node the light tower is placed on; and
 *  - All neighbors of that node (i.e., all children and its parent).
 * Additionally, each node has a cost associated with placing a light tower on it.
 *
 * Your objective is to illuminate all nodes in the graph such that the cost
 * of the placed light towers is minimized. 
 *
 * The output of your solution will be a pair<int, vector<int>>. The first
 * element of the pair is the cost of the 
 *
 * Assumptions
 *  - The given graph has nodes uniquely labeled from 0 to n-1.
 *  - The function has 3 input parameters:
 *      - int n: number of Nodes in the graph.
 *      - vector<Edge>& edges: list of edges in the graph.
 *      - vector<int>& costs: vector of costs such that node i has cost 
 *        costs[i].
 *  - The function outputs a pair of type <int, vector<int>> with the
 *    following properties:
 *      - pair.first is an integer representing the minimum computed cost
 *      - pair.second is a vector of integers representing the ids of each
 *        node which has a light post placed on it (in other words, this
 *        is your subset of nodes you have chosen to minimize the costs).
 *  - edges will be a valid tree (though it will not have a root).
 *
 * Additional Information
 *  - There is a "Node" struct defined in the header file which you may use
 *    in your implementation if you think it will be helfpul.
 *  - Think about if it matters which node you choose as the root
 *
 * Grading
 *  - Your algorithm must run in poolynoimial time in the size of the input.
 * 
 * Examples
 *  - (n=1, edges = {}, costs = {5}) -> { 5, {0}}
 *  - (n=2, edges = { (0,1) }, costs = {1,2}) -> { 1, {0}}
 *  - (n=3, edges = { (0,1), (0,2) }, costs = {50, 2, 3}) -> {5, {1,2}}
 */

constexpr long long INF = 1e15;

void dfs_dp(int u, int parent, const vector<vector<int>>& adj,
            const vector<int>& costs, vector<array<long long, 3>>& dp,
            vector<int>& forced_child) {
    long long cost_with_tower = costs[u];
    long long sum_no_tower = 0;
    bool has_child = false;
    bool covered_by_some_child = false;
    long long min_upgrade_diff = INF;
    int best_upgrade_child = -1;

    for (int v : adj[u]) {
        if (v == parent) {
            continue;
        }
        has_child = true;
        dfs_dp(v, u, adj, costs, dp, forced_child);

        long long best_any = min({dp[v][0], dp[v][1], dp[v][2]});
        cost_with_tower += best_any;

        if (dp[v][2] <= dp[v][0]) {
            sum_no_tower += dp[v][2];
            covered_by_some_child = true;
        } else {
            sum_no_tower += dp[v][0];
            long long diff = dp[v][2] - dp[v][0];
            if (diff < min_upgrade_diff) {
                min_upgrade_diff = diff;
                best_upgrade_child = v;
            }
        }
    }

    dp[u][2] = cost_with_tower;
    dp[u][1] = sum_no_tower;

    if (!has_child) {
        dp[u][0] = INF;
    } else if (covered_by_some_child) {
        dp[u][0] = sum_no_tower;
        forced_child[u] = -1;
    } else {
        dp[u][0] = sum_no_tower + min_upgrade_diff;
        forced_child[u] = best_upgrade_child;
    }
}

void dfs_reconstruct(int u, int parent, int state,
                     const vector<vector<int>>& adj,
                     const vector<array<long long, 3>>& dp,
                     const vector<int>& forced_child,
                     vector<int>& chosen_nodes) {
    if (state == 2) {
        chosen_nodes.push_back(u);
    }

    for (int v : adj[u]) {
        if (v == parent) {
            continue;
        }

        int child_state = 0;
        if (state == 2) {
            if (dp[v][1] <= dp[v][0] && dp[v][1] <= dp[v][2]) {
                child_state = 1;
            } else if (dp[v][2] <= dp[v][0] && dp[v][2] <= dp[v][1]) {
                child_state = 2;
            } else {
                child_state = 0;
            }
        } else if (state == 1) {
            child_state = (dp[v][2] <= dp[v][0]) ? 2 : 0;
        } else {
            if (v == forced_child[u]) {
                child_state = 2;
            } else {
                child_state = (dp[v][2] <= dp[v][0]) ? 2 : 0;
            }
        }

        dfs_reconstruct(v, u, child_state, adj, dp, forced_child, chosen_nodes);
    }
}
// Do not modify this function signature
pair<int, vector<int>> light_post_problem(int n, const vector<Edge>& edges, const vector<int>& costs) {
    if (n <= 0) {
        return {0, {}};
    }

    vector<vector<int>> adj(n);
    for (const Edge& e : edges) {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
    }

    vector<array<long long, 3>> dp(n, {INF, INF, INF});
    vector<int> forced_child(n, -1);

    dfs_dp(0, -1, adj, costs, dp, forced_child);
    
    int root_state = (dp[0][2] <= dp[0][0]) ? 2 : 0;
    int min_cost = static_cast<int>(dp[0][root_state]);

    vector<int> chosen_nodes;
    dfs_reconstruct(0, -1, root_state, adj, dp, forced_child, chosen_nodes);
    sort(chosen_nodes.begin(), chosen_nodes.end());

    return {min_cost, chosen_nodes};
}

/* Problem 2: Smallest Subset Sum (Dynamic Programming)
 * 
 * 25 points
 *
 * In this problem, you will tackle the classic subset sum problem, but with a twist.
 *
 * Subset Sum Overview: First, recall the subset sum problem. 
 *  - Input: A list of n positive integers A = {a_1, ..., a_n} and a target value T.
 *  - Output: true if there exists a set S, which is a subset of {1,...,n} such that
 *      sum(A[i], i in S) = T, false otherwise.
 *    Equivalently written in C++:
 *      int sum = 0;
 *      for(i in S): sum += A[i];
 *      return (sum == T);
 *
 * Basic Dynamic Programming Algorithm; Runtime: O(nT)
 *  - We can solve the above formulation of the subset sum problem using
 *    a table of booleans M of dimensions M [1..n][0..T]. For every i=1 to
 *    n and j=0 to T, set M[i][j] = true if and only if a target sum of
 *    j can be formed from a subset of {a_1, ..., a_i} (and false otherwise).
 *      - Base cases:
 *          - M[i][0] = true for all i=1 to n (empty set has zero sum).
 *          - M[1][a_1] = true (singleton case).
 *          - M[1][j] = false for all j != a_1.
 *      - Induction: for i > 1
 *          M[i][j] = true if 
 *              M[i-1][j] = true || (j >= a_i) && (M[i-1][j-a_i] = true)
 *          (false otherwise)
 *  - Then, M[n][T] is the answer to the problem (i.e., if it is true then
 *    there exists a subset satisfying the subset sum property).
 *
 * Smallest Subset Sum: In this problem, you are tasked with solving the subset
 * sum problem, but with the following twists: 
 *  1. You must return the subset S such that sum(A[i], i in S) = T.
 *  2. S must be the smallest possible subset satisfying 1 above.
 *  3. S must be the lexicographically first subset (as there could be multiple
 *     smallest subsets).
 * Consider the following example to help your understanding:
 *  - Input: A = {1, 1, 2, 3, 1, 4}, T = 5
 *  - There are 8 possible subsets for the target sum:
 *      1. {A[1], A[2], A[3], A[5]} = {1, 1, 2, 1}
 *      2. {A[1], A[2], A[4]} = {1, 1, 3}
 *      3. {A[1], A[4], A[5]} = {1, 3, 1}
 *      4. {A[1], A[6]} = {1, 4}
 *      5. {A[2], A[4], A[5]} = {1, 3, 1}
 *      6. {A[2], A[6]} = {1, 4}
 *      7. {A[3], A[4]} = {2, 3}
 *      8. {A[5], A[6]} = {1, 4}
 *    Subsets 4, 6, 7, 8 are all of size 2, so they are the smallest ones.
 *  - Output: S = {1, 6}
 *      Reason: A[1]+A[6] == 5 
 *              && S.size() == 2 
 *              && {1,6} is lexicographically smaller than {2,6}, {3,4}, and {5,6}
 *              (note this is left-right ordering of the vector).
 *  
 * Assumptions
 *  - The function has 3 input parameters
 *      - unsigned int n: number of elements in the vector 'values'.
 *      - unsigned int t: target sum (assumed >= 1).
 *      - vector<pair<unsigned int, string>>& values: vector of pairs with 
 *        the following properties: for i=0 to n-1, p = values[i]:
 *          - p.first = A[i+1] (the vector of values to be summed to target t).
 *            Always assumed to be >= 1.
 *          - p.second = just some string that is tied to the value A[i+1].
 *  - The function outputs a vector<pair<unsigned int, string>> with the following
 *    properties: let out be this vector
 *      unsigned int sum = 0;
 *      vector<unsigned int> order;
 *      for(i = 0; i < out.size(); ++i) {
 *          unsigned int idx = out[i].first;
 *          sum += values[idx].first;
 *          out[i].second == values[idx].second; // the strings match as well!
 *          order.push_back(idx);
 *      }
 *      sum == t; // should be true!
 *      order is lexicographic minimum subset
 *
 * Other Information
 *  - The strings in pair<unsigned int, string> here are to help distinguish elements of
 *    the set from each other, since integers within the set are not assumed to be unique.
 *    For exmple, if we modify the above example to
 *      values = { {1, "dog"}, {1, "cat"}, {2, "bird"}, {3, "mouse"}, {1, "snake"}, {4, "fish"} }
 *    Then setting t = 5, the returned answer would be
 *      out = { {1, "dog"}, {4, "fish"} }.
 *
 * Grading
 *  - Your solution must be asymptotically equivalent to the basic subset sum problem.
 *    That is, you must run in time O(nT). Note this means that you cannot enumerate
 *    all possible subsets! Doing so will only give you a maximum of 5 points.
 *  - A maximum of 15 points will be given to those who return a minimum sized solution, but
 *    not the lexicographically smallest one.
 */

// Do not modify this function signature
vector<pair<unsigned int,string>> smallest_subset_sum(unsigned int n, unsigned int t, const vector<pair<unsigned int, string>>& values) {
    if (t == 0) {
        return {};
    }
    if (n == 0) {
        return {};
    }

    const unsigned int INF_SIZE = n + 1;
    vector<vector<unsigned int>> dp(n+1, vector<unsigned int>(t+1, INF_SIZE));
    dp[n][0] = 0;

    for (int i = static_cast<int>(n) - 1; i >= 0; --i) {
        unsigned int val = values[i].first;
        for (unsigned int s = 0; s <= t; ++s) {
            unsigned int best = dp[i + 1][s];
            if (s >= val && dp[i + 1][s - val] != INF_SIZE) {
                unsigned int with_curr = 1 + dp[i + 1][s - val];
                if (with_curr < best) {
                    best = with_curr;
                }
            }
            dp[i][s] = best;
        }
    }

    if (dp[0][t] == INF_SIZE) {
        return {};
    }

    vector<pair<unsigned int, string>> result;
    result.reserve(dp[0][t]);
    unsigned int rem = t;

    for (unsigned int i = 0; i < n && rem > 0; ++i) {
        unsigned int val = values[i].first;
        if (rem >= val && dp[i + 1][rem - val] != INF_SIZE &&
            1 + dp[i + 1][rem - val] == dp[i][rem]) {
            result.push_back(values[i]);
            rem -= val;
        }
    }

    return result;
}

/* Tree Optimization (Trees + Dynamic Programming)
 *
 * 25 points
 *
 * In this problem, you are given the root of a binary tree (given in the
 * defined TreeNode struct). Each node in the tree has a unique ID, a delay
 * (given as a double), and a pointer to its left and right child.
 *
 * This binary tree represents a "data processing system" which operates as
 * follows:
 * - data enters the leaves of the tree at time zero
 * - nodes/vertices in the tree perform some abstract processing operations
 *   on their inputs. Internal nodes receive inputs from their children.
 * - Each node v in the tree behaves as follows:
 *   - When *all* of its inputs are available, it begins its processing
 *     operation.
 *   - If v is a leaf node, it begins processing at time zero.
 *   - If v is an internal node, it begins its processing when its children
 *     have completed their processing.
 *   - The "processing time" of v is given as the double delay.
 * - The "latency" of the entire tree is determined by the recursive function
 *   latency defined in the header file, given by the following pseudocode:
 *
 *   float latency(TreeNode* v):
 *      if v is null: return 0.0
 *      otherwise return max(latency(v->left), latency(v->right)) + v->delay;
 *
 *   In other words, an internal node must wait until both of its children
 *   have finished processing their data before performing its processing. The
 *   latency of the entire tree rooted at TreeNode* root is given by
 *   latency(root).
 *
 * In this problem, you are tasked with minimizing the overall latency of the 
 * given tree rooted at TreeNode* root. To do this, you are given two 
 * additional inputs:
 * - vector<double> node_upgrade: a vector of size n, representing the upgraded
 *   delay of a node v. In other words, upgrading a node v is done as:
 *      v->delay = node_upgrade[v->id]
 *   Note: this means that node_upgrade[v->id] < v->delay for every node v.
 * - unsigned int upgrade_budget: the number of node upgrades you can perform.
 *   For example, if upgrade_budget = 5, then you can only upgrade 5 nodes in 
 *   the tree. Note taht upgrade_budget will always be at least 1, and can be
 *   at most n.
 *
 * You are required to output the new optimized latency of the tree after
 * performing upgrade_budget number of upgrades.
 *
 * To get started:
 * - Assume TreeNode* r is the root of the entire tree
 * - For a node v and number of upgrades k, let OPT[v->id, k] be the minimum
 *   achievable latency of the *subtree* rooted at v with at most k nodes in
 *   this subtree being upgrades
 *      - So OPT[r->id, upgrade_budget] is your overall answer
 * 
 * Determine how to compute OPT[v->id, k] and think about how to ensure this
 * is both correct and optimal.
 *
 * Something to think about: imagine you are in charge of the subtree rooted
 *  at some node v and you have a budget of k upgrades. Your task is to, at
 *  a minimum, determine "how to best distribute my budget of k upgrades
 *  between myself and my two substrees".
 *
 */

vector<double> dfs_tree_opt(TreeNode* v, const vector<double>& node_upgrade, unsigned int upgrade_budget) {
    if (v == nullptr) {
        return vector<double>(upgrade_budget + 1, 0.0);
    }
    vector<double> left_dp = dfs_tree_opt(v->left_child, node_upgrade, upgrade_budget);
    vector<double> right_dp = dfs_tree_opt(v->right_child, node_upgrade, upgrade_budget);

    vector<double> curr_dp(upgrade_budget + 1, 0.0);

    for (unsigned int k = 0; k <= upgrade_budget; ++k) {
        double min_children_no_upgrade = max(left_dp[0], right_dp[k]);
        for (unsigned int i = 1; i <= k; ++i) {
            double candidate = max(left_dp[i], right_dp[k - i]);
            if (candidate < min_children_no_upgrade) {
                min_children_no_upgrade = candidate;
            }
        }
        double best = v->delay + min_children_no_upgrade;

        if (k >= 1) {
            unsigned int rem = k - 1;
            double min_children_upgraded = max(left_dp[0], right_dp[rem]);
            for (unsigned int i = 1; i <= rem; ++i) {
                double candidate = max(left_dp[i], right_dp[rem - i]);
                if (candidate < min_children_upgraded) {
                    min_children_upgraded = candidate;
                }
            }
            double upgraded_cost = node_upgrade[v->id] + min_children_upgraded;
            if (upgraded_cost < best) {
                best = upgraded_cost;
            }
        }

        curr_dp[k] = best;
    }

    return curr_dp;
}
double tree_optimization(int n, TreeNode* root, vector<double>& node_upgrade, unsigned int upgrade_budget) {
    if (n <= 0 || root == nullptr) {
        return 0.0;
    }

    vector<double> root_dp = dfs_tree_opt(root, node_upgrade, upgrade_budget);
    return root_dp[upgrade_budget];
}

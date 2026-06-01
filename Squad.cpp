#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

// Global variables for massive inputs to avoid stack overflow
const int MAXN = 200005;
long long S[MAXN];
vector<int> adj[MAXN];
bool in_team[MAXN];
int conflict_count[MAXN];

int main() {
    // 1. Optimize Standard I/O Operations for speed
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    for (int i = 1; i <= N; ++i) {
        cin >> S[i];
    }

    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 2. Greedy Initialization
    // Calculate a heuristic score for each coder: Skill / (Conflicts + 1)
    vector<int> order(N);
    iota(order.begin(), order.end(), 1); // Fill with 1, 2, ..., N

    sort(order.begin(), order.end(), [&](int a, int b) {
        double scoreA = (double)S[a] / (adj[a].size() + 1);
        double scoreB = (double)S[b] / (adj[b].size() + 1);
        if (scoreA != scoreB) return scoreA > scoreB;
        return S[a] > S[b]; // Tie-breaker: raw skill
    });

    long long current_score = 0;
    vector<int> current_team_list;

    // Build the initial greedy team
    for (int u : order) {
        if (conflict_count[u] == 0) {
            in_team[u] = true;
            current_score += S[u];
            current_team_list.push_back(u);
            for (int v : adj[u]) {
                conflict_count[v]++;
            }
        }
    }

    // Save the best state found so far
    long long best_score = current_score;
    vector<int> best_team = current_team_list;

    // 3. Time-Bounded Local Search (Optimization Loop)
    auto start_time = steady_clock::now();
    double time_limit = 295.0; // 4 minutes 55 seconds to be safe
    
    mt19937 rng(1337); // Seeded random number generator

    while (true) {
        auto current_time = steady_clock::now();
        duration<double> elapsed = current_time - start_time;
        if (elapsed.count() > time_limit) {
            break; // Stop when we are close to the 5-minute mark
        }

        if (current_team_list.empty()) break;

        // --- Perturbation: Kick 1 to 3 random coders off the team ---
        int num_to_remove = 1 + rng() % 3;
        num_to_remove = min(num_to_remove, (int)current_team_list.size());
        
        vector<int> removed_nodes;
        for (int i = 0; i < num_to_remove; ++i) {
            // Pick a random index from the current team
            int rand_idx = rng() % current_team_list.size();
            int u = current_team_list[rand_idx];
            
            // Remove u from the team
            in_team[u] = false;
            current_score -= S[u];
            for (int v : adj[u]) {
                conflict_count[v]--;
            }
            
            // Swap with the last element for O(1) removal from vector
            current_team_list[rand_idx] = current_team_list.back();
            current_team_list.pop_back();
            
            removed_nodes.push_back(u);
        }

        // --- Greedily Add New Coders ---
        // We iterate through our pre-sorted heuristic list. 
        // Because we freed up conflicts, new high-value coders might now be available.
        vector<int> added_nodes;
        for (int u : order) {
            if (!in_team[u] && conflict_count[u] == 0) {
                in_team[u] = true;
                current_score += S[u];
                current_team_list.push_back(u);
                for (int v : adj[u]) {
                    conflict_count[v]++;
                }
                added_nodes.push_back(u);
            }
        }

        // --- Evaluate New Team ---
        if (current_score > best_score) {
            // We found a better team! Save it.
            best_score = current_score;
            best_team = current_team_list;
        } else {
            // If the new team is worse, we usually revert the change to climb the hill.
            // (Adding a small probability to accept worse states here makes it Simulated Annealing).
            // For raw speed and given the vast search space, immediate rollback is highly effective.
            
            // Revert additions
            for (int u : added_nodes) {
                in_team[u] = false;
                current_score -= S[u];
                current_team_list.pop_back(); // It was added at the end
                for (int v : adj[u]) {
                    conflict_count[v]--;
                }
            }
            
            // Revert removals
            for (int u : removed_nodes) {
                in_team[u] = true;
                current_score += S[u];
                current_team_list.push_back(u);
                for (int v : adj[u]) {
                    conflict_count[v]++;
                }
            }
        }
    }

    // 4. Output Formatting
    // The problem requires the second line to be sorted in ascending order
    sort(best_team.begin(), best_team.end());

    cout << best_score << "\n";
    for (int i = 0; i < best_team.size(); ++i) {
        cout << best_team[i] << (i == best_team.size() - 1 ? "" : " ");
    }
    cout << "\n";

    return 0;
}
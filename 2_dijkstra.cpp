#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int main() {
    int n, e, u, v, w, src;
    cout << "Vertices and edges: ";
    if (!(cin >> n >> e) || n <= 0 || e < 0) { cout << "Invalid input\n"; return 1; }

    vector<vector<pair<int, int>>> g(n);
    cout << "Enter edges (u v weight), vertices 0 to " << n - 1 << ":\n";
    for (int i = 0; i < e; i++) {
        if (!(cin >> u >> v >> w) || u < 0 || v < 0 || u >= n || v >= n || w < 0) { cout << "Invalid edge\n"; return 1; }
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    cout << "Source vertex: ";
    if (!(cin >> src) || src < 0 || src >= n) { cout << "Invalid vertex\n"; return 1; }

    vector<long long> dist(n, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        long long d = pq.top().first;
        int node = pq.top().second;
        pq.pop();
        if (d > dist[node]) continue;
        for (auto& edge : g[node]) {
            long long nd = d + edge.second;
            if (nd < dist[edge.first]) {
                dist[edge.first] = nd;
                pq.push({nd, edge.first});
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << src << " -> " << i << " : ";
        if (dist[i] == LLONG_MAX) cout << "No path\n";
        else cout << dist[i] << endl;
    }
}

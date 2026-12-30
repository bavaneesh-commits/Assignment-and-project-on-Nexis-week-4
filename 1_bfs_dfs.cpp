#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void dfs(int u, const vector<vector<int>>& g, vector<bool>& seen) {
    seen[u] = true;
    cout << u << " ";
    for (int v : g[u])
        if (!seen[v]) dfs(v, g, seen);
}

void bfs(int start, const vector<vector<int>>& g) {
    vector<bool> seen(g.size(), false);
    queue<int> q;
    q.push(start);
    seen[start] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : g[u])
            if (!seen[v]) { seen[v] = true; q.push(v); }
    }
}

int main() {
    int n, e, u, v, start;
    cout << "Vertices and edges: ";
    if (!(cin >> n >> e) || n <= 0 || e < 0) { cout << "Invalid input\n"; return 1; }

    vector<vector<int>> g(n);
    cout << "Enter edges (u v), vertices 0 to " << n - 1 << ":\n";
    for (int i = 0; i < e; i++) {
        if (!(cin >> u >> v) || u < 0 || v < 0 || u >= n || v >= n) { cout << "Invalid edge\n"; return 1; }
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cout << "Start vertex: ";
    if (!(cin >> start) || start < 0 || start >= n) { cout << "Invalid vertex\n"; return 1; }

    cout << "BFS: "; bfs(start, g);
    vector<bool> seen(n, false);
    cout << "\nDFS: "; dfs(start, g, seen);
    cout << endl;
}

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
using namespace std;

int main() {
    int roads, km;
    string a, b, from, to;
    map<string, vector<pair<string, int>>> g;

    cout << "===== City Path Finder =====\n";
    cout << "Number of roads: ";
    if (!(cin >> roads) || roads <= 0) { cout << "Invalid number\n"; return 1; }

    cout << "Enter: city1 city2 distance (no spaces in city names)\n";
    for (int i = 0; i < roads; i++) {
        if (!(cin >> a >> b >> km) || km < 0) { cout << "Invalid road\n"; return 1; }
        g[a].push_back({b, km});
        g[b].push_back({a, km});
    }

    cout << "From and to: ";
    if (!(cin >> from >> to) || !g.count(from) || !g.count(to)) { cout << "City not found\n"; return 1; }

    // Dijkstra
    map<string, long long> dist;
    map<string, string> parent;
    set<pair<long long, string>> pending;
    dist[from] = 0;
    pending.insert({0, from});

    while (!pending.empty()) {
        string city = pending.begin()->second;
        pending.erase(pending.begin());
        for (auto& road : g[city]) {
            long long nd = dist[city] + road.second;
            const string& next = road.first;
            if (!dist.count(next) || nd < dist[next]) {
                if (dist.count(next)) pending.erase({dist[next], next});
                dist[next] = nd;
                parent[next] = city;
                pending.insert({nd, next});
            }
        }
    }

    if (!dist.count(to)) { cout << "No route between these cities\n"; return 0; }

    vector<string> path{to};
    while (path.back() != from) path.push_back(parent[path.back()]);
    reverse(path.begin(), path.end());

    cout << "Shortest route: ";
    for (size_t i = 0; i < path.size(); i++) cout << (i ? " -> " : "") << path[i];
    cout << "\nDistance: " << dist[to] << " km\n";
}

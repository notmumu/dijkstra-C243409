#include <bits/stdc++.h>
using namespace std;
vector<int> shortestReach(int n, vector<vector<int>> edges, int s) {
    vector<vector<pair<int,int>>> graph(n + 1);
    for (auto &e : edges) {
        int u = e[0], v = e[1], w = e[2];
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
    }
    vector<long long> dist(n + 1, LLONG_MAX);
    priority_queue<
        pair<long long,int>,
        vector<pair<long long,int>>,
        greater<pair<long long,int>>
    > pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, node] = pq.top();
        pq.pop();
        if (d != dist[node]) continue;
        for (auto &it : graph[node]) {
            int nxt = it.first;
            int w = it.second;
            if (dist[node] + w < dist[nxt]) {
                dist[nxt] = dist[node] + w;
                pq.push({dist[nxt], nxt});
            }
        }
    }
    vector<int> ans;
    for (int i = 1; i <= n; i++) {
        if (i == s) continue;
        if (dist[i] == LLONG_MAX) ans.push_back(-1);
        else ans.push_back((int)dist[i]);
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    cin >> q;
    while (q--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> edges;
        for (int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            edges.push_back({u, v, w});
        }
        int s;
        cin >> s;
        vector<int> res = shortestReach(n, edges, s);
        for (int x : res)
            cout << x << " ";
        cout << "\n";
    }
    return 0;
}


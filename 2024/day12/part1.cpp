#include <bits/stdc++.h>
using namespace std;

int log2_floor(unsigned long long i) {
    return i ? __builtin_clzll(1) - __builtin_clzll(i) : -1;
}

#define int long long
// #define ll long long
#define ld long double
#define all(x) x.begin(), x.end()

template<typename T> 
bool minimise(T &lhs, T rhs) { 
    if(lhs > rhs) { lhs = rhs; return true; }
    return false;
}
template<typename T>
bool maximise(T &lhs, T rhs) { 
    if(lhs < rhs) { lhs = rhs; return true; }
    return false;
}

int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};

int n, m;
vector<string> g;
vector<vector<bool> > vis;

struct agent {
    int area, perimeter;
    agent operator + (const agent &other) const {
        return {area + other.area, perimeter + other.perimeter};
    }
};

agent dfs(int x, int y) {
    vis[x][y] = true;
    agent ans = {1, 0};
    for(int d = 0; d < 4; ++ d) {
        int nxt_x = x + dx[d], nxt_y = y + dy[d];
        if(g[nxt_x][nxt_y] == g[x][y]) {
            if(!vis[nxt_x][nxt_y]) {
                ans = ans + dfs(nxt_x, nxt_y);
            }
        }
        else ++ ans.perimeter;
    }
    return ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    while(cin >> row) {
        row = "#" + row + "#";
        g.push_back(row);
    }
    n = g.size(), m = g[0].size() - 2;
    g.insert(g.begin(), string(n + 2, '#'));
    g.push_back(string(n + 2, '#'));
    vis.resize(n + 3, vector<bool>(m + 3));

    int ans = 0;
    for(int i = 1; i <= n; ++ i) {
        for(int j = 1; j <= m; ++ j) {
            if(vis[i][j]) continue;
            agent cur = dfs(i, j);
            ans += cur.area * cur.perimeter;
            cerr << g[i][j] << " " << i << " " << j << " | " << cur.area << " " << cur.perimeter << "\n";
        }
    }
    cout << ans << "\n";
}
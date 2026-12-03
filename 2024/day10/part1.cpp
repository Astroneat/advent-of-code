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

int dfs(int x, int y) {
    vis[x][y] = true;
    int ans = g[x][y] == '9';
    for(int d = 0; d < 4; ++ d) {
        int nxt_x = x + dx[d], nxt_y = y + dy[d];
        if(nxt_x < 1 || n < nxt_x || nxt_y < 1 || m < nxt_y) continue;
        if(!vis[nxt_x][nxt_y] && g[x][y] + 1 == g[nxt_x][nxt_y]) {
            ans += dfs(nxt_x, nxt_y);
        }
    }
    return ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    g.push_back("");
    string s;
    while(getline(cin, s)) {
        s = "#" + s;
        g.push_back(s);
    }
    n = g.size() - 1, m = g[1].size() - 1;
    vis.resize(n + 1, vector<bool>(m + 1));
    cerr << n << " " << m << "\n";

    int ans = 0;
    for(int i = 1; i <= n; ++ i) {
        for(int j = 1; j <= m; ++ j) {
            if(g[i][j] != '0') continue;
            fill(all(vis), vector<bool>(m + 1, 0));
            int cur = dfs(i, j);
            ans += cur;
        }
    }
    cout << ans;
}
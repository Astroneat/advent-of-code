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
vector<vector<int> > cache;

int dfs(int x, int y) {
    if(cache[x][y] != -1) return cache[x][y];

    if(g[x][y] == '9') cache[x][y] = 1;
    else cache[x][y] = 0;
    for(int d = 0; d < 4; ++ d) {
        int nxt_x = x + dx[d], nxt_y = y + dy[d];
        if(nxt_x < 1 || n < nxt_x || nxt_y < 1 || m < nxt_y) continue;
        if(g[x][y] + 1 == g[nxt_x][nxt_y]) {
            cache[x][y] += dfs(nxt_x, nxt_y);
        }
    }
    return cache[x][y];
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
    cache.resize(n + 1, vector<int>(m + 1, -1));
    cerr << n << " " << m << "\n";

    int ans = 0;
    for(int i = 1; i <= n; ++ i) {
        for(int j = 1; j <= m; ++ j) {
            dfs(i, j);
            if(g[i][j] == '0') ans += cache[i][j];
        }
    }
    cout << ans << "\n";
}
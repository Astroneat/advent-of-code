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
// URDL

int n, m;
vector<string> g;
bool vis[256][256];
bool is_edge[256][256][4];
int cc[256][256], area[65536], sides[65536];
int cur_cc = 0;

void dfs1(int x, int y) {
    vis[x][y] = true;
    cc[x][y] = cur_cc;
    ++ area[cur_cc];

    for(int d = 0; d < 4; ++ d) {
        int nxt_x = x + dx[d], nxt_y = y + dy[d];
        if(g[nxt_x][nxt_y] == g[x][y]) {
            if(!vis[nxt_x][nxt_y]) {
                dfs1(nxt_x, nxt_y);
            }
        }
        else {
            is_edge[x][y][d] = true;
        }
    }
}

void dfs2(int x, int y, int d) {
    is_edge[x][y][d] = false;
    for(int dd: {1, 3}) {
        int nxt_x = x + dx[(d + dd) % 4], nxt_y = y + dy[(d + dd) % 4];
        if(g[nxt_x][nxt_y] == g[x][y] && is_edge[nxt_x][nxt_y][d]) dfs2(nxt_x, nxt_y, d);
    }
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

    for(int i = 1; i <= n; ++ i) {
        for(int j = 1; j <= m; ++ j) {
            if(vis[i][j]) continue;
            ++ cur_cc;
            dfs1(i, j);
        }
    }
    for(int i = 1; i <= n; ++ i) {
        for(int j = 1; j <= m; ++ j) {
            for(int d = 0; d < 4; ++ d) {
                if(!is_edge[i][j][d]) continue;
                ++ sides[cc[i][j]];
                dfs2(i, j, d);
            }
        }
    }
    int ans = 0;
    for(int c = 1; c <= cur_cc; ++ c) {
        cerr << c << " " << area[c] << " " << sides[c] << "\n";
        ans += area[c] * sides[c];
    }
    cout << ans << "\n";
}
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

/*
BRO
*/

int dx[] = {-1, 0, 1, 0};
int dy[] = {0, 1, 0, -1};
vector<string> g;
int mark[256][256];
int n, m;

int vis[256][256];
bool can_loop(int x, int y, int d) {
    memset(vis, 0, sizeof(vis));
    while(0 <= x && x < n && 0 <= y && y < m) {
        if(vis[x][y] >> d & 1) return true;
        vis[x][y] |= 1 << d;
        int nxt_x = x + dx[d], nxt_y = y + dy[d];
        if(0 <= nxt_x && nxt_x < n && 0 <= nxt_y && nxt_y < m && g[nxt_x][nxt_y] == '#') {
            d = (d + 1) % 4;
        }
        else {
            x = nxt_x;
            y = nxt_y;
        }
    }
    return false;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    int guard_x = -1, guard_y = -1;
    while(getline(cin, row)) {
        g.push_back(row);   

        size_t idx = row.find('^');
        if(idx != string::npos) {
            guard_x = g.size() - 1;
            guard_y = (int) idx;
        }
    }   
    n = g.size(), m = g[0].size();
    int guard_x0 = guard_x, guard_y0 = guard_y;

    memset(mark, 0, sizeof(mark));
    int d = 0;
    map<pair<int, int>, bool> obs;
    while(0 <= guard_x && guard_x < n && 0 <= guard_y && guard_y < m) {
        mark[guard_x][guard_y] |= (1 << d);
        int x = guard_x + dx[d];
        int y = guard_y + dy[d];
        if(0 <= x && x < n && 0 <= y && y < m && g[x][y] == '#') {
            d = (d + 1) % 4;
        }
        else {
            // try placing obstacle
            if(0 <= x && x < n && 0 <= y && y < m) {
                char tmp = g[x][y];
                g[x][y] = '#';
                if(can_loop(guard_x0, guard_y0, 0)) {
                    obs[{x, y}] = true;
                    cerr << "Place (" << x << ", " << y << ")\n";
                }
                g[x][y] = tmp;
            }

            guard_x = x;
            guard_y = y;
        }
    }
    cout << obs.size();
}
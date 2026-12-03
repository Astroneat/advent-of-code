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

vector<string> g;
vector<pair<int, int> > pos[256];
bool mark[102][102];

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    while(cin >> row) {
        int i = g.size();
        g.push_back(row);
        for(int j = 0; j < row.size(); ++ j) {
            if(row[j] == '.') continue;
            pos[row[j]].push_back({i, j});
            cerr << row[j] << " " << i << " " << j << "\n";
        }
    }
    int n = g.size(), m = g[0].size();

    int ans = 0;
    for(int c = 0; c < 256; ++ c) {
        for(int i = 0; i < pos[c].size(); ++ i) {
            for(int j = 0; j < pos[c].size(); ++ j) {
                if(i == j) continue;
                auto [x0, y0] = pos[c][i];
                auto [x1, y1] = pos[c][j];
                int antinode_x = x1, antinode_y = y1;
                while(0 <= antinode_x && antinode_x < n && 0 <= antinode_y && antinode_y < m) {
                    if(!mark[antinode_x][antinode_y]) {
                        ++ ans;
                        mark[antinode_x][antinode_y] = true;
                    }
                    antinode_x += x1 - x0;
                    antinode_y += y1 - y0;
                }
                // cerr << x0 << " " << y0 << " " << x1 << " " << y1 << "\n";
                if(antinode_x < 0 || n <= antinode_x || antinode_y < 0 || m <= antinode_y) continue;
                if(!mark[antinode_x][antinode_y]) {
                    ++ ans;
                    mark[antinode_x][antinode_y] = true;
                }
            }
        }
    }

    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            if(g[i][j] != '.') cerr << g[i][j];
            else if(mark[i][j]) cerr << '#';
            else cerr << '.';
        }
        cerr << "\n";
    }
    cout << ans;
}
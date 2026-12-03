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
bool mark[256][256];

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    vector<string> g;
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
    int n = g.size(), m = g[0].size();

    int d = 0;
    int ans = 0;
    while(0 <= guard_x && guard_x < n && 0 <= guard_y && guard_y < m) {
        if(!mark[guard_x][guard_y]) {
            ++ ans;
            mark[guard_x][guard_y] = true;
        }
        int x = guard_x + dx[d];
        int y = guard_y + dy[d];
        if(0 <= x && x < n && 0 <= y && y < m && g[x][y] == '#') {
            d = (d + 1) % 4;
        }
        else {
            guard_x = x;
            guard_y = y;
        }
    }
    cout << ans;
}
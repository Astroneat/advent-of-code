#include <bits/stdc++.h>
using namespace std;

// #define SAMPLE

#define ll long long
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

bool valid_pos(vector<string> &grid, ll m, ll n, ll x, ll y) {
    return 0 <= x && x < m && 0 <= y && y < n && grid[x][y] == '#';
}

void solve() {
    vector<string> grid;
    string row;
    while(cin >> row) grid.push_back(row);

    ll m = grid.size(), n = grid[0].size();
    ll ans = 0;
    for(ll i0 = 0; i0 < m; i0++) {
        for(ll j0 = 0; j0 < n; j0++) {
            if(grid[i0][j0] == '.') continue;
            for(ll i1 = 0; i1 < m; i1++) {
                for(ll j1 = 0; j1 < n; j1++) {
                    if(grid[i1][j1] == '.') continue;
                    if(i0 == i1 && j0 == j1) continue;

                    ll di = i1 - i0, dj = j1 - j0;
                    if(valid_pos(grid, m, n, i0 + di, j0 + dj) &&
                       valid_pos(grid, m, n, i0 + dj, j0 - di) &&
                       valid_pos(grid, m, n, i0 + di + dj, j0 + dj - di))
                        ans++;
                }   
            }
        }
    }
    cout << ans / 4;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    #ifdef SAMPLE
        freopen("sample.txt", "r", stdin);
    #else
        freopen("input.txt", "r", stdin);
    #endif
    freopen("output.txt", "w", stdout);

    solve();
}
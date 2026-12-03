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

void solve() {
    vector<string> grid;
    string row;
    while(cin >> row) grid.push_back(row);

    ll m = grid.size(), n = grid[0].size();
    ll ans = 0;
    for(ll i = 0; i < m; i++) {
        for(ll j = 0; j < n; j++) {
            if(grid[i][j] == '.') continue;
            if(grid[i][j] == '#') {
                for(ll k = 1; i + k < m && j + k < n; k++) {
                    if(grid[i + k][j] == '#' && grid[i][j + k] == '#' && grid[i + k][j + k] == '#') {
                        ans++;
                    }
                }
            }
        }
    }
    cout << ans;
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
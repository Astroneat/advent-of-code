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

int dx[] = {-1, -1, 0, 1, 1, 1, 0, -1};
int dy[] = {0, 1, 1, 1, 0, -1, -1, -1};

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    vector<string> g;
    string row;
    while(getline(cin, row)) {
        g.push_back(row);
        cerr << row << "\n";
    }
    int n = g.size(), m = g[0].size();

    int ans = 0;
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            if(g[i][j] != 'A') continue;
            if(i < 1 || n - 2 < i || j < 1 || m - 2 < j) continue;
            string s1 = string(1, g[i - 1][j - 1]) + string(1, g[i + 1][j + 1]);
            string s2 = string(1, g[i - 1][j + 1]) + string(1, g[i + 1][j - 1]);
            if((s1 == "MS" && s2 == "MS") ||
               (s1 == "SM" && s2 == "SM") ||
               (s1 == "MS" && s2 == "SM") ||
               (s1 == "SM" && s2 == "MS"))
               ++ ans;
        }
    }
    cout << ans;
}
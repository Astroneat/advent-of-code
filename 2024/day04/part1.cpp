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
    for(int i = 0; i < g.size(); ++ i) {
        for(int j = 0; j < g[i].size(); ++ j) {
            for(int d = 0; d < 8; ++ d) {
                string word = "";
                for(int l = 0; l < 4; ++ l) {
                    int x = i + dx[d] * l;
                    int y = j + dy[d] * l;
                    if(x < 0 || n <= x || y < 0 || m <= y) break;
                    word.push_back(g[i + dx[d] * l][j + dy[d] * l]);
                }
                if(word == "XMAS") ++ ans;
            }
        }
    }
    cout << ans;
}
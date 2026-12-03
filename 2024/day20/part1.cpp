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
vector<vector<vector<int> > > from_st;

bool in_bounds(int x, int y) {
    return 0 <= x && x < n && 0 <= y && y < m;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s;
    pair<int, int> st, en;
    while(cin >> s) {
        if(s.find('S') != string::npos) st = {s.find('S'), g.size()};
        if(s.find('E') != string::npos) en = {s.find('S'), g.size()};
        g.push_back(s);
    }
    n = g.size(), m = g[0].size();
    from_st.resize(n + 1, vector<vector<int> > (m + 1, vector<int>(3, -1)));

    queue<pair<int, int> > q;
    int ans = 0;
    from_st[st.first][st.second][0] = -1;
    while(!q.empty()) {
        auto [cur_x, cur_y] = q.front(); q.pop();
        for(int d = 0; d < 4; ++ d) {
            int nxt_x = cur_x + dx[d], nxt_y = cur_y + dy[d];
            if(!in_bounds(nxt_x, nxt_y)) continue;
            if(g[nxt_x][nxt_y] == '#') {

            }
            else if(from_st[nxt_x][nxt_y][0] == -1) {
                from_st[nxt_x][nxt_y][0] = from_st[cur_x][cur_y][0] + 1;
                q.push({nxt_x, nxt_y});
            }
        }
    }
}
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

const int n = 71;
const int m = 71;
bool blocked[n][m];
int dist[n][m];

bool valid_cell(int x, int y) {
    return 0 <= x && x < n && 0 <= y && y < m && !blocked[x][y];
}

int min_steps(int x1, int y1, int x2, int y2) {
    queue<pair<int, int> > q;
    memset(dist, -1, sizeof(dist));
    dist[x1][y1] = 0;
    q.push({x1, y1});
    while(!q.empty()) {
        auto [cur_x, cur_y] = q.front(); q.pop();
        for(int d = 0; d < 4; ++ d) {
            int nxt_x = cur_x + dx[d], nxt_y = cur_y + dy[d];
            if(!valid_cell(nxt_x, nxt_y)) continue;
            if(dist[nxt_x][nxt_y] == -1) {
                dist[nxt_x][nxt_y] = dist[cur_x][cur_y] + 1;
                q.push({nxt_x, nxt_y});
            }
        }
    }
    return dist[x2][y2];
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    vector<pair<int, int> > obs;
    while(getline(cin, row)) {
        int comma = row.find(',');
        int x = stoll(row.substr(0, comma));
        int y = stoll(row.substr(comma + 1));
        obs.push_back({x, y});
    }

    for(int i = 0; i < 1024; ++ i) blocked[obs[i].first][obs[i].second] = true;

    fstream out("./output.out", fstream::out);
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            if(blocked[i][j]) out << '#';
            else out << '.';
        }
        out << '\n';
    }
    cout << min_steps(0, 0, n - 1, m - 1) << "\n";
}
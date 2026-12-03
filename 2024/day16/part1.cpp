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

int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

int n, m;
vector<string> g;
int dist[256][256][4];
bool vis[256][256][4];

bool valid_cell(int x, int y) {
    return 0 <= x && x < n && 0 <= y && y < m && g[x][y] != '#';
}

struct agent {
    int x, y, d;
    bool operator < (const agent &other) const {
        return dist[x][y][d] > dist[other.x][other.y][other.d];
    }
};

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    pair<int, int> S, E;
    while(getline(cin, row)) {
        for(int i = 0; i < row.size(); ++ i) {
            if(row[i] == 'S') S = {(int) g.size(), i};
            if(row[i] == 'E') E = {(int) g.size(), i};
        }
        g.push_back(row);
    }
    n = g.size(), m = g[0].size();
    cerr << n << " " << m << "\n";
    cerr << S.first << " " << S.second << " " << E.first << " " << E.second << "\n";

    memset(dist, 0x3f, sizeof(dist));
    dist[S.first][S.second][0] = 0;
    priority_queue<agent> pq;
    pq.push({S.first, S.second, 0});
    while(!pq.empty()) {
        auto [cur_x, cur_y, cur_d] = pq.top(); pq.pop();
        if(vis[cur_x][cur_y][cur_d]) continue;
        vis[cur_x][cur_y][cur_d] = true;
        
        // forward
        int nxt_x = cur_x + dx[cur_d], nxt_y = cur_y + dy[cur_d];
        if(valid_cell(nxt_x, nxt_y)) {
            if(dist[cur_x][cur_y][cur_d] + 1 < dist[nxt_x][nxt_y][cur_d]) {
                dist[nxt_x][nxt_y][cur_d] = dist[cur_x][cur_y][cur_d] + 1;
                pq.push({nxt_x, nxt_y, cur_d});
            }
        }

        // clockwise
        if(dist[cur_x][cur_y][cur_d] + 1000 < dist[cur_x][cur_y][(cur_d + 1) % 4]) {
            dist[cur_x][cur_y][(cur_d + 1) % 4] = dist[cur_x][cur_y][cur_d] + 1000;
            pq.push({cur_x, cur_y, (cur_d + 1) % 4});
        }

        // counter-clockwise
        if(dist[cur_x][cur_y][cur_d] + 1000 < dist[cur_x][cur_y][(cur_d + 3) % 4]) {
            dist[cur_x][cur_y][(cur_d + 3) % 4] = dist[cur_x][cur_y][cur_d] + 1000;
            pq.push({cur_x, cur_y, (cur_d + 3) % 4});
        }
    }
    int ans = LLONG_MAX;
    for(int final_d = 0; final_d < 4; ++ final_d) {
        minimise(ans, dist[E.first][E.second][final_d]);
    }
    cout << ans << "\n";
}
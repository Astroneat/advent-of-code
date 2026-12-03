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

int rx, ry;
int n, m;
vector<string> g;

int to_d(char dir) {
    if(dir == '^') return 0;
    if(dir == '>') return 1;
    if(dir == 'v') return 2;
    if(dir == '<') return 3;
    assert(false);
}

bool in_bounds(int x, int y) {
    return 0 <= x && x < n && 0 <= y && y < m;
}

void exec(int dir) {
    int x = rx, y = ry;
    while(g[x][y] != '.') {
        x += dx[dir], y += dy[dir];
        if(g[x][y] == '#') return;
    } 
    while(!(x == rx && y == ry)) {
        g[x][y] = g[x - dx[dir]][y - dy[dir]];
        x -= dx[dir];
        y -= dy[dir];
    }
    g[x][y] = '.';
    rx += dx[dir];
    ry += dy[dir];
}

void print(){
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            cerr << g[i][j];
        }
        cerr << "\n";
    }
    cerr << "\n";
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    while(getline(cin, row)) {
        if(row == "") break;
        int pos = row.find('@');
        if(pos != string::npos) {
            rx = g.size();
            ry = pos;
        }
        g.push_back(row);
    }
    n = g.size(), m = g[0].size();
    cerr << n << " " << m << "\n";
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            cerr << g[i][j];
        }
        cerr << "\n";
    }
    cerr << rx << " " << ry << "\n";

    string ins;
    while(getline(cin, ins)) {
        for(char &c: ins) {
            // cerr << c << " " << to_d(c) << "\n";
            exec(to_d(c));
            // print();
        }
    }

    int ans = 0;
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            if(g[i][j] != 'O') continue;
            ans += i * 100 + j;
        }
    }
    cout << ans;
}
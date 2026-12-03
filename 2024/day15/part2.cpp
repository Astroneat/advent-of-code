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

void exec_horizontal(int dir) {
    int y = ry;
    while(g[rx][y] != '.') {
        y += dy[dir];
        if(g[rx][y] == '#') return;
    } 
    while(y != ry) {
        g[rx][y] = g[rx][y - dy[dir]];
        y -= dy[dir];
    }
    g[rx][y] = '.';
    ry += dy[dir];
}

bool movable(int x, int y, int d) { // should always land on either '[' or ']'
    if(g[x + dx[d]][y] == '#') return false;
    if(g[x + dx[d]][y] == '.') return true;

    bool ans = movable(x + dx[d], y, d);
    if(g[x + dx[d]][y] == ']') ans &= movable(x + dx[d], y - 1, d);
    if(g[x + dx[d]][y] == '[') ans &= movable(x + dx[d], y + 1, d);
    return ans;
}

void move(int x, int y, int d) { // same as above
    if(g[x + dx[d]][y] == '#') assert(false); // shouldn't happen

    if((g[x][y] == '[' || g[x][y] == '@') && g[x + dx[d]][y] == ']') move(x + dx[d], y - 1, d);
    if((g[x][y] == ']' || g[x][y] == '@') && g[x + dx[d]][y] == '[') move(x + dx[d], y + 1, d);
    if(g[x + dx[d]][y] != '.') move(x + dx[d], y, d);
    g[x + dx[d]][y] = g[x][y];
    g[x][y] = '.';
}

void exec_vertical(int d) {
    if(movable(rx, ry, d)) {
        move(rx, ry, d);
        g[rx][ry] = '.';
        rx += dx[d];
    }
}

void print(){
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            cout << g[i][j];
        }
        cout << "\n";
    }
    cout << "\n";
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    freopen("sokoban.out", "w", stdout);

    string row;
    while(getline(cin, row)) {
        if(row == "") break;
        string ext_row = "";
        for(char c: row) {
            if(c == '#') ext_row += "##";
            if(c == 'O') ext_row += "[]";
            if(c == '.') ext_row += "..";
            if(c == '@') ext_row += "@.";
        }

        int pos = ext_row.find("@");
        if(pos != string::npos) {
            rx = g.size();
            ry = pos;
        }
        g.push_back(ext_row);
    }
    n = g.size(), m = g[0].size();
    cout << n << " " << m << "\n";
    print();
    cout << rx << " " << ry << "\n";

    string ins;
    while(getline(cin, ins)) {
        for(char &c: ins) {
            cout << c << " " << to_d(c) << "\n";
            int d = to_d(c);
            if(d == 1 || d == 3) exec_horizontal(d);
            else exec_vertical(d);
            print();
        }
    }

    int ans = 0;
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            if(g[i][j] != '[') continue;
            ans += i * 100 + j;
        }
    }
    cout << ans << "\n";
}
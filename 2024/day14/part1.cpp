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

const int n = 103;
const int m = 101;
const int overflow = 1e12;

struct quadrant {
    int tlx, tly, brx, bry; // exclude ends
};
quadrant quads[4] = {
    {0, 0, n/2, m/2}, // top left quad
    {0, m/2 + 1, n/2, m}, // top right quad
    {n/2 + 1, 0, n, m/2}, // bottom left quad
    {n/2 + 1, m/2 + 1, n, m}, // bottom right quad
};

int board0[n][m], boardt[n][m];

struct robot {
    int x, y, vx, vy;
    void wrap() {
        x = (x + overflow * n) % n;
        y = (y + overflow * m) % m;
    }
    void simulate_brute(int t) {
        while(t--) {
            x += vx;
            y += vy;
            wrap();
        }
    }
};

int parse_int(string &s, int &pos) {
    int ans = 0;
    int sgn = 1;
    if(s[pos] == '-') {
        sgn = -1;
        ++ pos;
    }
    while(isdigit(s[pos])) ans = ans * 10 + sgn * (s[pos ++] - '0');
    return ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string ins;
    while(getline(cin, ins)) {
        int x = 0, y = 0, vx = 0, vy = 0;

        int i = 2;
        x  = parse_int(ins, i); i += 1; // skip comma
        y  = parse_int(ins, i); i += 3; // skip space and "v="
        vx = parse_int(ins, i); i += 1; // skip comma
        vy = parse_int(ins, i);
        swap(x, y);
        swap(vx, vy);

        robot cur {x, y, vx, vy};
        ++ board0[cur.x][cur.y];
        cur.simulate_brute(100);
        ++ boardt[cur.x][cur.y];
    }

    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            cerr << board0[i][j];
        }
        cerr << "\n";
    }
    cerr << "\n";
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            cerr << boardt[i][j];
        }
        cerr << "\n";
    }
    
    int ans = 1;
    for(int q = 0; q < 4; ++ q) {
        auto [tlx, tly, brx, bry] = quads[q];
        int cnt = 0;
        for(int i = tlx; i < brx; ++ i) {
            for(int j = tly; j < bry; ++ j) {
                cnt += boardt[i][j];
            }
        }
        cerr << q << " " << cnt << "\n";
        ans *= cnt;
    }
    cout << ans << "\n";
}
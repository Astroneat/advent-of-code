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

void print(int t) {
    cout << t << "\n";
    for(int i = 0; i < n; ++ i) {
        for(int j = 0; j < m; ++ j) {
            cout << boardt[i][j] << "";
        }
        cout << "\n";
    }
    cout << "---\n";
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    freopen("merry-christmas.txt", "w", stdout);

    string ins;
    vector<robot> rb;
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
        ++ boardt[x][y];
        rb.push_back(cur);
    }
    
    print(0);
    for(int t = 1; t <= 32767; ++ t) {
        memset(boardt, 0, sizeof(boardt));
        for(auto &r: rb) {
            r.simulate_brute(1);
            ++ boardt[r.x][r.y];
        }

        bool pot = false;
        for(int i = 0; i + 4 < n; ++ i) {
            for(int j = 0; j + 4 < m; ++ j) {
                bool full = true;
                for(int di = 0; di < 5; ++ di) {
                    for(int dj = 0; dj < 5; ++ dj) {
                        if(boardt[i + di][j + dj] == 0) {
                            full = false;
                            break;
                        }
                    }
                    if(!full) break;
                }
                if(full) {
                    pot = true;
                    break;
                }
            }
            if(pot) break;
        }

        if(pot) print(t);
    }
}
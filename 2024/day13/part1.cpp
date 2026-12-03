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

const int max_operations = 100;

pair<int, int> solve(int ax, int ay, int bx, int by, int tx, int ty) {
    /*
    ax * x + bx * y = tx
    ay * x + by * y = ty

    y = (ty - ay * x) / by
    ax * x + bx(ty - ay*x) / by = tx
    ax * by * x + bx(ty - ay*x) = tx*by
    ax*by * x + bx*ty - bx*ay * x = tx*by
    x * (ax*by - bx*ay) = tx*by - bx*ty
    x = (tx*by - bx*ty) / (ax*by - bx*ay)

    */
    if((tx*by - bx*ty) % (ax*by - bx*ay) != 0) return {0, 0};
    int x = (tx*by - bx*ty) / (ax*by - bx*ay);

    if((tx - ax * x) % bx != 0) return {0, 0};
    int y = (tx - ax * x) / bx;

    if(!(ax * x + bx * y == tx && ay * x + by * y == ty)) {
        cerr << ax << " " << ay << " | " << bx << " " << by << " | " << tx << " " << ty << "\n";
        cerr << x << " " << y << "\n";
    }

    if(x <= max_operations && y <= max_operations) return {x, y};
    return {0, 0};
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s;
    int ax = 0, ay = 0, bx = 0, by = 0;
    int tx = 0, ty = 0;

    int token = 0;
    while(getline(cin, s)) {
        if(s == "") continue;

        int comma = s.find(',');
        if(s.substr(0, 5) == "Prize") {
            int xpos = s.find("X=");
            int ypos = s.find("Y=");
            tx = stoll(s.substr(xpos + 2, comma - xpos - 1));
            ty = stoll(s.substr(ypos + 2, (s.size() - 1) - ypos - 1));

            cerr << ax << " " << ay << " | " << bx << " " << by << " | " << tx << " " << ty << "\n";
            pair<int, int> cur = solve(ax, ay, bx, by, tx, ty);
            cerr << "> " << cur.first << " " << cur.second << "\n";
            token += cur.first * 3 + cur.second;
            ax = ay = bx = by = tx = ty = 0;
        }
        else {
            int xpos = s.find("X+");
            int ypos = s.find("Y+");
            int x = stoll(s.substr(xpos + 2, comma - xpos - 1));
            int y = stoll(s.substr(ypos + 2, (s.size() - 1) - ypos - 1));

            if(s[7] == 'A') {
                ax = x, ay = y;
            }
            else if(s[7] == 'B') {
                bx = x, by = y;
            }
        }
    }
    cout << token << "\n";
}
#include <bits/stdc++.h>
using namespace std;

#define SAMPLE

#define ll long long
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

string waypoints = "roygbv";

void solve() {
    string ins; cin >> ins;
    ll way_pos = 0, dist = 0;
    for(char &c: ins) {
        do {
            dist++;
            way_pos = (way_pos + 1) % waypoints.size();
        } while(waypoints[way_pos] != c);
    }
    cout << dist;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    #ifdef SAMPLE
        freopen("sample.txt", "r", stdin);
    #else
        freopen("input.txt", "r", stdin);
    #endif
    freopen("output.txt", "w", stdout);

    solve();
}
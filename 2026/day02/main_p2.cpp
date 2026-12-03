#include <bits/stdc++.h>
using namespace std;

// #define SAMPLE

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
    vector<ll> cnt(256);
    for(char &c: ins) cnt[c]++;

    ll way_pos = 0, dist = 0;
    for(ll _ = 0; _ < 6; _++) {
        ll mx_dist_char = 0, mx_dist = 0;

        ll pos0 = way_pos;
        for(char &c: waypoints) {
            if(cnt[c] == 0) continue;
            ll c_dist = 0, pos = pos0;
            do {
                c_dist++;
                pos = (pos + 1) % waypoints.size();
            }
            while(c != waypoints[pos]);
            
            if(maximise(mx_dist, c_dist)) {
                mx_dist_char = c;
                way_pos = pos;
            }
        }
        if(mx_dist == 0) break;
        dist += mx_dist + (cnt[mx_dist_char] - 1) * 6;
        cnt[mx_dist_char] = 0;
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
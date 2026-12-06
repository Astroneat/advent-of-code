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

void solve() {
    string ins;
    map<ll, vector<ll>> adj;
    map<ll, ll> deg;
    while(cin >> ins) {
        ll u = 0, i = 0;
        while(ins[i] != '-') {
            u = u * 10 + ins[i] - '0';
            i++;
        }
        i++;

        ll v = 0;
        while(i < ins.size()) {
            if(ins[i] != ',') v = v * 10 + ins[i] - '0';
            if(ins[i] == ',' || i == ins.size() - 1) {
                adj[u].push_back(v);
                adj[v].push_back(u);
                deg[u]++; deg[v]++;
                v = 0;
            }
            i++;
        }
    }
    ll corner0;
    for(auto [u, u_deg]: deg) {
        if(u_deg == 2) {
            corner0 = u;
            break;
        }
    }

    ll u = corner0, par = u;
    vector<ll> sides[3];
    for(ll side = 0; side < 3; side++) {
        sides[side].push_back(u);
        do {
            vector<ll> &u_adj = adj[u];
            for(ll v: u_adj) {
                if(v == par) continue;
                if(deg[v] <= 3) {
                    sides[side].push_back(v);
                    par = u;
                    u = v;
                    break;
                }
            }
        }
        while(deg[u] > 2);
    }

    ll edge0 = sides[0][sides[0].size() / 2];
    ll edge2 = sides[2][sides[2].size() / 2];
    map<ll, ll> vis;
    vis[edge0] |= 1;
    vis[edge2] |= 2;
    queue<ll> q; q.push(edge0); q.push(edge2);
    ll ans;
    while(!q.empty()) {
        ll u = q.front(); q.pop();
        if(vis[u] == 3) {
            ans = u;
            break;
        }
        ll type = vis[u];

        vector<ll> &adj_u = adj[u];
        for(ll v: adj_u) {
            if(vis[v] == type) continue;
            vis[v] |= type;
            q.push(v);
        }
    }
    cout << ans;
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
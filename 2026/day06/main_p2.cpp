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

struct Light {
    ll x, y;
    ll id;
    Light() {}
    Light(ll x, ll y, ll id): x(x), y(y), id(id) {}
};

void parse_instructions(map<ll, vector<ll>> &adj, map<ll, ll> &deg) {
    string ins;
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
}

vector<ll> find_side(map<ll, vector<ll>> &adj, map<ll, ll> &deg) {
    ll corner0;
    for(auto [u, u_deg]: deg) {
        if(u_deg == 2) {
            corner0 = u;
            break;
        }
    }

    ll u = corner0, par = u;
    vector<ll> side;
    side.push_back(u);
    do {
        vector<ll> &u_adj = adj[u];
        for(ll v: u_adj) {
            if(v == par) continue;
            if(deg[v] <= 3) {
                side.push_back(v);
                par = u;
                u = v;
                break;
            }
        }
    }
    while(deg[u] > 2);
    return side;
}

map<ll, pair<ll, ll>> generate_coords(map<ll, vector<ll>> &adj, vector<ll> &side, ll &max_x, ll &max_y) {
    map<ll, bool> vis;
    queue<Light> q;
    for(ll y = 0; ll u: side) {
        q.push(Light(0, y, u));
        max_y = y;
        vis[u] = true;
        y++;
    }
    
    map<ll, pair<ll, ll>> coords;
    while(!q.empty()) {
        auto [u_x, u_y, u] = q.front(); q.pop();
        coords[u] = {u_x, u_y};
        maximise(max_x, u_x);

        for(ll v: adj[u]) {
            if(vis[v]) continue;
            vis[v] = true;
            q.push({u_x + 1, u_y, v});
        }
    }
    return coords;
}

void solve() {
    map<ll, vector<ll>> adj;
    map<ll, ll> deg;

    parse_instructions(adj, deg);
    vector<ll> side = find_side(adj, deg);

    ll max_x = 0, max_y = 0;
    map<ll, pair<ll, ll>> coords_mine = generate_coords(adj, side, max_x, max_y);

    vector<pair<ll, ll>> coords_ans(adj.size());
    #ifdef SAMPLE
        // sample
        coords_ans[1] = {11, 20};
        coords_ans[2] = {10, 22};
        coords_ans[3] = {12, 22};
    #else
        // actual input
        coords_ans[1] = {47, 30};
        coords_ans[2] = {29, 59};
        coords_ans[3] = {56, 35};
    #endif


    bool swap_xy = false, invert_x = false, invert_y = false;
    for(ll id0 = 1; id0 <= 2; id0++) {
        for(ll id1 = id0 + 1; id1 <= 3; id1++) {
            ll dx_mine = coords_mine[id1].first - coords_mine[id0].first;
            ll dy_mine = coords_mine[id1].second - coords_mine[id0].second;
            ll dx_real = coords_ans[id1].first - coords_ans[id0].first;
            ll dy_real = coords_ans[id1].second - coords_ans[id0].second;

            if(abs(dx_mine) != abs(dx_real) && abs(dy_mine) != abs(dy_real)) {
                swap_xy = true;
                swap(dx_mine, dy_mine);
            }
            if(dx_mine != dx_real) invert_x = true;
            if(dy_mine != dy_real) invert_y = true;
        }
    }

    vector<vector<ll>> real_grid(max_x + 1, vector<ll>(max_y + 1));
    for(auto &it: coords_mine) {
        ll u = it.first; pair<ll, ll> &c_u = it.second;
        if(swap_xy) swap(c_u.first, c_u.second);
        if(invert_x) c_u.first = max_x - c_u.first;
        if(invert_y) c_u.second = max_y - c_u.second;
        real_grid[c_u.first][c_u.second] = u;
    }   

    // for(ll i = 0; i <= max_x; i++) {
    //     for(ll j = 0; j <= max_y; j++) {
    //         string num = to_string(real_grid[i][j]) + " (" + to_string(i) + "," + to_string(j) + ")";
    //         while(num.size() < 15) num = " " + num;
    //         cout << num << " ";
    //     }
    //     cout << "\n";
    // }

    pair<ll, ll> ans = coords_mine[2026];
    ans.first  += coords_ans[1].first - coords_mine[1].first;
    ans.second += coords_ans[1].second - coords_mine[1].second;
    cout << ans.first << "," << ans.second;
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

/*

2 5 7    2 9 4    4 9 2
9 6 8 -> 5 6 1 -> 1 6 5
4 1 3    7 8 3    3 8 7

1: 11 20
2: 10 22
3: 12 20

1 -> 2: [ans] dx = -1, dy = 2 | [mine] dx = -2, dy = -1
    -> swap(x, y)
    -> flip: y = 2 - y
*/
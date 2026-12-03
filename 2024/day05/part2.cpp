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

set<int> adj[102];

bool ordered(int x, int y) {
    return adj[x].find(y) != adj[x].end();
}

bool mark[102], vis[102];
vector<int> order;
void dfs(int u) {
    vis[u] = true;
    for(int v: adj[u]) {
        if(mark[v] && !vis[v]) {
            dfs(v);
        }
    }
    order.push_back(u);
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s;
    int ans = 0;
    while(getline(cin, s)) {
        if(s == "") continue;
        if(s[2] == '|') {
            int fs = (s[0] - '0') * 10 + (s[1] - '0');
            int sc = (s[3] - '0') * 10 + (s[4] - '0');
            adj[fs].insert(sc);
        }
        else {
            memset(mark, 0, sizeof(mark));
            int prev = (s[0] - '0') * 10 + (s[1] - '0');
            bool ok = true;
            mark[prev] = true;
            for(int i = 3; i < s.size(); i += 3) {
                int cur = (s[i] - '0') * 10 + (s[i + 1] - '0');
                if(!ordered(prev, cur)) ok = false;
                mark[cur] = true;
                prev = cur;
            }
            if(ok) continue;
            
            order.clear();
            memset(vis, 0, sizeof(vis));
            for(int i = 10; i <= 99; ++ i) 
                if(mark[i] && !vis[i])
                    dfs(i);
            reverse(all(order));
            ans += order[order.size() / 2];
        }
    }
    cout << ans;
}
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

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    fstream pattern("./pattern.inp", fstream::in);
    string p;
    vector<string> pttns;
    char tmp;
    while(pattern >> p) {
        tmp = p.back();
        p.pop_back();
        pttns.push_back(p);
    }
    pttns.back().push_back(tmp);
    sort(all(pttns), [&](string a, string b) {
        return a.size() < b.size();
    });

    fstream queries("./queries.inp", fstream::in);
    string q;
    int ans = 0;
    while(queries >> q) {
        int n = q.size();
        q = '#' + q;
        vector<bool> dp(n + 1); dp[0] = 1;
        for(int i = 1; i <= n; ++ i) {
            for(string j: pttns) {
                int m = j.size();
                if(m > i) continue;
                if(q.substr(i - m + 1, m) == j) {
                    dp[i] = dp[i] | dp[i - m];
                }
            }
        }
        ans += dp[n];
    }
    cout << ans << "\n";
}
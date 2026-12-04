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

const string allowed_chars = "roygbv";

ll recur(string &s, ll p = 0) {
    if(p == s.size()) {
        ll ans = s.size();
        for(ll i = 1; i < s.size(); i++) {
            ll z = 0;
            while(i + z < s.size() && s[z] == s[i + z]) z++;
            if(i + z == s.size()) minimise(ans, i);
        }
        return ans;
    }

    ll ans = LLONG_MAX;
    if(s[p] == '?') {
        for(char c: allowed_chars) {
            s[p] = c;
            minimise(ans, recur(s, p + 1));
            s[p] = '?';
        }
    }
    else ans = recur(s, p + 1);
    return ans;
}

void solve() {
    string s;
    ll sum_ins = 0;
    while(cin >> s) {
        ll min_ins = recur(s);
        sum_ins += min_ins;
        // cout << s << " " << min_ins << "\n";
    }
    cout << sum_ins;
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
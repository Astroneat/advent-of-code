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
    string s;
    ll pos = 50, cnt = 0;
    while(cin >> s) {
        char dir = s[0];
        ll num = 0;
        for(ll i = 1; i < s.size(); i++) num = num * 10 + s[i] - '0';

        if(dir == 'L') {
            pos = (pos - num + 100) % 100;
        }
        else {
            pos = (pos + num) % 100;
        }
        cnt += pos == 0;
    }
    cout << cnt;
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
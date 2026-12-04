#include <bits/stdc++.h>
using namespace std;

/*
A reasonable O(NlogN) algorithm is available here, using FFT/NTT to perform polynomial multiplication
Let '?' = 0
    'a' -> 'z' = 1 -> 26
Comparing a string with itself shifted by p:
    sum(s[i] * s[i + p] * (s[i] - s[i + p])^2) = 0
    sum(s[i]^3 * s[i + p] - 2 * s[i]^2 * s[i + p]^2 + s[i] * s[i + p]^3) = 0
    sum(s[i]^3 * s[i + p]) 
        - 2 * sum(s[i]^2 * s[i + p]^2) 
            + sum(s[i] * s[i + p]^3)    = 0
Since all the terms are cross-correlation, we can use the array reversal trick to make them FFT-able
Define P[i] = s[i], Q[i] = s[n - i + 1]
Each term becomes:
    sum(s[i]^3 * s[i + p]) = sum(P[i]^3 * Q[n - i - p + 1])
    -2sum(s[i]^2 * s[i + p]^2) = -2sum(P[i]^2 * Q[n - i - p + 1]^2)
    sum(s[i] * s[i + p]^3) = sum(P[i] * Q[n - i - p + 1]^3)
We can see that i + (n - i - p + 1) = n - p + 1, which is a constant

Of course, I am also a reasonable person, I'll just brute force my way through
*/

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

bool wildcard_match(char c1, char c2) {
    if(c1 == '?' || c2 == '?') return true;
    if(c1 == c2) return true;
    return false;
}

void solve() {
    string s, total = "";
    while(cin >> s) {
        total += s;
    }

    // cout << total << "\n";
    ll ans = total.size();
    for(ll i = 1; i < total.size(); i++) {
        ll z = 0;
        while(i + z < total.size() && wildcard_match(total[z], total[i + z])) z++;
        if(i + z == total.size()) {
            minimise(ans, i);
            break;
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
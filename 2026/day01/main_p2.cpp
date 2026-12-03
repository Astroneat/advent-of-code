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
    ll id;
    map<ll, ll> cnt;
    while(cin >> id) {
        cnt[id]++;
    }
    vector<pair<ll, ll>> vec;
    for(auto &it: cnt) {
        vec.push_back(make_pair(it.first, it.second));
    }
    sort(all(vec), [&](pair<ll, ll> x, pair<ll, ll> y) {
        return x.second < y.second;
    });

    cout << "Least common IDs: " << vec[0].first << ", " << vec[1].first << ", " << vec[2].first;
    ll prod = vec[0].first * vec[1].first * vec[2].first;
    cout << "\nProduct: " << prod;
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
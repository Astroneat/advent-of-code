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

map<int, int> cache[102];
int count(int i, int n) {
    if(i == 0) return 1;
    if(cache[i].find(n) != cache[i].end()) return cache[i][n];

    if(n == 0) return cache[i][n] = count(i - 1, 1);
    string sn = to_string(n);
    if(sn.size() % 2 == 0) {
        int le = stoll(sn.substr(0, sn.size() / 2));
        int ri = stoll(sn.substr(sn.size() / 2, sn.size() / 2));
        return cache[i][n] = count(i - 1, le) + count(i - 1, ri);
    }
    return cache[i][n] = count(i - 1, n * 2024);
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    vector<int> v;
    int num;
    while(cin >> num) {
        v.push_back(num);
    }

    int ans = 0;
    for(int i: v) {
        int cur = count(75, i);
        cerr << i << ": " << cur << "\n";
        ans += cur;
    }
    cout << ans << "\n";
}
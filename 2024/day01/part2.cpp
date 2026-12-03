#include <bits/stdc++.h>
#define int long long
using namespace std;

int a[1003];

int32_t main() {
    ifstream inp("./input.inp", fstream::in);
    map<int, int> occ2;
    for(int i = 1; i <= 1000; ++ i) {
        inp >> a[i];
        int b; inp >> b;
        ++ occ2[b];
    }
    int ans = 0;
    for(int i = 1; i <= 1000; ++ i) {
        ans += a[i] * occ2[a[i]];
    }
    cout << ans;
}
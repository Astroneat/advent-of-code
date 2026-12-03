#include <bits/stdc++.h>
#define int long long
using namespace std;

int32_t main() {
    ifstream inp("./input.inp", fstream::in);
    priority_queue<int, vector<int>, greater<int> > le, ri;
    for(int i = 1; i <= 1000; ++ i) {
        int a, b; inp >> a >> b;
        le.push(a);
        ri.push(b);
    }
    int ans = 0;
    for(int i = 1; i <= 1000; ++ i) {
        assert(!le.empty() && !ri.empty());
        ans += abs(le.top() - ri.top());
        le.pop();
        ri.pop();
    }
    cout << ans;
}
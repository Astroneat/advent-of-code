#include <bits/stdc++.h>
#define int long long
using namespace std;

#define INPUT_COUNT 1000

int32_t main() {
    ifstream inp("./input.inp", fstream::in);
    int ans = 0;
    for(int _ = 0; _ < INPUT_COUNT; ++ _) {
        vector<int> v;
        int x;
        while((inp.peek() != '\n') && (inp >> x)) {
            v.push_back(x);
        }
        inp.get();
        bool asc = true, desc = true;
        for(int i = 0; i < v.size() - 1; ++ i) {
            int d = abs(v[i] - v[i + 1]);
            if(asc && v[i] < v[i + 1] && 1 <= d && d <= 3) ;
            else asc = false;
            if(desc && v[i] > v[i + 1] && 1 <= d && d <= 3) ;
            else desc = false;
        }
        if(asc || desc) ++ ans;
    }
    cout << ans;
}
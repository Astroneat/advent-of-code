#include <bits/stdc++.h>
#define int long long
using namespace std;

#define INPUT_COUNT 1000
#define all(x) x.begin(), x.end()

int32_t main() {
    ifstream inp("./input.inp", fstream::in);
    int ans = 0;
    for(int _ = 0; _ < INPUT_COUNT; ++ _) {
        vector<int> v;
        int x;
        while((inp.peek() != '\n') && (inp >> x)) {
            // cerr << x << " ";
            v.push_back(x);
        }
        // cerr << "\n";
        inp.get();

        auto check = [&](int p) {
            vector<int> ve;
            for(int i = 0; i < v.size(); ++ i) {
                if(i == p) continue;
                ve.push_back(v[i]);
            }
            bool asc = true, desc = true;
            for(int i = 0; i < ve.size() - 1; ++ i) {
                int d = abs(ve[i] - ve[i + 1]);
                if(asc && ve[i] < ve[i + 1] && 1 <= d && d <= 3) ;
                else asc = false;
                if(desc && ve[i] > ve[i + 1] && 1 <= d && d <= 3) ;
                else desc = false;
            }
            if(asc || desc) return true;
            return false;
        };

        bool ok = false;
        for(int i = 0; i < v.size(); ++ i) {
            if(check(i)) {
                ok = true;
                break;
            }
        }
        ans += ok;
    }
    cout << ans;
}
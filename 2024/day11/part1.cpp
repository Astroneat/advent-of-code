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

    vector<int> v;
    int num;
    while(cin >> num) {
        v.push_back(num);
    }

    for(int _ = 1;  _ <= 25; ++ _) {
        vector<int> tmp;
        for(int i: v) {
            if(i == 0) tmp.push_back(1);
            else {
                string s = to_string(i);
                if(s.size() % 2 == 0) {
                    string le = s.substr(0, s.size() / 2);
                    string ri = s.substr(s.size() / 2, s.size() / 2);
                    tmp.push_back(stoll(le));
                    tmp.push_back(stoll(ri));
                }
                else {
                    tmp.push_back(i * 2024);
                }
            }
        }
        v = tmp;
        // for(int i: v) cerr << i << " ";
        // cerr << "\n";
        cerr << v.size() << "\n";
    }
    cout << v.size() << "\n";
}
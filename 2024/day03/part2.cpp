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

    string s; 
    int sum_ans = 0;
    int dos = 0, donts = 0;
    bool mul = true;
    while(getline(cin, s)) {
        int open = -1;
        bool comma = false;
        int ans = 0;
        for(int i = 0; i < s.size(); ++ i) {
            if(s[i] == ')') {
                if(i - 3 >= 0 && s.substr(i - 3, 4) == "do()") {
                    mul = true;
                    ++ dos;
                }
                if(i - 6 >= 0 && s.substr(i - 6, 7) == "don't()") {
                    mul = false;
                    ++ donts;
                }
            }

            if(!mul) continue;
            if(open == -1) {
                if(s[i] == '(') {
                    open = i;
                }
            }
            else {
                if(s[i] == ')') {
                    bool is_mul = s.substr(open - 3, 3) == "mul";
                    if(is_mul) {
                        int fs = 0, sc = 0;
                        for(int j = open + 1; j < i; ++ j) {
                            if(s[j] == ',') swap(fs, sc);
                            else sc = sc * 10 + (s[j] - '0');
                        }
                        ans += fs * sc;
                    }
                    open = -1;
                    comma = false;
                }
                else if(s[i] == ',') {
                    if(comma) {
                        comma = false;
                        open = -1;
                    }
                    else comma = true;
                }
                else if(s[i] == '(') {
                    open = i;
                    comma = false;
                }
                else if(!isdigit(s[i])) {
                    open = -1;
                    comma = false;
                }
            }
            // cerr << i << " " << s[i] << " | " << open << " " << comma << " " << ans << "\n";
        }
        cout << "> " << ans << "\n";
        sum_ans += ans;
    }
    cout << sum_ans << "\n";
    cout << "Found " << dos << " do() and " << donts << " don't()\n";
}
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

int concat(int a, int b) {
    return stoll(to_string(a) + to_string(b));
}

bool backtrack(vector<int> &nums, int i, int val) {
    if(i == nums.size()) {
        return val == nums[0];
    }
    if(val > nums[0]) return false;

    bool ans = false;
    ans |= backtrack(nums, i + 1, val + nums[i]);
    ans |= backtrack(nums, i + 1, val * nums[i]);
    ans |= backtrack(nums, i + 1, concat(val, nums[i]));
    return ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string s;
    int ans = 0;
    while(getline(cin, s)) {
        vector<int> nums = {0};
        for(char c: s) {
            if(isdigit(c)) {  
                nums.back() = nums.back() * 10 + c - '0';
            }
            else if(c == ' ') nums.push_back(0);
        }

        bool one_num = nums.size() == 2 && nums[0] == nums[1];
        bool can_op  = backtrack(nums, 2, nums[1]);
        if(one_num || can_op) {
            cerr << nums[0] << ": ";
            for(int i = 1; i < nums.size(); ++ i) cerr << nums[i] << " ";
            cerr << '\n';
            ans += nums[0];
        }
    }
    cout << ans;
}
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

void fill_space(vector<int> &v, int l, int r, int id) {
    for(int i = l; i <= r; ++ i) v[i] = id;
}

bool fill_space_if_empty(vector<int> &v, int l, int r, int id) {
    for(int i = l; i <= r; ++ i) 
        if(v[i] != -1)
            return false;
    fill_space(v, l, r, id);
    return true;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string disk_map; cin >> disk_map;

    vector<int> disk;
    int id = -1;
    for(int i = 0; i < disk_map.size(); ++ i) {
        if(i & 1) {
            for(int j = 0; j < disk_map[i] - '0'; ++ j) {
                disk.push_back(-1);
            }
        }
        else {
            ++ id;
            for(int j = 0; j < disk_map[i] - '0'; ++ j) {
                disk.push_back(id);
            }
        }
    }
    // cerr << disk.size() << "\n";
    // for(int i: disk) cerr << i << " ";
    // cerr << "\n";

    for(int r = disk.size() - 1; r >= 0; ) {
        if(disk[r] != -1) {
            int l = r;
            while(l > 0 && disk[l - 1] == disk[r]) -- l;
            for(int i = 1; i < r; ++ i) {
                if(disk[i] != -1) continue;
                if(fill_space_if_empty(disk, i, i + (r - l), disk[r])) {
                    fill_space(disk, l, r, -1);
                    break;
                }
            }
            r = l - 1;
        }
        else -- r;
    }
    // for(int i: disk) cerr << i << " ";
    // cerr << "\n";

    int sum = 0;
    for(int i = 0; i < disk.size(); ++ i) {
        if(disk[i] == -1) continue;
        sum += i * disk[i];
    }
    cout << sum << "\n";
}
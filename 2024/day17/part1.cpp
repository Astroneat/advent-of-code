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

int A, B, C;

int opr(int combo) {
    if(combo == 0) return 0;
    if(combo == 1) return 1;
    if(combo == 2) return 2;
    if(combo == 3) return 3;

    if(combo == 4) return A;
    if(combo == 5) return B;
    if(combo == 6) return C;
    assert(false);
}

int ins_ptr;
vector<int> output_buffer;
void exec(int opcode, int combo_opr) {
    switch(opcode) {
    case 0: // adv
        A = A / (int) pow(2, opr(combo_opr));
        break;
    case 1: // bxl
        B = B ^ combo_opr;
        break;
    case 2: // bst
        B = opr(combo_opr) % 8;
        break;
    case 3: // jnz
        if(A != 0) {
            ins_ptr = combo_opr;
            ins_ptr -= 2;
        }
        break;
    case 4: // bxc
        B = B ^ C;
        break;
    case 5: // out
        output_buffer.push_back(opr(combo_opr) % 8);
        break;
    case 6: // bdv
        B = A / (int) pow(2, opr(combo_opr));
        break;
    case 7: // cdv
        C = A / (int) pow(2, opr(combo_opr));
        break;
    };
    ins_ptr += 2;
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    string row;
    getline(cin, row); cin.ignore();
    A = stoll(row.substr(row.find(":") + 2));
    getline(cin, row); cin.ignore();
    B = stoll(row.substr(row.find(":") + 2));
    getline(cin, row); cin.ignore();
    C = stoll(row.substr(row.find(":") + 2));
    cerr << A << " " << B << " " << C << "\n";

    getline(cin, row);
    vector<int> instructions;
    for(char c: row) 
        if(isdigit(c))
            instructions.push_back(c - '0');
    
    while(ins_ptr < instructions.size()) {
        cerr << instructions[ins_ptr] << " " << instructions[ins_ptr + 1] << "\n";
        exec(instructions[ins_ptr], instructions[ins_ptr + 1]);
    }
    for(int i = 0; i < output_buffer.size(); ++ i) {
        cout << output_buffer[i];
        if(i + 1 != output_buffer.size()) cout << ",";
    }
    cout << "\n";
}
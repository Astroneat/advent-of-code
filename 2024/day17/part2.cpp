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
void exec(int opcode, int operand) {
    switch(opcode) {
    case 0: // adv
        A = A / (int) pow(2, opr(operand));
        break;
    case 1: // bxl
        B = B ^ operand;
        break;
    case 2: // bst
        B = opr(operand) % 8;
        break;
    case 3: // jnz
        if(A != 0) {
            ins_ptr = operand;
            ins_ptr -= 2;
        }
        break;
    case 4: // bxc
        B = B ^ C;
        break;
    case 5: // out
        output_buffer.push_back(opr(operand) % 8);
        break;
    case 6: // bdv
        B = A / (int) pow(2, opr(operand));
        break;
    case 7: // cdv
        C = A / (int) pow(2, opr(operand));
        break;
    };
    ins_ptr += 2;
}

void run_program(int A_param, int B_param, int C_param, vector<int> &ins) {
    A = A_param;
    B = B_param;
    C = C_param;
    ins_ptr = 0;
    output_buffer.clear();
    while(ins_ptr < ins.size()) {
        // cerr << ins[ins_ptr] << " " << ins[ins_ptr + 1] << "\n";
        exec(ins[ins_ptr], ins[ins_ptr + 1]);
    }
}

int32_t main() {
    ios_base::sync_with_stdio(0); cin.tie(0);

    vector<int> ins = {2,4,1,7,7,5,0,3,4,4,1,7,5,5,3,0};
    
    int ans = pow(8, 15);
    run_program(ans, 0, 0, ins);
    for(int i: output_buffer) cout << i << " ";
    cout << "\n";
    int match_digit = 15;
    // int iter = 500;
    while(match_digit > 0) {
        // if(iter -- == 0) break;
        // cout << match_digit << "\n";
        for(int i: output_buffer) cout << i << " ";
        cout << "\n";
        
        bool match = true;
        for(int i = 15; i >= match_digit; -- i) {
            match &= output_buffer[i] == ins[i];
        }
        if(match) {
            match_digit = max(0ll, match_digit - 1);
            continue;
        }
        ans += pow(8, match_digit - 1);
        run_program(ans, 0, 0, ins);
    }
    while(output_buffer != ins) {
        for(int i: output_buffer) cout << i << " ";
        cout << "\n";
        ++ ans;
        run_program(ans, 0, 0, ins);
    }
    for(int i: output_buffer) cout << i << " ";
    cout << "\n";
    cout << ans << "\n";
}
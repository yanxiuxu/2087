#include <bits/stdc++.h>

using ld = long double;
using uint = unsigned int;
using ull = unsigned long long;

constexpr int MOD = 998244353;

int qpow(int a,int b){
    int res = 1;
    while(b){
        if(b & 1){
            res = (long long)res * a % MOD;
        }
        a = (long long)a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n = 0;
    std::cin >> n;
    std::vector<std::vector<int>>m(n,std::vector<int>(n + 1,0));
    for(int i = 0;i < n; i ++){
        for(int j = 0;j < n + 1;j ++){
            std::cin >> m[i][j];
            m[i][j] %= MOD;
        }
    }
    int row = 0;
    for(int col = 0;col < n && row < n; col ++){
        int p = -1;
        for(int i = row;i < n; i ++){
            if(m[i][col] != 0){
                p = i;
                break;
            }
        }
        if(p == -1){
            continue;
        }
        std::swap(m[row],m[p]);
        int inv = qpow(m[row][col],MOD - 2);
        for(int j = 0;j <= n; j ++){
            m[row][j] = (long long)m[row][j] * inv % MOD;
        }
        for(int i = 0;i < n; i ++){
            if(i == row || m[i][col] == 0){
                continue;
            }
            int f = m[i][col];
            for(int j = 0;j <= n; j ++){
                m[i][j] = (m[i][j] + (long long)(MOD - f) * m[row][j]) % MOD;
            }
        }
        row ++;
    }
    for(int i = row;i < n; i ++){
        if(m[i][n] != 0){
            std::cout << "No Solution\n";
            return 0;
        }
    }
    if(row < n){
        std::cout << "No Unique Solution\n";
        return 0;
    }
    for(int i = 0;i < n; i ++){
        if(i != 0){
            std::cout << ' ';
        }
        std::cout << m[i][n];
    }
    std::cout << '\n';
    return 0;
}
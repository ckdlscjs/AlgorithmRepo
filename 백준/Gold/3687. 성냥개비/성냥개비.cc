#include <bits/stdc++.h>
using namespace std;
int T, n, num[8] = {0, 0, 1, 7, 4, 2, 0, 8};
long long dp[102];
int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    std::cin >> T;
    dp[2] = 1; dp[3] = 7; dp[4] = 4; dp[5] = 2; dp[6] = 6; dp[7] = 8, dp[8] = 10;
    for(int i = 9; i <= 100; i++)
    {
        dp[i] = 1e16;
        for(int j = 2; j <= 7; j++)
            dp[i] = std::min(dp[i], dp[i-j] * 10 + num[j]);
    }
    while(T--)
    {
        std::cin >> n;
        std::cout << dp[n] << ' ';
        std::string str;
        if(n % 2 == 0) str = std::string(n/2, '1');
        else str = "7" + std::string(n/2-1, '1');
        std::cout << str << '\n';
    }
    return 0;
}

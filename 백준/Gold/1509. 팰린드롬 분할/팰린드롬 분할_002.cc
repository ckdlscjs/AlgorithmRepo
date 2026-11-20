#include <bits/stdc++.h>
using namespace std;
std::string str;
int dp[2'502];
bool palin[2'502][2'502];
int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    std::cin >> str;
    for(int i = 0; i < str.size(); i++)
        palin[i][i] = true;
    for(int i = str.size()-2; i >= 0; i--)
    {
        for(int j = i+1; j < str.size(); j++)
        {
            if(str[i] == str[j] && (j == i + 1 || palin[i+1][j-1]))
                palin[i][j] = true;
        }
    }
    for(int e = 0; e < str.size(); e++)
    {
        dp[e+1] = e+1;
        for(int s = 0; s <= e; s++)
        {
            if(!palin[s][e]) continue;
            dp[e+1] = std::min(dp[e+1], dp[s] + 1);
        }
    }
    std::cout << dp[str.size()];
    return 0;
}

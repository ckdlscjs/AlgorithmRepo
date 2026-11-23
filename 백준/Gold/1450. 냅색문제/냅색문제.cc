#include <bits/stdc++.h>
using namespace std;
#define ll long long
int N, C, arr[31];
int main() 
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    std::cin >> N >> C;
    for(int i = 0; i < N; i++) std::cin >> arr[i];
    std::vector<ll> L, R;
    for(int mask = 0; mask < (1 << N/2); mask++)
    {
        ll cur = 0;
        for(int j = 0; j < N/2; j++)
            if(mask & 1 << j)
                cur += arr[j];
        L.push_back(cur);
    }
    for(int mask = 0; mask < (1 << (N - N/2)); mask++)
    {
        ll cur = 0;
        for(int j = N/2; j < N; j++)
            if(mask & 1 << (j - N/2))
                cur += arr[j];
        R.push_back(cur);
    }
    std::sort(R.begin(), R.end());
    ll ans = 0;
    for(const auto& iter : L)
    {
        int lo = -1, hi = R.size();
        while(lo + 1 < hi)
        {
            int mid = lo + (hi-lo) / 2;
            if(iter + R[mid] <= C) lo = mid;
            else hi = mid;
        }
        ans += hi;
    }
    std::cout << ans;        
    return 0;
}

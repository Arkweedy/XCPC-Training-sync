#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//F.cpp Create time : 2026.11.25 19:51

void solve()
{
    int n, x, y;
    cin >> n >> x >> y;
    i64 q = 1;
    i64 m = 1;
    vector<i64>dp(2);
    dp[1] = 1;
    for(int i = 0;i < n;i++){
        vector<i64>ndp(m * 2 + 1, q * 6);
        for(int j = 0;j <= m;j++){
            for(int k = j;k <= m; k++){
                ndp[j + k] = min(ndp[j + k], max(dp[j] * 4 + dp[k] * 2, dp[k] * 3));
            }
        }
        dp = move(ndp);
        q *= 6;
        m *= 2;
    }
    i64 res = 0;
    for(int i = 0;i <= m;i++){
        i64 u = dp[i];
        if(i128(x) * q >= i128(y) * u){
            res = max(res, (i64)i);
        }
    }
    double ans = double(res) / m;
    cout << fixed << setprecision(15) << ans << endl;
    return;
}

int main()
{
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    int tt = 1;
    cin >> tt;
    while(tt--){
        solve();
    }
    return 0;
}
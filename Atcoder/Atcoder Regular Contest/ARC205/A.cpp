#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//A.cpp Create time : 2026.11.25 05:14

void solve()
{
    int n, q;
    cin >> n >> q;
    vector<string>s(n);
    for(int i = 0;i < n;i++){
        cin >> s[i];
    }
    vector<vector<int>>a(n - 1, vector<int>(n - 1));
    vector<int>dx = {0 ,0, 1, 1}, dy = {0, 1, 0, 1};
    for(int i = 0;i < n - 1;i++){
        for(int j = 0;j < n - 1;j++){
            int ok = 1;
            for(int k = 0; k < 4; k++){
                int nx = i + dx[k], ny = j + dy[k];
                if(s[nx][ny] == '#')ok = 0;
            }
            if(ok)a[i][j] = 1;
        }
    }
    vector<vector<int>>pa = a;
    for(int i = 0;i < n - 1;i++){
        for(int j = 0;j < n - 2;j++){
            pa[i][j + 1] += pa[i][j];
        }
    }
    for(int i = 0;i < n - 2;i++){
        for(int j = 0;j < n - 1;j++){
            pa[i + 1][j] += pa[i][j];
        }
    }
    
    while(q--){
        int u, d, l, r;
        cin >> u >> d >> l >> r;
        u--, d--, l--, r--; 
        d--,r--;
        int ans = pa[d][r];
        if(u > 0)ans -= pa[u - 1][r];
        if(l > 0)ans -= pa[d][l - 1];
        if(u > 0 && l > 0)ans += pa[u - 1][l - 1];
        cout << ans << endl;
    }
    return;
}

int main()
{
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    int tt = 1;
    //cin >> tt;
    while(tt--){
        solve();
    }
    return 0;
}
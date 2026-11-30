#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//B.cpp Create time : 2026.11.27 23:02

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int>deg(n);
    for(int i = 0;i < m;i++){
        int u, v;
        cin >> u >> v;
        u--,v--;
        deg[u]++;
        deg[v]++;
    }
    int cnt = 0;
    for(int i = 0;i < n;i++){
        cnt += (n - 1 - deg[i]) % 2;
    }
    i64 ans = 1ll * n * (n - 1) / 2 - cnt / 2;
    cout << ans << endl;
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
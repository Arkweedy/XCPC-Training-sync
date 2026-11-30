#include<bits/stdc++.h>

using ll = long long;
using i64 = long long;

using namespace std;

void solve()
{
    int n, m, q;
    cin >> n >> m >> q;
    map<pair<int,int>, i64>mp;
    for(int i = 0;i < q;i++){
        int x, y, h;
        cin >> x >> y >> h;
        mp[{x, y}]++;
    }
    int ans = 0;

    vector<pair<int,int>>pos;
    for(auto [pr, v] : mp){
        pos.push_back(pr);
    }

    for(auto pr : pos){
        auto [x, y] = pr;
        if((x != 1 && x != n) || (y != 1 && y != m)){
            cout << -1 << endl;
            return;
        }
        int rx = n - x + 1, ry = m - y + 1;
        if(mp[{rx, ry}] != mp[{x, y}]){
            ans += abs(mp[{rx, ry}] - mp[{x, y}]);
            mp[{rx, ry}] = mp[{x, y}];
        }
    }
    cout << ans << endl;
    return;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int tt = 1;
    cin >> tt;
    while(tt--){
        solve();
    }
    return 0;
}

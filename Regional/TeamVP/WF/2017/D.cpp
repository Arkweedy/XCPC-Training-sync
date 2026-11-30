#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//D.cpp Create time : 2026.11.26 01:05

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<pair<int,int>>a(n), b(m);
    for(auto &[x, y] : a){
        cin >> x >> y;
    }
    for(auto &[x, y] : b){
        cin >> x >> y;
    }

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());

    vector<pair<int,int>>na, nb;

    for(int i = n - 1;i >= 0;i--){
        auto [x, y] = a[i];
        while(!na.empty() && na.back().second >= y)na.pop_back();
        na.push_back(a[i]);
    }
    for(int i = 0;i < m;i++){
        auto [x, y] = b[i];
        while(!nb.empty() && nb.back().second <= y)nb.pop_back();
        nb.push_back(b[i]);
    }

    a = move(na);
    b = move(nb);
    n = a.size();
    m = b.size();

    reverse(a.begin(), a.end());

    vector<pair<int,int>>c;
    for(auto [u, v] : a){
        auto it = lower_bound(b.begin(), b.end() , make_pair(u + 1, v + 1));
        if(it == b.end())continue;
        auto [x, y] = *it;
        if(x > u && y > v)c.emplace_back(u, v);
    }
    
    a = move(c);
    n = a.size();

    auto calc = [&](int i, int j)->i64
    {
        return 1ll * max(b[j].first - a[i].first, 0) * max(b[j].second - a[i].second, 0);
    };

    i64 ans = 0;
    auto cdq = [&](this auto&&cdq, int l, int r, int ql ,int qr)->void
    {
        if(l > r)return;
        if(l == r){
            for(int i = ql;i <= qr;i++){
                ans = max(ans, calc(l, i));
            }
            return;
        }
        int m = l + r >> 1;
        int qm = ql;
        i64 res = calc(m, ql);
        for(int i = ql + 1;i <= qr;i++){
            if(calc(m, i) > res){
                res = calc(m, i);
                qm = i;
            }
        }
        ans = max(ans, res);
        cdq(l, m - 1, ql, res != 0 ? qm : qr);
        cdq(m + 1, r, res != 0 ? qm : ql, qr);
        return;
    };

    cdq(0, n - 1, 0, m - 1);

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
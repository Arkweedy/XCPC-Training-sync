#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//F.cpp Create time : 2026.11.25 03:43

void solve()
{
    vector<int>c(6);
    for(int i = 0;i < 6;i++){
        cin >> c[i];
    }
    vector<vector<pair<int,int>>>a(6);
    for(int i = 0;i < 6;i++){
        a[i].resize(c[i]);
        for(auto &[x, y] : a[i]){
            cin >> x >> y;
        }
        sort(a[i].begin(), a[i].end());
    }

    auto merge = [&](vector<pair<int,int>>a, vector<pair<int,int>>b)->vector<pair<int,int>>
    {
        vector<pair<int,int>>c;
        for(auto [x, y] : a){
            for(auto [u, v] : b){
                c.emplace_back(x + u, y + v);
            }
        }
        sort(c.begin(), c.end());
        vector<pair<int,int>>res;
        for(auto [x, y] : c){
            while(!res.empty() && res.back().second <= y){
                res.pop_back();
            }
            res.emplace_back(x, y);
        }
        return res;
    };

    auto f = merge(a[0], merge(a[1], a[2]));
    auto g = merge(a[3], merge(a[4], a[5]));
    reverse(g.begin(), g.end());

    constexpr double M = 1e16;
    constexpr int P = 1e8;

    auto calc = [&](pair<int,int>a, pair<int,int>b)->double
    {
        return 1 + 1.0 * min(a.first + b.first, P) * (a.second + b.second) / M;
    };

    double ans = 0;
    auto cdq = [&](this auto&&cdq, int l, int r, int ql ,int qr)->void
    {
        if(l > r)return;
        if(l == r){
            for(int i = ql; i <= qr;i++){
                ans = max(ans, calc(f[l], g[i]));
            }
            return;
        }
        int m = l + r >> 1;
        int qm = ql;
        double res = calc(f[m], g[ql]);
        for(int i = ql + 1;i <= qr;i++){
            if(calc(f[m], g[i]) > res){
                qm = i;
                res = calc(f[m], g[i]);
            }
        }
        ans = max(ans, res);
        cdq(l, m - 1, ql, qm);
        cdq(m + 1, r, qm, qr);
        return;
    };
    cdq(0, f.size() - 1, 0, g.size() - 1);
    cout << fixed << setprecision(15) << ans << endl;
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
#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//D.cpp Create time : 2026.11.25 05:46

class DSU
{
    int n;
    vector<int>fa;
    vector<int>sz;
public:
    int scc;

    DSU(int n)
    {
        this->n = n;
        scc = n;
        fa.resize(n);
        sz.resize(n);
        for (int i = 0; i < n; i++) {
            fa[i] = i;
            sz[i] = 1;
        }
    }

    int find(int p)
    {
        return fa[p] == p ? p : (fa[p] = find(fa[p]));
    }

    bool same(int u, int v)
    {
        return find(u) == find(v);
    }

    int size(int p)
    {
        return sz[find(p)];
    }

    bool merge(int u, int v)
    {
        int fu = find(u), fv = find(v);
        if (fu == fv) {
            return false;
        }
        else {
            if (sz[fu] < sz[fv]) {
                swap(fu, fv);
            }
            scc--;
            sz[fu] += sz[fv];
            fa[fv] = fu;
            return true;
        }
    }
};

void solve()
{
    int n;
    cin >> n;
    vector<int>a(n + 1), b(n + 1);
    for(int i = 0; i < n; i++){
        cin >> a[i];
        a[n] ^= a[i];
    }
    for(int i = 0; i < n; i++){
        cin >> b[i];
        b[n] ^= b[i];
    }

    map<int,int>ma, mb;
    for(auto x : a){
        ma[x]++;
    }
    for(auto x : b){
        mb[x]++;
    }

    if(ma != mb){
        cout << -1 << endl;
        return;
    }

    DSU dsu(n + 1);
    map<int,vector<int>>mpa;
    int cnt = 0;
    for(int i = 0;i <= n;i++){
        if(a[i] != b[i] || i == n)mpa[a[i]].push_back(i);
        else cnt++;
    }

    for(auto [x, vec] : mpa){
        for(auto p : vec){
            dsu.merge(vec[0], p);
        }
    }
    for(int i = 0;i <= n;i++){
        if(a[i] != b[i] || i == n)dsu.merge(i, mpa[b[i]][0]);
    }
    int ans = n + 1 - cnt + (dsu.scc - cnt) - 2;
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
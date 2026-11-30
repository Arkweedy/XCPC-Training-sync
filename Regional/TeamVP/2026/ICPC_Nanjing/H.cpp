#include<bits/stdc++.h>

using ll = long long;
using i64 = long long;

using namespace std;
const int N = 4e5 + 9;
const ll M = 998244353;
ll fac[N],inv[N];
ll po(ll a,ll b)
{
    ll ans = 1;
    while(b)
    {
        if(b & 1) ans = ans * a % M;
        b >>= 1;
        a = a * a % M;
    }
    return ans;
}
ll C(ll a,ll b)
{
    if(b > a || b < 0) return 0;
    return fac[a] * inv[b] % M * inv[a - b] % M;
}
int n,k;
ll sz[N],a[N],maxa[N];
vector<int> adj[N];
ll ans;
ll pp;
void dfs(int c,int f)
{
    for(const int son : adj[c])
    {
        if(son == f) continue;
        dfs(son,c);
        sz[c] += sz[son];
        maxa[c] = max(maxa[c],maxa[son]);
    }
    if(c != 1)
    {
        ll te = maxa[c] * C(n-1-sz[c],k-(sz[c] - 1)) % M;
        ans = (ans + te * pp % M)%M;
    }

    //cerr << c << ' ' << maxa[c] << ' ' << pp << ' ' << ans << '\n';
}
void dd(int c,int f,ll cur)
{
    int id1 = 0,id2 = 0;
    for(const int son : adj[c])
    {
        if(son == f) continue;
        if(maxa[son] > maxa[id1])
        {
            id2 = id1;
            id1 = son;
        }
        else if(maxa[son] > maxa[id2])
        {
            id2 = son;
        }
    }

    for(const int son  : adj[c])
    {
        if(son == f) continue;
        ll tt = cur;
        if(id1 == son) tt = max(tt,maxa[id2]);
        else tt = max(tt,maxa[id1]);
        ll te =  tt * C(sz[son] - 1,k - (n - sz[son] - 1)) % M;
        ans = (ans + te * pp % M)%M;
        dd(son,c,max(tt,a[son]));
    }
}
void solve()
{
    cin >> n  >> k;
    maxa[0] = a[0] = 0;
    pp = po(C(n-1,k),M-2);
    ans = 0;
    for(int i = 1;i <= n;i++)
    {
        cin >> a[i];
        maxa[i] = a[i];
        sz[i] = 1;
        adj[i].clear();
    }
    for(int i = 1;i < n;i++)
    {
        int u,v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    dfs(1,1);
    dd(1,1,a[1]);
    cout << ans << '\n';
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    fac[0] = 1;
    for(ll i = 1;i < N ;i++) fac[i] = fac[i-1] * i % M;
    inv[N-1] = po(fac[N-1],M-2);
    for(ll i = N-2;i >= 0;i--) inv[i] = inv[i+1] * (i+1)%M;
    int tt = 1;
    cin >> tt;
    while(tt--){
        solve();
    }
    return 0;
}

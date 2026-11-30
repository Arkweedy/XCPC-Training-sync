#include<bits/stdc++.h>

using ll = long long;
using i64 = long long;
using namespace std;
using ii = __int128;
using pll = pair<ii,ii>;
struct P
{
    ii a;
    ii b;
    bool operator<(const P & p) const
    {
        return a * p.b < b * p.a;
    }
    bool operator==(const P & p) const
    {
        return a * p.b == b * p.a;
    }    
}
map<P,int> m;
int cal(P r, pll v1, pll v2)
{
    int ans = 0;
    auto [x1,y1] = v1;
    auto [x2,y2] = v2;
    P p1 = {x1 * x1 + y1 * y1,1};
    P p2 = {x2 * x2 + y2 * y2,1};
    P p3  ={ (x1 * y2 - x2 * y1) * (x1 * y2 - x2 * y1),4 * ((y1-y2) * (y1 * y2) + (x1 - x2) * (x1-x2))};
    if(p2 == r) ans--;
    if(p1 < r && p2 < r)
    {

    }
    else if(p1 >= r && p2 < r) ans++;
    else if(p1 < r && p2 >= r) ans++;
    else
    {
        if(r < p3) ans += 2;
        else if(r == p3) ans++;
        else
        {

        }
    }
    return ans;
}
void ope1(pll v1,pll v2) // v1 real , v2 virtual
{
    auto [x1,y1] = v1;
    auto [x2,y2] = v2;
    vector<P> v;
    v.push_back({x1 * x1 + y1 * y1,1});
    v.push_back({x2 * x2 + y2 * y2,1});
    v.push_back({(x1 * y2 - x2 * y1) * (x1 * y2 - x2 * y1),4 * ((y1-y2) * (y1 * y2) + (x1 - x2) * (x1-x2))});
    sort(v.begin(),v.end());
    erase(v.begin(),unique(v.begin(),v.end()));
    for(int i = 0;i < v.size();i++)
    {
        m[v[i]] = 0;
    }
    for(int i = 0;i + 1 < v.size();i++)
    {
        auto [a1,b1] = v[i];
        auto [a2,b2] = v[(i+1)];
        P temp;
        temp = {a1 * b2 + a2 * b1,2 * b1 * b2};
        m[temp] = 0;
    }
}
void ope2(pll v1,pll v2)
{
    auto [x1,y1] = v1;
    auto [x2,y2] = v2;
    vector<P> v;
    v.push_back({x1 * x1 + y1 * y1,1});
    v.push_back({x2 * x2 + y2 * y2,1});
    v.push_back({(x1 * y2 - x2 * y1) * (x1 * y2 - x2 * y1),4 * ((y1-y2) * (y1 * y2) + (x1 - x2) * (x1-x2))});
    sort(v.begin(),v.end());
    erase(v.begin(),unique(v.begin(),v.end()));
    for(int i = 0;i  < v.size();i++)
    {
        int cnt = cal(v[i],v1,v2);;
        m[v[i]] += cnt;
        auto it = m.find(v[i]);
        ++it;
        if(it != m.end())
        {
            auto [p,w] = *it;
            m[p] -= cnt;
        }
    }
    for(int i = 0;i + 1 < v.size();i++)
    {
        auto [a1,b1] = v[i];
        auto [a2,b2] = v[(i+1)];
        P temp;
        temp = {a1 * b2 + a2 * b1,2 * b1 * b2};
        int cnt = cal(temp,v1,v2);
        m[v[i+1]]--;
        auto it = m.find(v[i]);
        ++it;
        if(it != m.end())
        {
            auto [p,w] = *it;
            m[p] -= cnt;
        }
    }
}
void solve()
{
    int n;
    cin >> n;
    vector<pll> v(n);
    for(int i = 0;i < n;i++)
    {
        ll uu,vv;
        cin >> uu >> vv;
        v[i] = {uu,vv};
    } 
    m.clear();
    for(int i = 0;i < n;i++)
    {
        ope1(v[i],v[(i+1)%n]);
    }
    for(int i = 0;i < n;i++)
    {
        ope2(v[i],v[(i+1)%n]);
    }
    int ans = 0;
    ll cur = 0;
    for(const auto [p,w] : m)
    {
        cur += w;
        ans = max(ans,cur);
    }
    cout << ans << '\n';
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
`
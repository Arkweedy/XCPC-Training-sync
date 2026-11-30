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
        if(b * p.b > 0) return a * p.b < b * p.a;
        else return a * p.b >= b * p.a;
    }
    bool operator==(const P & p) const
    {
        return a * p.b == b * p.a;
    }    
    bool operator >= (const P & p) const
    {
        if(b * p.b > 0) return a * p.b >= b * p.a;
        else return a * p.b < b * p.a;
    }                                                                                                             
};
map<pair<P, int>,int> m;
ii abs(ii x)
{
    if(x < 0) return -x;
    return x;
}

int cal(P r, pll v1, pll v2)
{
    int ans = 0;
    auto [x1,y1] = v1;
    auto [x2,y2] = v2;
    P p1 = {x1 * x1 + y1 * y1,1};
    P p2 = {x2 * x2 + y2 * y2,1};
    P p3 = {abs((x1 * y2 - x2 * y1) * (x1 * y2 - x2 * y1)),((y1-y2) * (y1 - y2) + (x1 - x2) * (x1-x2))};
    //if(p2 == r) ans--;


    if(p1 < r && p2 < r)
    {
        return 0;
    }

    if(p1 >= r && p2 < r) {
        return 1;
    }
    if(p1 < r && p2 >= r) {
        return 1;
    }

    ii x3 = y1 - y2, y3 = x2 - x1;
    ii t1 = x3 * y1 - x1 * y3;
    ii t2 = x3 * y2 - x2 * y3;

    if(t1 > 0)t1 = 1;
    if(t1 < 0)t1 = -1;
    if(t2 > 0)t2 = 1;
    if(t2 < 0)t2 = -1;

    ii dot =  t1 * t2;

    if(p1 == r && p2 == r){
        return 2;
    }

    if(p1 == r && r < p2){
        if(t1 * t2 <= 0){
            if(p3 < r)return 2;
            else if(p3 == r)return 1;
            else return 0;
        }
        else{
            return 1;
        }
    }
    if(r < p1 && p2 == r){
        if(t1 * t2 <= 0){
            if(p3 < r)return 2;
            else if(p3 == r)return 1;
            else return 0;
        }
        else{
            return 1;
        }
    }

    if(r < p1 && r < p2){
        if(t1 * t2 <= 0){
            if(p3 < r)return 2;
            else if(p3 == r)return 1;
            else return 0;
        }
        else{
            return 0;
        }
    }
}

void ope2(pll v1,pll v2)
{
    auto [x1,y1] = v1;
    auto [x2,y2] = v2;

    vector<P> v;

    v.push_back({x1 * x1 + y1 * y1,1});
    v.push_back({x2 * x2 + y2 * y2,1});
    v.push_back({abs((x1 * y2 - x2 * y1) * (x1 * y2 - x2 * y1)), ((y1-y2) * (y1 - y2) + (x1 - x2) * (x1-x2))});
    sort(v.begin(),v.end());
    v.erase(unique(v.begin(),v.end()),v.end());

    int pre = 0;
    for(int i = 0;i + 1 < v.size();i++)
    {
        int cnt = cal(v[i],v1,v2);
        m[{v[i], 0}] += cnt - pre;
        pre = cnt;
        
        auto [a1,b1] = v[i];
        auto [a2,b2] = v[(i+1)];
        P temp;
        temp = {a1 * b2 + a2 * b1,2 * b1 * b2};
        int cnt2 = cal(temp,v1,v2);
        m[{v[i], 1}] += cnt2 - pre;
        pre = cnt2;
    }
    m[{v.back(), 0}] += cal(v.back(), v1, v2)-pre;
    m[{v.back(), 1}] += -cal(v.back(), v1, v2);

    ii len = x1 * x1 + y1 * y1;
    P xx = {len, 1};
    m[{xx, 0}] += -1;
    m[{xx, 1}] += 1;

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
    // for(int i = 0;i < n;i++)
    // {
    //     ope1(v[i],v[(i+1)%n]);
    // }
    for(int i = 0;i < n;i++)
    {
        ope2(v[i],v[(i+1)%n]);
    }
    int ans = 0;
    int cur = 0;
    int st = -1;
    for(const auto [pr,w] : m)
    {
        auto [p, pre] = pr;
        cur += w;
        cerr << double(p.a) / p.b << endl;
        //cerr << w << " " << cur << endl;
        if(st == -1 || st == pre){
            st = pre;
            continue;
        }
        st = pre;
        ans = max(ans,cur);
    }
    ans = max(ans,cur);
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

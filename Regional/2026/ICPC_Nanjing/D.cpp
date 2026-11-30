#include<bits/stdc++.h>
#define N 5009

using ll = long long;
using i64 = long long;

using namespace std;
struct node{
    ll a,b,ma;
};
vector<node> ve[N];
void add(int p,ll a,ll b){
    while(ve[p].size()&&ve[p].back().a<=a) ve[p].pop_back();
    ll con=a+b;
    if(ve[p].size()) con=max(con,ve[p].back().ma);
    ve[p].push_back({a,b,con});
}
void solve()
{
    int n,m;cin>>n>>m;
    ll ans=0;
    for(int i=0;i<=m;i++) ve[i].clear();
    for(int i=0;i<=m;i++) ve[i].push_back({0,0,0});
    vector<pair<int,int>> v;
    for(int i=1;i<=n;i++){
        pair<int,int> d;
        cin>>d.first>>d.second;
        v.push_back(d);
    }
    sort(v.begin(),v.end());
    for(auto [w,c]:v){
        
    
        for(int j=m;j>=c;j--){
            int f=j-c;
            while(ve[f].size()&&ve[f].back().a+1<w) ve[f].pop_back();

            if(ve[f].size()){
                auto [a,b,ma]=ve[f].back();
                ans=max(ans,ma+w);
            //    cout<<w<<' '<<c<<' '<<ma<<' '<<endl;
                add(j,ma,w);
            }
        }

    }

    cout<<ans<<'\n';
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

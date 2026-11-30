#include<bits/stdc++.h>

using ll = long long;
using i64 = long long;

using namespace std;
struct node{
    int a[7];
};
ll ans;
ll v[10]={0,1000,200,300,400,500,600};
void dfs(node t,int p,ll sum){
    if(p==3){


        ll mi=1e9,mii=1e9;
        for(int i=1;i<=6;i++){
            mi=min(mi,1ll*t.a[i]);
            if(i>1) mii=min(mii,1ll*t.a[i]);
        }
        if(mi<0) return ;


        for(int j=0;j<=2;j++){

            

            int s=mii-j;
            if(s<0) continue;
            ll ss=sum+s*1ll*750;

            node tt=t;
            for(int j=2;j<=6;j++) {
                tt.a[j]-=s;
                ll g=tt.a[j]/3;
                ss+=g*v[j];
            }


            ll mi1=min(tt.a[1],s);

            for(int use=mi1-2;use<=mi1;use++){
                if(use<0) continue;

                ll con=ss;
                con+=1ll*use*750;
                ll lef=tt.a[1]-use;
                con+=lef/3*1ll*v[1];
                ans=max(ans,con);
            }
        }




        return ;
    }
    for(int i=0;i<3;i++){
        node tt=t;
        if(p==0){
            tt.a[1]-=i;
            dfs(tt,p+1,sum+i*100);
        }
        else if(p==1){
            tt.a[5]-=i;
            dfs(tt,p+1,sum+i*50);
        }
        else {
            for(int j=1;j<=5;j++) tt.a[j]-=i;
            dfs(tt,p+1,sum+i*500);
        }
    }
}
void solve()
{   
    node t;
    for(int i=1;i<=6;i++)  cin>>t.a[i];
    ans=0;
    dfs(t,0,0);
    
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

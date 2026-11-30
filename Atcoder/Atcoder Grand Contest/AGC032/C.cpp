#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//C.cpp Create time : 2026.11.25 06:15

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<pair<int,int>>e(m);
    vector<int>d(n);
    for(auto &[u, v] : e){
        cin >> u >> v;
        u--, v--;
        d[u]++;
        d[v]++;
    }

    int d4 = 0, d6 = 0;
    vector<int>d4v;

    for(int i = 0;i < n;i++){
        if(d[i] % 2 == 1){
            cout << "No" << endl;
            return;
        }
        if(d[i] == 4){
            d4++;
            d4v.push_back(i);
        }
        else if(d[i] >= 6){
            d6++;
        }
    }
    int cnt = 0;

    if(d6 >= 1){
        cout << "Yes" << endl;
    }
    else if(d4 >= 3){
        cout << "Yes" << endl;
    }
    else if(d4 == 2){
        int ok = 1;
        int x = d4v[0], y = d4v[1];
        if(x > y)swap(x, y);
        for(auto [u, v] : e){
            if(u > v)swap(u, v);
            if(x == u && y == v)ok = 0;
        }
        if(ok){
            cout << "Yes" << endl;
        }
        else{
            cout << "No" << endl;
        }
    }
    else{
        cout << "No" << endl;
    }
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
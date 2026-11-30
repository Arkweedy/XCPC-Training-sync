#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//D.cpp Create time : 2026.11.28 00:23

void solve()
{
    int n;
    cin >> n;
    vector<vector<int>>g(n);
    vector<int>fa(n, -1);
    for(int i = 1;i < n;i++){
        int f;
        cin >> f;
        f--;
        fa[i] = f;
    }

    vector<int>sz(n, 1);
    for(int i = n - 1;i > 0;i--){
        sz[fa[i]] += sz[i];
    }

    for(auto & vec : g){
        sort(vec.begin(), vec.end(), [&](int i, int j)->bool
        {
            return sz[i] > sz[j]; 
        });
    }

    auto dfs = [&](this auto&&dfs, int p, int k)->int
    {
        int 
    };

}

int main()
{
    std::ios::sync_with_stdio(0);
    std::cin.tie(0);
    int tt = 1;
    cin >> tt;
    while(tt--){
        solve();
    }
    return 0;
}
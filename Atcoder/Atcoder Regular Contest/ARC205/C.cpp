#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//C.cpp Create time : 2026.11.27 23:11

void solve()
{
    int n;
    cin >> n;
    vector<int>s(n), t(n);
    for(int i = 0;i < n;i++){
        cin >> s[i] >> t[i];
    }

    vector<int>seq(n);
    iota(seq.begin(), seq.end(), 0);
    sort(seq.begin(), seq.end(), [&](int i, int j)->bool
    {
        return s[i] < s[j];
    });

    int ok = 1;

    vector<vector<int>>g(n);
    vector<int>indeg(n);

    auto add = [&](int u, int v)->void //u -> v
    {
        g[u].push_back(v);
        indeg[v]++;
    };

    for(int i = 0;i < n - 1;i++){
        int l = seq[i], r = seq[i + 1];
        if(t[r] < t[l]){
            ok = 0;
            break;
        }  
        if(t[l] > s[r]){
            add(r, l);
        }
        if(s[l] > t[r]){
            add(l, r);
        }
    }

    if(!ok){
        cout << "No" << endl;
        return;
    }

    vector<int>ans;
    for(int i = 0;i < n;i++){
        if(indeg[i] == 0){
            ans.push_back(i);
        }
    }

    for(int i = 0;i < n;i++){
        int p = ans[i];
        for(auto x : g[p]){
            indeg[x]--;
            if(indeg[x] == 0)ans.push_back(x);
        }
    }

    cout << "Yes" << endl;
    for(int i = 0;i < n;i++){
        cout << ans[i] + 1 << " ";
    }
    cout << endl;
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
#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//G.cpp Create time : 2026.11.27 00:50

void solve()
{
    int n;
    string st;
    cin >> n >> st;
    vector<vector<int>>g(n);
    for(int i = 0;i < n - 1;i++){
        int u, v;
        cin >> u >> v;
        u--, v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int>del(n);
    vector<int>vs(n);

    vector<int>pre(n, -1), fa(n, -1);
    vector<int>sz(n, 1), w(n, 0);

    auto getmid = [&](int s)->int
    {
        vector<int>ord;
        ord.push_back(s);
        for(int i = 0;i < ord.size();i++){
            int p = ord[i];
            for(auto s : g[p]){
                if(!del[s] && s != fa[p]){
                    fa[s] = p;
                    ord.push_back(s);
                }
            }
        }
        int sum = ord.size();
        for(int i = ord.size() - 1;i >= 0;i--){
            int p = ord[i];
            w[p] = max(w[p], sum - sz[p]);
            if(fa[p] != -1){
                sz[fa[p]] += sz[p];
                w[fa[p]] = max(w[fa[p]], sz[p]);
            }
        }
        int mid = -1;
        for(auto x : ord){
            if(w[x] <= sum / 2){
                mid = x;
            }
        }
        for(auto x : ord){
            sz[x] = 1;
            fa[x] = -1;
            w[x] = 0;
        }
        return mid;
    };

    auto getlist = [&](int u, int v)->vector<int>
    {
        if(u == v)assert(0);
        queue<int>q;
        vector<int>vsp;
        q.push(u);
        vs[u] = 1;
        vsp.push_back(u);
        while(!q.empty()){
            int p = q.front();
            q.pop();
            for(auto s : g[p]){
                if(!vs[s] && !del[s]){
                    vs[s] = 1;
                    pre[s] = p;
                    vsp.push_back(s);
                    q.push(s);
                    if(s == v)goto out;
                }
            }
        }
        out:
        vector<int>res;
        int p = v;
        while(p != u){
            res.push_back(p);
            p = pre[p];
        }
        res.push_back(u);
        for(auto p : vsp){
            vs[p] = 0;
            pre[p] = 0;
        }
        
        return res;
    };

    vector<int>dif(n);
    for(int i = 0;i < n;i++){
        dif[i] = (st[i] == 'B' ? 0 : 1);
    }
    vector<array<int, 3>>c(n, {0, 0, 0});

    vector<vector<int>>comp;

    // white -> 1
    // black -> 0
    auto dfs = [&](this auto&&dfs, int p, int fa)->void
    {
        if(fa != -1) comp.back().push_back(p);
        c[p][dif[p]]++;
        for(auto s : g[p]){
            if(del[s])continue;
            if(s == fa)continue;
            if(st[p] != st[s] && dif[p] == 2)continue;
            if(fa == -1)comp.emplace_back();
            if(st[p] != st[s])dif[s] = dif[p] + 1;
            else dif[s] = dif[p];
            c[s] = c[p];
            dfs(s, p);
        }
    };
   

    vector<int>v0(n + 1, -1);
    vector<int>v2(n + 1, -1);

    auto clear = [&]()->void
    {
        for(auto v : comp){
            for(auto p : v){
                if(dif[p] == 0)v0[c[p][0]] = -1;
                if(dif[p] == 2 && c[p][1] == c[p][2] && c[p][1] - c[p][0] > 0){
                    v2[c[p][1] - c[p][0]] = -1;
                }
                c[p] = {0, 0, 0};
                dif[p] = (st[p] == 'B' ? 0 : 1);
            }
        }
        comp.clear();
    };

    auto find = [&](int s)->vector<int>
    {
        int rt = getmid(s);
        vector<int>res;
        if(st[rt] == 'B'){ // rt = 1
            //cerr << "Black rt = " << rt << " " << endl;
            dfs(rt, -1);
            comp.push_back({rt});
            int cnt = 0;
            for(auto vec : comp){
                cnt += vec.size();
            }
        
            for(auto vec : comp){
                for(auto p : vec){
                    if(st[p] == 'W')continue;
                    if(dif[p] == 0){    
                        if(v2[c[p][0] - 1] != -1){
                            res = getlist(p, v2[c[p][0] - 1]);
                            goto out1;
                        }
                    }
                    else {
                        if(c[p][1] == c[p][2]){
                            if(c[p][0] == c[p][1]){
                                res = getlist(rt, p);
                                goto out1;
                            }
                            else if(c[p][1] - c[p][0] > 0 && v0[c[p][1] - c[p][0] + 1] != -1){
                                res = getlist(p, v0[c[p][1] - c[p][0] + 1]);
                                goto out1;
                            }
                        }
                    }
                }
                for(auto p : vec){
                    if(st[p] == 'W')continue;
                    if(dif[p] == 0)v0[c[p][0]] = p;
                    if(dif[p] == 2 && c[p][1] == c[p][2] && c[p][1] - c[p][0] > 0){
                        v2[c[p][1] - c[p][0]] = p;
                    }
                }
            }
            out1 :
            clear();
        }
        else{ // 'W' 
            dfs(rt, -1);
            comp.push_back({rt});
            map<pair<int,int>, int>mp;
            for(auto vec : comp){
                for(auto p : vec){
                    if(dif[p] == 2 && c[p][2] >= c[p][1]){
                        if(mp.count({c[p][2] - c[p][1] + 1, c[p][2]})){
                            res = getlist(p, mp[{c[p][2] - c[p][1] + 1, c[p][2]}]);
                            goto out2;
                        }
                    }
                }
                for(auto p : vec){
                    if(dif[p] == 2 && c[p][2] >= c[p][1]){
                        mp[{c[p][1], c[p][2]}] = p;
                    }
                }
            }
            out2:
            clear();
        }
        if(res.empty()){
            res.push_back(rt);
        }
        return res;
    };

    queue<int>a;
    a.push(0);

    vector<pair<int,int>>ans;

    while(!a.empty()){
        int p = a.front();
        a.pop();
        auto v = find(p);
        if(v.size() > 1){
            ans.emplace_back(v[0], v.back());
        }
        for(auto u : v){
            del[u] = 1;
        }
        for(auto u : v){
            for(auto x : g[u]){
                if(!del[x]){
                    a.push(x);
                }
            }
        }
    }

    cout << ans.size() << endl;
    for(auto [x, y] : ans){
        cout << x + 1 << " " << y + 1 << endl;
    }
    return;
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
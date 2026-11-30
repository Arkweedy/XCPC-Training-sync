#include<bits/stdc++.h>
using i64 = long long;
using u32 = unsigned int;
using u64 = unsigned long long;
using i128 = __int128;

using namespace std;

//D.cpp Create time : 2026.11.23 15:40

constexpr int P = 998244353;

template <typename T>
struct Fenwick {
    int n;
    vector<T> a;

    Fenwick(int n_ = 0) { init(n_); }

    void init(int n_) {
        n = n_;
        a.assign(n, T{});
    }

    void add(int x, const T &v) {
        for (int i = x + 1; i <= n; i += i & -i) {
            a[i - 1] = (a[i - 1] + v) % P;
        }
    }

    //[0,x)
    T sum(int x) {
        T ans{};
        for (int i = x; i > 0; i -= i & -i) {
            ans = (ans + a[i - 1]) % P;
        }
        return ans;
    }

    //[l,r)
    T query(int l, int r) { return sum(r) - sum(l); }

    // 返回 sum(x) 小于等于 k 的最大的 x
    int select(const T &k) {
        int x = 0;
        T cur{};
        for (int i = 1 << __lg(n); i; i /= 2) {
            if (x + i <= n && cur + a[x + i - 1] <= k) {
                x += i;
                cur = cur + a[x - 1];
            }
        }
        return x;
    }
};

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<pair<int,int>>a(n),b(m);
    for(auto &[x, y] : a){
        cin >> x >> y;
    }
    for(auto &[x, y] : b){
        cin >> x >> y;
    }

    vector<int>sa, sb;
    for(int i = 0;i < n;i++){
        sa.push_back(a[i].first);
        sb.push_back(a[i].second);
    }
    for(int i = 0;i < m;i++){
        sa.push_back(b[i].first);
        sb.push_back(b[i].second);
    }
    sort(sa.begin(), sa.end());
    sa.erase(unique(sa.begin(), sa.end()), sa.end());

    sort(sb.begin(), sb.end());
    sb.erase(unique(sb.begin(), sb.end()), sb.end());

    int ta = sa.size(), tb = sb.size();

    for(auto &[x, y] : a){
        x = lower_bound(sa.begin(), sa.end(), x) - sa.begin();
        y = lower_bound(sb.begin(), sb.end(), y) - sb.begin();
    }
    for(auto &[x, y] : b){
        x = lower_bound(sa.begin(), sa.end(), x) - sa.begin();
        y = lower_bound(sb.begin(), sb.end(), y) - sb.begin();
    }    

    vector<pair<int,int>>la(ta, {-1, -1}), lb(ta, {-1, -1});
    for(int i = 0;i < n;i++){
        la[a[i].first] = {a[i].second, i};
    }
    for(int i = 0;i < m;i++){
        lb[b[i].first] = {b[i].second, i};
    }

    vector<int>p(n + 1, -1);
    for(int i = 0;i < ta;i++){
        if(la[i].first != lb[i].first && la[i].first != -1){
            p[la[i].second + 1] = lb[i].second + 1;
        }
    }

    Fenwick<int> t(m + 2);
    t.add(0, 1);
    for(int i = 1;i <= n;i++){
        if(p[i] != -1){
            t.add(p[i], t.sum(p[i]));
        }
    }

    int ans = t.sum(m + 1);
    cout << ans << endl;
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
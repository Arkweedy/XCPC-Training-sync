#include<bits/stdc++.h>

using ll = long long;
using i64 = long long;

using namespace std;

void solve()
{
    int n;
    cin >> n;
    string s;
    cin >> s;
    int p = 0;

    auto val = [&](int p)->int
    {
        if(s[p] == 'X')return 10;
        else if(s[p] == '/')return 10 - (s[p - 1] - '0');
        else return s[p] - '0';
    };

    auto r19 = [&]()->int
    {
        int res = 0;
        if(s[p] == 'X'){
            res += val(p) + val(p + 1) + val(p + 2);
            p++;
        }
        else{
            res += val(p) + val(p + 1);
            if(s[p + 1] == '/')res += val(p + 2);
            p += 2;
        }
        return res;
    };

    auto r10 = [&]()->int
    {
        int res = 0;
        if(s[p] == 'X'){
            res += val(p) + val(p + 1) + val(p + 2);
            p += 3;
        }
        else{
            res += val(p) + val(p + 1);
            if(s[p + 1] == '/'){
                res += val(p + 2);
                p += 3;
            }
            else{
                p += 2;
            }
        } 
        return res;
    };

    for(int i = 0;i < n;i++){
        int res = 0;
        for(int j = 0;j < 9;j++){
            res += r19();
        }
        res += r10();
        cout << res << " ";
    }
    cout << endl;

    assert(p == s.length());

    return;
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

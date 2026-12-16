#include <bits/stdc++.h>
#define int long long
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;

vector<int> divisors(int x) {
    vector<int> divs;

    for (int i = 1; i * i <= x; i++) {
        if (x % i == 0) {
            divs.push_back(i);

            if (i != x / i)
                divs.push_back(x / i);
        }
    }

    return divs;
}

void solve(){
    int a, b;
    cin >> a >> b;
    if (a == b){
        cout << "-1\n";
        return;
    }
    vector<int> divs = divisors(a), d2 = divisors(b);
    divs.insert(divs.end(), all(d2));
    sort(all(divs));
    for (int x: divs){
        if (a % x + b % x){
            cout << x << "\n";
            return;
        }
    }

}

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

// https://codeforces.com/contest/2297/problem/B
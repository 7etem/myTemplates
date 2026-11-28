#include <bits/stdc++.h>
#define int long long
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;

void solve(){
    int n;
    cin >> n;
    vector<array<int, 2>> arr(n);
    for(int i = 0; i < n; i++){
        cin >> arr[i][0] >> arr[i][1];
    }
    int res = 0;
    if (n == 1){
        cout << "1\n";
        return;
    }
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    f (I, 3000){
        int i = rng() % n;
        int j = rng() % (n - 1);
        if (i >= j) j++;
        if (arr[i][0] == arr[j][0]){
            int x = arr[i][0];
            int pot = 0;
            f (i2, n){
                if (arr[i2][0] == x){
                    pot++;
                }
            }
            res = max(pot, res);
        }
        else{
            int dy = arr[i][1] - arr[j][1];
            int dx = arr[i][0] - arr[j][0];
            int pot = 0;
            f (i2, n){
                if ((__int128)arr[i2][0] * dy + arr[i][1] * dx - arr[i][0] * dy == arr[i2][1] * dx){
                    pot++;
                }
            }
            res = max(pot, res);
        }
    }
    cout << res << "\n";
}

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}

// bee battle 3.0, problem H
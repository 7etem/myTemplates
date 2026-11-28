#include <bits/stdc++.h>
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#define int long long

template <class T>
using indexed_set = tree<
    T, null_type,
    less<T>,            // order
    rb_tree_tag,
    tree_order_statistics_node_update>;

void solve(){
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }
    indexed_set<int> is;
    int res = 0;
    f (i, n){
        is.insert(arr[i]);
        res += is.size() - is.order_of_key(arr[i]) - 1;
    }
    cout << res  << "\n";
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
#include <bits/stdc++.h>
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;

struct custom_hash {
    size_t operator()(uint64_t x) const {
        static const uint64_t R = chrono::steady_clock::now().time_since_epoch().count();
        x += R + 0x9e3779b97f4a7c15;
        x = (x ^ x >> 30) * 0xbf58476d1ce4e5b9;
        x = (x ^ x >> 27) * 0x94d049bb133111eb;
        return x ^ x >> 31;
    }
};


void radix_sort(vector<int>& a) {
    // get rid of #define int long long to make it faster
    using U = make_unsigned_t<int>;
    const int n = a.size();
    if (n < 300) { sort(a.begin(), a.end()); return; }   // small input: std::sort is faster

    constexpr int B = 11, M = (1 << B) - 1, BITS = sizeof(int) * 8;
    constexpr U SIGN = is_signed_v<int> ? (U(1) << (BITS - 1)) : U(0);

    vector<U> x(n), y(n);
    for (int i = 0; i < n; i++) x[i] = U(a[i]) ^ SIGN;   // flips sign bit so negatives sort first

    for (int s = 0; s < BITS; s += B) {
        int cnt[M + 2] = {};
        for (U v : x) cnt[((v >> s) & M) + 1]++;          // count each digit
        for (int i = 0; i <= M; i++) cnt[i + 1] += cnt[i]; // prefix sums = start positions
        for (U v : x) y[cnt[(v >> s) & M]++] = v;          // stable placement
        x.swap(y);
    }
    for (int i = 0; i < n; i++) a[i] = int(x[i] ^ SIGN);
}

int work (int x, auto& tree){
    if (tree[x].second != INT_MAX){
        return tree[x].second;
    }
    return tree[x].second = work(x >> 1, tree) + !(tree[x].first) - (tree[x].first);
}

void solve(){
    int n;
    cin >> n;
    vector<int> arr(n);
    for(int i = 0; i < n; i++){
        cin >> arr[i];
    }
    vector<int> nodes;
    f (i, n){
        int x = arr[i];
        while (x >= 1){
            nodes.push_back(x);
            x >>= 1;
        }
    }
    radix_sort(nodes);
    gp_hash_table<int, pair<bool, int>, custom_hash> tree;
    int sum = 0;
    f (i, nodes.size()){
        int j = i;
        for (j = i + 1; j < nodes.size() && nodes[j] == nodes[i]; j++);
        sum += (j - i) & 1;
        tree[nodes[i]] = {(j - i) & 1, INT_MAX};
        i = j - 1;
    }
    tree[1].second = !tree[1].first - tree[1].first;
    if (n & 1){
        int res = INT_MAX;
        f (i, n){
            int sum2 = sum;
            sum2 += work(arr[i], tree);
            res = min(res, sum2);
        }
        cout << res << "\n";
    }
    else{
        cout << sum << "\n";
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

// G TakTik 2.0
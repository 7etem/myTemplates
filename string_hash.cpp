#include <bits/stdc++.h>
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;
#define int long long


const int P = (1LL << 61) - 1;

void pm(int &x, int y){
    x = (__int128 )x * y % P;
}

struct H{
    // #define int long long mandatory
    // hash_key should be random % P
    // P should be (1 << 61) - 1
    // precomputes the hashes of a string in O(n) you can get the hash of any substring in O(1)
    string s;
    int n, r;
    vector<int> prefix_h, prefix_a;
    H (string& a, int hash_key){
        s = a;
        n = s.size();
        r = hash_key;
        prefix_h.resize(n);
        prefix_a.resize(n);
        prefix_a[0] = 1;
        prefix_h[0] = s[0];
        for (int i = 1; i < n; i++){
            prefix_a[i] = prefix_a[i - 1];
            prefix_a[i] = (__int128)prefix_a[i] * r % P;   // P is mod
            prefix_h[i] = prefix_h[i - 1];
            prefix_h[i] = (__int128)prefix_h[i] * r % P;   
            prefix_h[i] = (prefix_h[i] + s[i]) % P;
        }
    }

    int get_hash(int l, int r){ // inclusive 0 indexed
        if (l == 0){
            return prefix_h[r];
        }
        int pro = (__int128)prefix_h[l - 1] * prefix_a[r - l + 1] % P;
        return (prefix_h[r] - pro + P) % P;
    }
};

int pow_mod(__int128 a, int b, int mod = P){
    __int128 res = 1;
    while (b > 0){
        if (b & 1){
            res *= a; res %= mod;
        }
        a *= a; a %= mod;
        b >>= 1;
    }
    return res;
}


mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
void solve(){
    string s1, s2; cin >> s1 >> s2;
    int n1 = s1.size(), n2 = s2.size();
    if (n1 > n2){
        cout << "0\n";
        return;
    }
    int res = 0;
    int h1 = 1;
    const int r = rng() % P;
    f (i, n1){
        pm(h1, r + (s1[i]));
    }
    int h2 = 1;
    string window = "";
    f (i, n1){
        pm(h2, r + (s2[i]));
        window.push_back(s2[i]);
    }
    set<int> exist;
    H hh(s2, r);
    if (h2 == h1) {
        exist.insert(hh.get_hash(0, n1 - 1));
    }
    f (i, n2 - n1){
        window.erase(window.begin());
        window.push_back(s2[i + n1]);
        pm(h2, pow_mod((s2[i]) + r, P - 2));
        pm(h2, (s2[i + n1]) + r);
        if (h2 == h1){
            exist.insert(hh.get_hash(i + 1, i + n1));
        }
    }
    cout << exist.size() << "\n";


}

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}

// https://dmoj.ca/problem/ccc20s3
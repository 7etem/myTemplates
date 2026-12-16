#include <bits/stdc++.h>
#define int long long
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;

struct SPF {
    int N;
    vector<int> spf, primes;

    SPF(int n) : N(n), spf(n + 1, 0) {
        for (int i = 2; i <= N; i++) {
            if (spf[i] == 0) {
                spf[i] = i;
                primes.push_back(i);
            }

            for (int p : primes) {
                if (p > spf[i] || 1LL * i * p > N)
                    break;

                spf[i * p] = p;
            }
        }
    }

    // Prime factorization: {{prime, exponent}, ...}
    vector<pair<int, int>> factorize(int n) {
        vector<pair<int, int>> res;

        while (n > 1) {
            int p = spf[n], cnt = 0;

            while (n % p == 0) {
                n /= p;
                cnt++;
            }

            res.push_back({p, cnt});
        }

        return res;
    }

    // All positive divisors
    vector<int> get_divisors(int n) {
        vector<int> divs = {1};

        for (auto [p, cnt] : factorize(n)) {
            int sz = divs.size();
            int pw = 1;

            for (int i = 1; i <= cnt; i++) {
                pw *= p;

                for (int j = 0; j < sz; j++) {
                    divs.push_back(divs[j] * pw);
                }
            }
        }

        return divs;
    }
};

SPF spf(1e7 + 100);

void solve(){
    int n;
    cin >> n;
    int x = spf.get_divisors(n).size();
    x += (n & 1);
    cout << x << "\n";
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

// M ACPC girls 2024
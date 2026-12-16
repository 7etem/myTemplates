#include <bits/stdc++.h>
#define int long long
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;

int mul(int a,int b,int m){return (__int128)a*b%m;}
bool isPrime(int n){
    if(n<2||n%6%4!=1) return (n|1)==3;
    int s=__builtin_ctzll(n-1), d=n>>s;
    for(int a:{2,325,9375,28178,450775,9780504,1795265022}){
        int x=1, b=a%n, i=s;
        for(int e=d;e;e/=2,b=mul(b,b,n)) if(e&1) x=mul(x,b,n);
        while(x!=1 && x!=n-1 && a%n && i--) x=mul(x,x,n);
        if(x!=n-1 && i!=s) return false;
    }
    return true;
}
int rho(int n){
    auto g=[n](int x){return (mul(x,x,n)+1)%n;};
    int x=0, y=0, p=2, i=1, t=30, q;
    while(t++%40 || __gcd(p,n)==1){
        if(x==y) x=++i, y=g(x);
        if((q=mul(p,abs(x-y),n))) p=q;
        x=g(x), y=g(g(y));
    }
    return __gcd(p,n);
}
void factor(int n, vector<int>& res){
    if(n==1) return;
    if(isPrime(n)) return res.push_back(n);
    int d=rho(n);
    factor(d,res), factor(n/d,res);
}

vector<int> divisors(vector<int> &fs){
    // The result is not sorted
    sort(fs.begin(), fs.end());
    vector<int> d={1};
    int s=0;
    for(int i=0;i<fs.size();i++){
        int e=d.size(), j=(i && fs[i]==fs[i-1]) ? s : 0;
        for(s=e;j<e;j++) d.push_back(d[j]*fs[i]);
    }
    return d;
}


void solve(){
    int a, b;
    cin >> a >> b;
    if (a == b){
        cout << "-1\n";
        return;
    }
    vector<int> fac1, fac2;
    factor(a, fac1);
    factor(b, fac2);
    vector<int> divs = divisors(fac1), d2 = divisors(fac2);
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
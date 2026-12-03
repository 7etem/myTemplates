#include <bits/stdc++.h>
#define int long long
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;

struct Manacher {
  array<vector<int>, 2> p;
  Manacher() {
  }
  Manacher(const string& s) {
    int n = s.length();
    p = {vector<int>(n), vector<int>(n)};
    for (int z = 0; z < 2; z++)
      for (int i = 0, l = 0, r = 0; i < n; i++) {
        int t = r - i + !z;
        if (i < r) p[z][i] = min(t, p[z][l + t]);
        int L = i - p[z][i], R = i + p[z][i] - !z;
        while (L >= !z && R + !z < n && s[L - !z] == s[R + !z])
          p[z][i]++, L--, R++;
        if (R > r) l = L, r = R;
      }
  }
  bool check(int l, int r) {
    int z = (r - l + 1) & 1;
    int m = (l + r + 1) / 2;
    return p[z][m] >= r - m + 1;
  }
};
 
 
 
void solve(){
  int n,m,p;
  cin>>n>>m>>p;
  vector<vector<char>> grid(n, vector<char>(m));
  f(r,n){
    f(c,m){
      cin >> grid[r][c];
    }
  }
  vector<Manacher> mrow(n), mcol(m);
  f (i, n){
    string s = "";
    for (char c: grid[i]){
      s += c;
    }
    mrow[i] = Manacher(s);
  }
  f (i, m){
      string s = "";
      for (int j = 0; j < n; j++){
        s += grid[j][i];
      }
      mcol[i] = Manacher(s);
  }
    int res = 0;
  for (int k = 1; k <= min(n, m); k++){
    vector<vector<int>> prefix_ver(n, vector<int>(m)), prefix_hor(n, vector<int>(m));
    for (int i = 0; i <= n - k; i++){
      prefix_ver[i][0] = mcol[0].check(i, i + k - 1); 
      for (int j = 1; j < m; j++){
        prefix_ver[i][j] = prefix_ver[i][j - 1];
        prefix_ver[i][j] += mcol[j].check(i, i + k - 1);
      }
    }
    for (int i = 0; i <= m - k; i++){
      prefix_hor[0][i] = mrow[0].check(i, i + k - 1); 
      for (int j = 1; j < n; j++){
        prefix_hor[j][i] = prefix_hor[j - 1][i];
        prefix_hor[j][i] += mrow[j].check(i, i + k - 1);
      }
    }
    f (i, n - k + 1){
        f (j, m - k + 1){
            int score = (prefix_ver[i][j + k - 1] - (j > 0? prefix_ver[i][j - 1]: 0)) + (prefix_hor[i + k - 1][j] - (i > 0? prefix_hor[i - 1][j]: 0));
            if (score >= p){
                res++;
            }
        }
    }
  }
  cout << res << "\n";
 
 
 
 
 
}

signed main(){
    cin.tie(0)->sync_with_stdio(0);
    freopen("pal.in", "r", stdin);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

// K ECPC 2020
#include <bits/stdc++.h>
#define int long long
#define f(i,x) for(int i=0;i<(x);i++)
#define print_container(arr) for(auto const temp: arr){ cout << temp << " ";  }cout << endl;
#define all(x) (x).begin(), (x).end()
using namespace std;

const int limit = 2 * 1e5 + 10;
vector<int> X(limit);
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
const int P = (1LL << 61) - 1;

void fill_X(){
    f (i, limit){
        X[i] = rng() % P;
    }
}

void pm(int &x, int y){
    x = ((__int128)x * y) % P;
}

int add(int x, int y){
    return (x + y) % P;
}

int n;
vector<vector<int>> adj;
vector<bool> visited;
vector<int> h;
vector<int> heights;
set<int> symmetric;

void dfs(int parent){
    visited[parent] = true;
    vector<int> hashes;
    int c = 0, cs = 0;
    map<int, int> hc;
    for (int child: adj[parent]){
        if (!visited[child]){
            c++;
            dfs(child);
            hashes.push_back(h[child]);
            hc[h[child]]++;
            heights[parent] = max(heights[parent], heights[child]);
        }
    }
    heights[parent]++;
    f (i, hashes.size()){
        pm(h[parent], add(hashes[i], X[heights[parent]]));
    }
    int bullet = true;
    bool T = true;
    for (auto &[key, val]: hc){
        if (val & 1){
            if (bullet){
                bullet = false;
                if (!symmetric.count(key)){
                    T = false;
                    break;
                }
            }
            else{
                T = false;
                break;
            }
        }
    }
    if (T) {
        symmetric.insert(h[parent]);
    }
}

void solve(){
    cin >> n;
    adj.assign(n, {});
    h.assign(n, 1);
    heights.assign(n, 0);
    visited.assign(n, false);
    symmetric.clear();
    for(int i = 0; i < n - 1; i++){
        int x, y; cin >> x >> y; x--; y--;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    dfs(0);
    if (symmetric.count(h[0])){
        cout << "YES\n";
    }
    else{
        cout << "NO\n";
    }

}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    fill_X();
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
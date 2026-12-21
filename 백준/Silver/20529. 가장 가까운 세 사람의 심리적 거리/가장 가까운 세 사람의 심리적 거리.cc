#include <bits/stdc++.h>
#define fastio cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
#define all(x) (x).begin(), (x).end()
#define x first 
#define y second
using namespace std; using ll = long long; using u64 = uint64_t;
using ld = long double; using pld = pair<ld, ld>;
using i128 = __int128_t; using f128 = __float128; 
using pll = pair<ll, ll>; using tll = tuple<ll, ll, ll>;
ll n, m, k, t = 1; string s;

constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
constexpr ll MINF = 0xc0c0c0c0c0c0c0c0;
constexpr ll MAX = 201010; // SET MAX SIZE
constexpr ll MOD = 998244353;

vector <string> arr;
unordered_map <string, int> mp;

int diff(string& a, string& b){
    int ret = 0;
    for(int i = 0;i < 4;i++) ret += a[i] != b[i];
    return ret;
}

void run(){
    cin >> n; arr.clear(); mp.clear();
    for(int i = 1;i <= n;i++){
        cin >> s;
        mp[s]++;
        if(mp[s] > 3) continue;
        arr.push_back(s);
    }

    int result = 0x3f3f3f3f;
    for(int i = 0;i < arr.size();i++){
        for(int j = i + 1;j < arr.size();j++){
            for(int k = j + 1;k < arr.size();k++){
                int now = diff(arr[i], arr[j]);
                now += diff(arr[i], arr[k]);
                now += diff(arr[j], arr[k]);
                result = min(result, now);
            }
        }
    }

    cout << result << "\n";
}   

int main() {
    fastio; cin >> t;
    while(t--) run(); 

    return 0;
}

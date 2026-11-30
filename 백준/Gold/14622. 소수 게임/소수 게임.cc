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
constexpr ll MAX = 5010101; // SET MAX SIZE
constexpr ll MOD = 998244353;

// https://github.com/kss418/template/blob/master/docs/Number_Theory.md#sieve-of-eratosthenes
template <size_t n>
class _es{
public:
    static constexpr size_t sz = (n >> 1) + 1;
private:
    bitset <sz> bs;
    vector <int> prime;
public:
    _es(){ build(); }

    void build(){ // O(n log log n)
        prime.clear(); bs.reset();
        if(n >= 2) prime.push_back(2);
        bs.set(0);
        for(int i = 3;i <= n;i += 2){
            if(bs[i >> 1]) continue;
            prime.push_back(i);
            for(ll j = 1ll * i * i;j <= (ll)n;j += 2ll * i) bs.set(j >> 1);
        }
    }

    const vector<int>& ret() const{ return prime; } // O(1)
    int count() const{ return prime.size(); } // O(1)
    int count(int l, int r) const{ // O(log pi(n))
        if(l > r) return 0;
        return upper_bound(all(prime), r) - lower_bound(all(prime), l);
    }
    template <class F>
    void it_prime(const F& f) const{ for(auto& p : prime) f(p); } // O(pi(n))
    bool is_prime(int x) const{ // O(1)
        if(x == 2) return 1;
        if(x < 2 || x % 2 == 0) return 0;
        return !bs[x >> 1];
    }
}; _es <MAX> es;

vector <int> av, bv;
ll ar, br;
bool cnt[MAX];

void push(vector <int>& arr, int v){
    if(!es.is_prime(v) || cnt[v]) return;
    arr.push_back(v);
    sort(all(arr)); reverse(all(arr));
    
    while(arr.size() >= 4) arr.pop_back();
}

void op(vector <int>& arr, int v, ll& now, ll& ot){
    if(!es.is_prime(v)){
       ot += (arr.size() != 3 ? 1000 : arr[2]);
    }
    else if(es.is_prime(v) && cnt[v]) now -= 1000;
}

void run(){
    cin >> n;
    for(int i = 1;i <= n;i++){
        int a, b; cin >> a >> b;
        push(av, a); 
        op(bv, a, ar, br);
        cnt[a] = 1;

        push(bv, b);
        op(av, b, br, ar);
        cnt[b] = 1;
    }

    if(ar > br) cout << "소수의 신 갓대웅";
    else if(br > ar) cout << "소수 마스터 갓규성";
    else cout << "우열을 가릴 수 없음";
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}

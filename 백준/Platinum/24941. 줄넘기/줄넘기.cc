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
constexpr ll MAX = 501010; // SET MAX SIZE
constexpr ll MOD = 998244353;

// https://github.com/kss418/template/blob/master/docs/Segtree.md#monoid-policy
struct monoid{
    struct node {
        ll v;
        node(ll v) : v(v){}
    };
    static node id(){ return {0}; }
    static node leaf(){ return {0}; }
    static node op(const node& l, const node& r){
        return {
            max(l.v, r.v)
        };
    }
};

// https://github.com/kss418/template/blob/master/docs/Segtree.md#segment-tree
template <class Policy = monoid>
class _seg {
    bool base;
public:
    using policy = Policy;
    using node = typename policy::node;
private:
    int n, sz; vector <node> seg;
    node join(const node& a, const node& b, bool right) const{ return right ? policy::op(a, b) : policy::op(b, a); }
    void reset_storage(int n){
        this->n = n; sz = 1; while(sz < n + 1) sz <<= 1;
        seg.assign(2 * sz, policy::id());
    }

    template<class F>
    int bisect(int p, bool right, const F& f) const{
        assert(right ? base <= p && p <= n + 1 : base - 1 <= p && p <= n); assert(f(policy::id()));
        if(right) { if (p == n + 1) return n; }
        else { if (p == base - 1) return base; }
        int i = right ? (p + sz) : (p + 1 + sz); node v = policy::id();
        while(1){
            if(!right) --i;
            if(right) while ((i & 1) == 0) i >>= 1;
            if(!right) while (i > 1 && (i & 1)) i >>= 1;
            node tmp1 = join(v, seg[i], right);
            if (!f(tmp1)) {
                while (i < sz) {
                    i = (i << 1) | (!right);         
                    node tmp2 = join(v, seg[i], right);
                    if(f(tmp2)){ v = tmp2; i += right ? 1 : -1; }
                }
                return right ? (i - sz - 1) : (i + 1 - sz);
            }
            v = tmp1;
            if(right) ++i; if((i & -i) == i) break;
        }
        return right ? n : base;
    }
public:
    _seg(int n = 0, bool base = 1){ clear(n, base); } // O(n)
    _seg(span<const node> arr, bool base = 1) : base(base){ make(arr); } // O(n)
    void clear(int n, bool base = 1){ // O(n)
        this->base = base; reset_storage(n);
        for(int i = base;i <= n;i++) seg[i + sz] = policy::leaf();
        for(int i = sz - 1;i >= 1;i--) seg[i] = policy::op(seg[i << 1], seg[i << 1 | 1]);
    }

    void make(span<const node> arr){ // O(n)
        reset_storage(arr.empty() ? base - 1 : (int)arr.size() - 1);
        for(int i = base;i < (int)arr.size();i++) seg[i + sz] = arr[i];
        for(int i = sz - 1;i >= 1;i--) seg[i] = policy::op(seg[i << 1], seg[i << 1 | 1]);
    }

    node query(int st, int en) const{ // O(log n)
        st = max((int)base, st); en = min(n, en);
        if(st > en) return policy::id();
        node l = policy::id(), r = policy::id();
        st += sz; en += sz;
        while(st <= en){
            if(st & 1) l = policy::op(l, seg[st++]);
            if(!(en & 1)) r = policy::op(seg[en--], r);
            st >>= 1; en >>= 1; 
        }
        return policy::op(l, r);
    }

    void set(int idx, const node& v){ // O(log n)
        if(idx < base || idx > n) return;
        int p = idx + sz; seg[p] = v;
        for(p >>= 1; p; p >>= 1) seg[p] = policy::op(seg[p << 1], seg[p << 1 | 1]);
    }

    template<class F>
    int max_right(int l, const F& f) const{ return bisect(l, 1, f); } // O(log n)

    template<class F>
    int min_left(int r, const F& f) const{  return bisect(r, 0, f); } // O(log n)
}; _seg seg;

int nxt[MAX], a[MAX], result[MAX];
unordered_map <ll, int> mp;
priority_queue <ll> pq[MAX];

struct query{
    ll l, r, idx;
    bool operator < (const query& ot){
        if(l != ot.l) return l < ot.l;
        return r < ot.r;
    }
}; vector <query> q;

void run(){
    cin >> n; seg = {n};
    for(int i = 1;i <= n;i++) cin >> a[i];

    for(int i = 1;i <= n;i++){
        if(mp[a[i]]) nxt[mp[a[i]]] = i;
        mp[a[i]] = i;
    }
    
    cin >> m;
    for(int i = 1;i <= m;i++){
        ll l, r; cin >> l >> r;
        q.emplace_back(l, r, i);
    }
    sort(all(q));

    for(int i = 1;i <= n;i++){
        if(!nxt[i]) continue;
        pq[nxt[i]].push(nxt[i] - i + 1);
    }

    for(int i = 1;i <= n;i++){
        if(pq[i].empty()) continue;
        seg.set(i, pq[i].top());
    }

    int pos = 0;
    for(auto& [l, r, idx] : q){
        while(pos < l){
            if(nxt[pos]){
                auto& now = pq[nxt[pos]]; now.pop();
                seg.set(nxt[pos], now.empty() ? 0 : now.top());
            }
            pos++;
        }

        result[idx] = seg.query(l, r).v;
    }

    for(int i = 1;i <= m;i++) cout << result[i] << "\n";
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}

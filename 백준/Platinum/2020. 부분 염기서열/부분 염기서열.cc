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
char c[4] = {'A', 'C', 'G', 'T'};
vector <int> result, tmp;

// https://github.com/kss418/template/blob/master/docs/Automata.md#alphabet
namespace alphabet{
    class uppercase{
    public:
        static constexpr int size = 4;
        static constexpr int encode(unsigned char c){
            if(c == 'A') return 0;
            if(c == 'C') return 1;
            if(c == 'G') return 2;
            return 3;
        }
        static constexpr unsigned char decode(int i){
            return c[i];
        }
    };

    template <class Alphabet, class T = int>
    vector <T> tf(const string& s){ // O(|s|)
        vector <T> ret; ret.reserve(s.size());
        for(unsigned char c : s) ret.push_back(static_cast<T>(Alphabet::encode(c)));
        return ret;
    }
}

// https://github.com/kss418/template/blob/master/docs/Automata.md#trie
template <class Alphabet = alphabet::uppercase>
class _trie{ // 0-based index
private:
    vector <array<int, Alphabet::size>> adj;
    vector <uint16_t> cnt;
    int new_node(){
        adj.push_back(array<int, Alphabet::size>{}); cnt.push_back(0);
        return (int)adj.size() - 1;
    }
public:
    class state{
    private:
        friend class _trie;
        const _trie* owner;
        int idx;
        state(const _trie* owner, int idx) : owner(owner), idx(idx){}
    public:
        int id() const{ return idx; } // O(1)
        int count() const{ return idx == -1 ? 0 : owner->cnt[idx]; } // O(1)
        bool end() const{ return count() > 0; } // O(1)
        bool valid() const{ return id() != -1; } // O(1)

        state go(unsigned char c) const{ // O(1)
            if(idx < 0 || idx >= (int)owner->adj.size()) return {owner, -1};
            int nxt = owner->adj[idx][Alphabet::encode(c)];
            return {owner, nxt ? nxt : -1};
        }

        template<class F>
        void it_child(const F& f) const{ // O(Alphabet::size)
            if(idx < 0 || idx >= (int)owner->adj.size()) return;
            for(int c = 0;c < Alphabet::size;c++){
                int nxt = owner->adj[idx][c];
                if(nxt && owner->cnt[nxt]) f(c, state(owner, nxt));
            }
        }

        template<class F>
        void it_subtree(const F& f) const{ // O(k * Alphabet::size)
            if(idx < 0 || idx >= (int)owner->adj.size() || !owner->cnt[idx]) return;
            f(*this);
            it_child([&](int, state nxt){ nxt.it_subtree(f); });
        }
    };

    _trie(){ clear(); } // O(Alphabet::size)
    void clear(){ adj.clear(); cnt.clear(); new_node(); } // O(Alphabet::size)
    state root() const{ return {this, 0}; } // O(1)

    state get_state(const string& s) const{ auto v = alphabet::tf<Alphabet>(s); return get_state(v); } // O(|s|)
    state get_state(span<const int> v) const{ // O(|v|)
        int cur = 0;
        for(auto& c : v){
            if (!adj[cur][c]) return {this, -1};
            cur = adj[cur][c];
        }
        return {this, cur};
    }

    state insert(const string& s){ auto v = alphabet::tf<Alphabet>(s); return insert(v); } // O(|s| * Alphabet::size) amortized
    state insert(span<const int> v){ // O(|v| * Alphabet::size) amortized
        int cur = 0; cnt[cur]++;
        for(auto &c : v){
            if(!adj[cur][c]) adj[cur][c] = new_node();
            cur = adj[cur][c]; cnt[cur]++;
        }
        return {this, cur};
    }

    void dfs(int cur, int num){
        if(cur == num){
            for(auto& i : tmp) result.push_back(i);
            return;
        }

        for(int c = 0; c < Alphabet::size; c++){
            int nxt = adj[cur][c];
            if(!nxt) continue;

            tmp.push_back(c);
            dfs(nxt, num);
            tmp.pop_back();
        }
    }
}; _trie trie;

void run(){
    cin >> n >> m >> k >> s; 
    for(int i = 0;i < s.size();i++){
        string ss = s.substr(i, s.size() - i);
        trie.insert(ss);
    }

    deque <_trie<>::state> q; 
    _trie<>::state now = trie.root(); int cnt = 0;
    q.push_back(trie.root());

    while(!q.empty()){
        auto st = q.front(); q.pop_front();
        if(st.id() != 0 && ++cnt == k) now = st;
        st.it_child([&](int, auto nxt){
            if(nxt.count() >= m) q.push_back(nxt);
        });
    }
    trie.dfs(0, now.id());

    cout << cnt << "\n";
    for(auto& i : result) cout << alphabet::uppercase::decode(i);
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}

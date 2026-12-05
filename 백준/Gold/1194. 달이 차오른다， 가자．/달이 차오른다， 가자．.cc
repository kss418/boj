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
constexpr ll MAX = 55; // SET MAX SIZE
constexpr ll MOD = 998244353;
string st[MAX];
int d[MAX][MAX][64], result = 0x3f3f3f3f;
pair <int, int> a;
deque <tuple<int, int, int>> q;
int dx[4] = {0, 0, 1, -1}, dy[4] = {1, -1, 0, 0};

bool outrange(int cy, int cx){
    if(cy < 0 || cx < 0 || cy >= n || cx >= m) return 1;
    return st[cy][cx] == '#';
}

void run(){
    cin >> n >> m; memset(d, 0x3f, sizeof(d));
    for(int i = 0;i < n;i++) cin >> st[i];

    for(int i = 0;i < n;i++){
        for(int j = 0;j < m;j++){
            if(st[i][j] == '0') a = {i, j};
        }
    }

    d[a.x][a.y][0] = 0;
    q.push_back({a.x, a.y, 0});
    while(!q.empty()){
        auto [cy, cx, cb] = q.front(); q.pop_front();
        for(int i = 0;i < 4;i++){
            int ny = cy + dy[i], nx = cx + dx[i], nb = cb;
            if(outrange(ny, nx)) continue;
            if(d[ny][nx][nb] <= d[cy][cx][cb] + 1) continue;

            if(st[ny][nx] >= 'a' && st[ny][nx] <= 'f'){
                nb |= 1 << (st[ny][nx] - 'a');
            }

            if(st[ny][nx] >= 'A' && st[ny][nx] <= 'F'){
                if((cb & (1 << (st[ny][nx] - 'A'))) == 0) continue;
            }

            d[ny][nx][nb] = d[cy][cx][cb] + 1;
            if(st[ny][nx] == '1') result = min(result, d[ny][nx][nb]);
            q.push_back({ny, nx, nb});
        }
    }

    cout << (result == 0x3f3f3f3f ? -1 : result);
}

int main() {
    fastio; // cin >> t;
    while(t--) run(); 

    return 0;
}

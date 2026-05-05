#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <string>
#include <cstring>
#include <unordered_map>
#include <unordered_set>
#include <limits>
#include <random>
#include <iomanip>
#include <numeric>
#include <cassert>
#include <bitset>
#include <tuple>
#include <deque>
using namespace std;

// Type aliases
using ll    = long long;
using pii   = pair<int, int>;
using pll   = pair<ll, ll>;
using vi    = vector<int>;
using vll   = vector<ll>;
using vpii  = vector<pii>;
using vpll  = vector<pll>;
using vvi   = vector<vi>;

// Constants
const int MOD    = 1e9 + 7;
const int INF    = 1e9;
const ll  LLINF  = 1e18;


// Macros
#define all(x)            (x).begin(), (x).end()
#define len(x)            static_cast<int>((x).size())
#define F                 first
#define S                 second
#define pb                push_back
#define mpr               make_pair

// Loop macros
#define rep(i, a, b)      for (int i = (a); i <= (b); ++i)
#define per(i, a, b)      for (int i = (b); i >= (a); --i)
#define repl(i, a, b)     for (ll i = (a); i <= (b); ++i)
#define perl(i, a, b)     for (ll i = (b); i >= (a); --i)

// Fast Exponentiation
ll mod_exp(ll base, ll exp, ll mod=MOD) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}
// GCD and LCM
ll gcd(ll a, ll b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

ll lcm(ll a, ll b) {
    return (a / gcd(a, b)) * b;
}

// sum of all elements in a vector
template <typename T>
T sum(const vector<T>& v) {
    return accumulate(v.begin(), v.end(), T(0));
}
// sum of all elements in a 2d vector
template <typename T>
T sum(const vector<vector<T>>& v) {
    T total = 0;
    for (const auto& row : v) {
        total += accumulate(row.begin(), row.end(), T(0));
    }
    return total;
}
// Print a vector
template <typename T>
void print(const vector<T>& v) {
    for (const auto& elem : v) {
        cout << elem << " ";
    }
    cout << endl;
}

// Print a 2D vector
template <typename T>
void print(const vector<vector<T>>& v) {
    for (const auto& row : v) {
        print(row);
    }
}

// Print a pair
template <typename T1, typename T2>
void print(const pair<T1, T2>& p) {
    cout << "(" << p.first << ", " << p.second << ")" << endl;
}

// Fast IO
#define fast_io           ios::sync_with_stdio(false); cin.tie(nullptr)


const int MAXN = 5005;
int N;
vector<int> g[MAXN];
bool s[MAXN];
int par[MAXN];
bool sp[MAXN];
int si[MAXN];
int sc[MAXN];

void dfs_sc(int u, int p) {
    sc[u] = (s[u] ? 1 : 0);
    for (int v : g[u]) if (v != p) {
        dfs_sc(v, u);
        sc[u] += sc[v];
    }
}

void solve() {
    cin >> N;
    rep(i,1,N)  {
        g[i].clear();
        s[i] = false;
        sp[i] = false;
        si[i] = 0;
        sc[i] = 0;
        par[i] = 0;
    }

    rep(i,2,N) {
        int p; cin >> p;
        g[p].push_back(i);
        g[i].push_back(p);
    }

    string str; cin >> str;
    for (int i = 0; i < N; ++i) if (str[i] == '1') s[i+1] = true;

    vi q;
    q.push_back(1);
    par[1] = -1;
    int h = 0;
    while (h < (int)q.size()) {
        int u = q[h++];
        if (u == N) break;
        for (int v : g[u]) if (par[v] == 0) {
            par[v] = u;
            q.push_back(v);
        }
    }

    vi spine;
    int cur = N;
    while (cur != -1) {
        spine.push_back(cur);
        cur = par[cur];
    }
    reverse(spine.begin(), spine.end());
    for (int i = 0; i < (int)spine.size(); ++i) {
        sp[spine[i]] = true;
        si[spine[i]] = i + 1;
    }

    dfs_sc(1, -1);

    int be = 0;
    rep(u,2,N) {
        int p = par[u];
        bool se = (sp[u] && sp[p]);
        if (!se && sc[u] > 0) be++;
    }

    vi tg;
    for (int u : spine) {
        bool is_t = false;
        if (s[u]) is_t = true;
        for (int v : g[u]) {
            if (v == par[u]) continue;
            if (sp[v]) continue;
            if (sc[v] > 0) { is_t = true; break; }
        }
        if (is_t) tg.push_back(si[u]);
    }

    int K = spine.size();
    int mse = 0;
    if (tg.empty()) {
        mse = 0;
    } else {
        int first = tg.front();
        int last = tg.back();
        mse = min(last - 1, K - first);
        for (size_t i = 0; i + 1 < tg.size(); ++i) {
            int L = tg[i];
            int R = tg[i+1];
            int curc = (L - 1) + (K - R);
            if (curc < mse) mse = curc;
        }
    }
    ll ans = 2 * (be + mse);

    cout << ans << '\n';
}
int main() {
    fast_io;
    int tc = 1;
    cin >> tc;
    while (tc--) {
        solve();
    }
    return 0;
}
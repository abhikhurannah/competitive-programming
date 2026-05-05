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
const int MOD    = 998244353; // preserved from your original code
const int INF    = 1e9;
const ll  LLINF  = 1e18;
const int MAXN   = 5005;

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

void solve() {
    int n;
    cin >> n;

    static vector<int> adj[MAXN];
    static int par[MAXN], depth[MAXN];
    static int path[MAXN], pathLen;
    static bool onPath[MAXN];
    static int branchRoot[MAXN];
    static vector<int> branches[MAXN];

    // initialize
    for (int i = 1; i <= n; ++i) {
        adj[i].clear();
        onPath[i] = false;
        branches[i].clear();
        branchRoot[i] = 0;
        par[i] = 0;
        depth[i] = 0;
    }

    for (int i = 2; i <= n; ++i) {
        int p; cin >> p;
        adj[i].push_back(p);
        adj[p].push_back(i);
    }

    // DFS to set parent and depth
    function<void(int,int)> dfs = [&](int u, int p) {
        par[u] = p;
        for (int v : adj[u]) {
            if (v != p) {
                depth[v] = depth[u] + 1;
                dfs(v, u);
            }
        }
    };

    depth[1] = 0;
    dfs(1, 0);

    // find path from 1 to n by tracing parents from n to root 0
    pathLen = 0;
    int u = n;
    while (u != 0) {
        path[pathLen++] = u;
        onPath[u] = true;
        u = par[u];
    }
    reverse(path, path + pathLen);

    // dfs branch: mark branchRoot for nodes off the path
    function<void(int,int,int)> dfsBranch = [&](int u, int p, int root) {
        branchRoot[u] = root;
        for (int v : adj[u]) {
            if (v != p && !onPath[v]) {
                dfsBranch(v, u, root);
            }
        }
    };

    for (int i = 0; i < pathLen; ++i) {
        int node = path[i];
        for (int v : adj[node]) {
            if (!onPath[v]) {
                dfsBranch(v, node, node);
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (!onPath[i]) {
            int root = branchRoot[i];
            if (root == 0) root = 1; // defensive, though shouldn't happen
            branches[root].push_back(i);
        }
    }

    // precompute pow2
    vector<ll> pow2(n + 1);
    pow2[0] = 1;
    for (int i = 1; i <= n; ++i) pow2[i] = (pow2[i-1] * 2) % MOD;

    ll ans = 0;

    // The original logic you wrote for counting path-edge contributions
    for (int i = 0; i < pathLen - 1; ++i) {
        int left = i + 1;
        int right = pathLen - 1 - i;

        ll ways = pow2[left - 1] * pow2[right - 1] % MOD;
        ways = ways * 2 % MOD;

        ans = (ans + ways * 2 % MOD) % MOD;
    }

    // For each branch node, compute contribution
    for (int i = 0; i < pathLen; ++i) {
        int node = path[i];
        int leftDist = i;
        int rightDist = pathLen - 1 - i;

        // To avoid recounting the same subtree many times, we will process each branch node individually.
        for (int v : branches[node]) {
            // compute branch size rooted at v (only nodes not on path)
            int branchSize = 0;
            queue<int> q;
            q.push(v);
            vector<int> visitedNodes;
            visitedNodes.reserve(64);
            // BFS within the off-path subtree
            while (!q.empty()) {
                int x = q.front(); q.pop();
                ++branchSize;
                visitedNodes.push_back(x);
                for (int y : adj[x]) {
                    if (y != par[x] && !onPath[y]) {
                        q.push(y);
                    }
                }
            }

            ll ways = (pow2[branchSize] - 1) % MOD;
            if (ways < 0) ways += MOD;

            ways = ways * pow2[n - branchSize - 1] % MOD;
            ways = ways * 2 % MOD;

            ll cost;
            if (leftDist <= rightDist) {
                cost = 2LL * (leftDist + 1);
            } else {
                cost = 2LL * (rightDist + 1);
            }

            ans = (ans + (cost % MOD) * ways % MOD) % MOD;
        }
    }

    cout << ans << "\n";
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

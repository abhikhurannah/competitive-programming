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

void solve() {
    ll n,k;
    cin >> n >> k;
    vll a(n),b(n);
    repl(i,0,n-1) cin>> a[i];
    repl(i,0,n-1) cin>> b[i];
    if (k == 0) {
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        cout << (a == b ? "YES" : "NO") << '\n';
        return;
    }

    unordered_map<ll, ll> ca, cb;
    ca.reserve(n * 2);
    cb.reserve(n * 2);
    for (ll x : a) ca[x % k]++;
    for (ll x : b) cb[x % k]++;

    if (ca[0] != cb[0]) {
        cout << "NO\n";
        return;
    }

    if (k % 2 == 0) {
        ll mid = k / 2;
        if (ca[mid] != cb[mid]) {
            cout << "NO\n";
            return;
        }
    }

    unordered_set<ll> keys;
    keys.reserve(ca.size() + cb.size());
    for (auto &p : ca) keys.insert(p.first);
    for (auto &p : cb) keys.insert(p.first);

    bool ok = true;
    for (ll r : keys) {
        if (r == 0) continue;
        if (k % 2 == 0 && r == k / 2) continue;
        ll sA = ca[r] + ca[(k - r) % k];
        ll sB = cb[r] + cb[(k - r) % k];
        if (sA != sB) { ok = false; break; }
    }

    cout << (ok ? "YES" : "NO") << '\n';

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
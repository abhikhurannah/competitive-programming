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
    ll n;
    ll k;
    cin >> n >> k;
    vll a(n);
    ll min_elem = LLONG_MAX;
    rep(i, 0, n-1){
        cin >> a[i];
        min_elem = min(min_elem, (ll)a[i]);
    }
    
    
    if (k >= 3) {
        cout << 0 << "\n";
        return;
    }
    
    // Calculate all pairwise differences
    vector<ll> diff;
    ll min_diff = LLONG_MAX;
    
    for (int i = 0; i < n-1; i++) {
        for (int j = i + 1; j < n; j++) {
            ll x = llabs(a[i] - a[j]);
            diff.pb(x);
            min_diff = min(min_diff, x);
        }
    }
    
    min_elem = min(min_elem, min_diff);
    
    if (k == 1) {
        cout << min_elem << "\n";
        return;
    }
    
    // k == 2 case
    sort(diff.begin(), diff.end());
    ll ans = LLONG_MAX;
    
    // For each element a[i], find the nearest value in diff
    for (int i = 0; i < n; i++) {
        auto it = lower_bound(diff.begin(), diff.end(), a[i]);
        if (it != diff.end()) {
            ans = min(ans, llabs(*it - a[i]));
        }
        if (it != diff.begin()) {
            --it;
            ans = min(ans, llabs(*it - a[i]));
        }
    }
    
    // Also consider the minimum element and minimum difference
    ans = min(diff[0], min_elem);
    
    
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
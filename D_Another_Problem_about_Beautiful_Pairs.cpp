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
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // Threshold B = sqrt(n). 
    // For n=200,000, B is approx 447.
    int B = sqrt(n);
    ll ans = 0;

    // Part A: Assume a[i] is the small value (a[i] <= B)
    // We fix a[i] = x. We iterate all j and check if valid i exists.
    // Formula: a[i] * a[j] = j - i  =>  i = j - a[i] * a[j]
    for (int x = 1; x <= B; x++) {
        for (int j = 0; j < n; j++) {
            // Calculate required i. Use 1LL to prevent overflow in multiplication
            ll dist = (ll)x * a[j];
            ll i = j - dist;
            
            // Check if i is valid index and a[i] is actually x
            if (i >= 0 && i < j && a[i] == x) {
                ans++;
            }
        }
    }

    // Part B: Assume a[j] is the small value (a[j] <= B) AND a[i] is large (> B)
    // We fix a[j] = x. We iterate all i and check if valid j exists.
    // Formula: a[i] * a[j] = j - i  =>  j = i + a[i] * a[j]
    for (int x = 1; x <= B; x++) {
        for (int i = 0; i < n; i++) {
            // We only care if a[i] is LARGE, otherwise handled in Part A
            if (a[i] <= B) continue;

            ll dist = (ll)a[i] * x;
            ll j = i + dist;

            // Check if j is valid index and a[j] is actually x
            if (j < n && a[j] == x) {
                ans++;
            }
        }
    }

    cout << ans << endl;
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
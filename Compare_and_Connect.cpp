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
    ll N, M;
        cin >> N >> M;
        string ans;

        // Case: no '<' at all
        if (N == 0) {
            if (M == 1) {
                ans = ">";
            } else {
                // ">" + "<>"*(M-2) + "=>"
                ans.reserve((size_t)(2 * M - 1));
                ans.push_back('>');
                for (ll i = 0; i < M - 2; ++i) {
                    ans.push_back('<');
                    ans.push_back('>');
                }
                ans.push_back('=');
                ans.push_back('>');
            }
        }
        // Case: no '>' at all
        else if (M == 0) {
            if (N == 1) {
                ans = "<";
            } else {
                // '<'*(2*N - 3) + '=' + '<'
                ll lead = 2 * N - 3;
                ans.reserve((size_t)(2 * N - 1));
                for (ll i = 0; i < lead; ++i) ans.push_back('<');
                ans.push_back('=');
                ans.push_back('<');
            }
        }
        // General case: both kinds present
        else {
            // '<' repeated 2*N times, then '>', then '<>' repeated (M-1) times
            ans.reserve((size_t)(2 * (N + M) - 1));
            ans.append((size_t)(2 * N), '<');
            ans.push_back('>');
            for (ll i = 0; i < M - 1; ++i) {
                ans.push_back('<');
                ans.push_back('>');
            }
        }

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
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
    int n, k;
    cin >> n >> k;

    vector<string> g(n);

    for(int i = 0; i < n; i++)
        cin >> g[i];

    vector<vector<int>> add(n + 2, vector<int>(n + 2, 0));

    int base = 0;

    // ROWS
    for(int i = 0; i < n; i++) {

        int L = n, R = -1;

        for(int j = 0; j < n; j++) {

            if(g[i][j] == 'B') {

                L = min(L, j);
                R = max(R, j);
            }
        }

        // already white row
        if(R == -1) {
            base++;
            continue;
        }

        // impossible
        if(R - L + 1 > k)
            continue;

        int top = max(0, i - k + 1);
        int bottom = min(i, n - k);

        int left = max(0, R - k + 1);
        int right = min(L, n - k);

        if(top <= bottom && left <= right) {

            add[top][left]++;

            add[bottom + 1][left]--;

            add[top][right + 1]--;

            add[bottom + 1][right + 1]++;
        }
    }

    // COLUMNS
    for(int j = 0; j < n; j++) {

        int U = n, D = -1;

        for(int i = 0; i < n; i++) {

            if(g[i][j] == 'B') {

                U = min(U, i);
                D = max(D, i);
            }
        }

        // already white column
        if(D == -1) {
            base++;
            continue;
        }

        // impossible
        if(D - U + 1 > k)
            continue;

        int top = max(0, D - k + 1);
        int bottom = min(U, n - k);

        int left = max(0, j - k + 1);
        int right = min(j, n - k);

        if(top <= bottom && left <= right) {

            add[top][left]++;

            add[bottom + 1][left]--;

            add[top][right + 1]--;

            add[bottom + 1][right + 1]++;
        }
    }

    // 2D prefix sum
    for(int i = 0; i <= n; i++) {

        for(int j = 1; j <= n; j++) {

            add[i][j] += add[i][j - 1];
        }
    }

    for(int j = 0; j <= n; j++) {

        for(int i = 1; i <= n; i++) {

            add[i][j] += add[i - 1][j];
        }
    }

    int ans = 0;

    for(int i = 0; i <= n - k; i++) {

        for(int j = 0; j <= n - k; j++) {

            ans = max(ans, base + add[i][j]);
        }
    }

    cout << ans << '\n';


}

int main() {
    fast_io;
    int tc = 1;
    // cin >> tc;
    while (tc--) {
        solve();
    }
    return 0;
}
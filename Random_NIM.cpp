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

    int N,k;
    cin >> N>>k;
    
    int r0 = 0, r1 = 0, r2 = 0;
    for (int i = 1; i <= N; i++) {
        if (i % 3 == 0) r0++;
        else if (i % 3 == 1) r1++;
        else r2++;
    }
    
    int dp[r0+1][r1+1][r2+1][3];
    memset(dp, 0, sizeof(dp));
    
    dp[1][0][0][0] = 1;
    dp[0][1][0][1] = 1;
    dp[0][0][1][2] = 1;
    
    for (int i = 0; i <= r0; i++) {
        for (int j = 0; j <= r1; j++) {
            for (int k = 0; k <= r2; k++) {
                if (i + j + k <= 1) continue;
                
                long long ways0 = 0, ways1 = 0, ways2 = 0;
                
                if (i > 0) {
                    ways0 = (ways0 + dp[i-1][j][k][1]) % MOD;
                    ways0 = (ways0 + dp[i-1][j][k][2]) % MOD;
                    ways0 = ways0 * i % MOD;
                }
                
                if (j > 0) {
                    ways1 = (ways1 + dp[i][j-1][k][0]) % MOD;
                    ways1 = (ways1 + dp[i][j-1][k][1]) % MOD;
                    ways1 = ways1 * j % MOD;
                }
                
                if (k > 0) {
                    ways2 = (ways2 + dp[i][j][k-1][0]) % MOD;
                    ways2 = (ways2 + dp[i][j][k-1][2]) % MOD;
                    ways2 = ways2 * k % MOD;
                }
                
                if (i > 0) dp[i][j][k][0] = ways0;
                if (j > 0) dp[i][j][k][1] = ways1;
                if (k > 0) dp[i][j][k][2] = ways2;
            }
        }
    }
    
    long long ans = (dp[r0][r1][r2][0] + dp[r0][r1][r2][1] + dp[r0][r1][r2][2]) % MOD;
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
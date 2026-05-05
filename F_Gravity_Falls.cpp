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
    ll k;
    cin >> k;
    vector<vll> arrays(k);
    ll max_array_len = 0;
    
    // Read all arrays
    for(int i = 0; i < k; i++){
        ll n;
        cin >> n;
        arrays[i].resize(n);
        for(int j = 0; j < n; j++){
            cin >> arrays[i][j];
        }
        max_array_len = max(max_array_len, n);
    }
    
    // Find minimum element and its array index for each position
    vll mini(max_array_len, LLONG_MAX);
    vll mini_idx(max_array_len, -1);
    
    for(int i = 0; i < k; i++){
        for(int j = 0; j < arrays[i].size(); j++){
            if(arrays[i][j] < mini[j]){
                mini[j] = arrays[i][j];
                mini_idx[j] = i;
            }
        }
    }
    
    vll ans;
    int last_used_pos = -1;
    
    for(int pos = 0; pos < max_array_len; pos++){
        if(mini_idx[pos] == -1) continue; // No array has element at this position
        
        int array_idx = mini_idx[pos];
        int array_len = arrays[array_idx].size();
        
        // If we can extend from this array
        if(pos > last_used_pos){
            // Add elements from (last_used_pos + 1) to (array_len - 1)
            for(int j = max(0, last_used_pos + 1); j < array_len; j++){
                ans.pb(arrays[array_idx][j]);
            }
            last_used_pos = array_len - 1;
            pos = last_used_pos; // Skip to the last position we used
        }
    }
    
    if(ans.empty()){
        cout << 0 << endl;
    } else {
        print(ans);
    }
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
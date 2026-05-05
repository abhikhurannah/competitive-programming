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
    string s;   
    cin >> s;

    int k;
    cin >> k;

    vvi pos(10);
    for(int i=0;i<s.length();i++){
        pos[s[i]-'0'].pb(i);
    }
    // find first digit
    string ans = "";
    int curr_idx = 0;
    for(int d = 1;d<=9;d++){
        auto it = lower_bound(pos[d].begin(),pos[d].end(),curr_idx);
        if(it != pos[d].end() && *it - curr_idx <= k){
            int found_idx = *it;
            k -= (found_idx- curr_idx);
            curr_idx = found_idx + 1;
            ans += s[found_idx];
            break;
        } 
    }
    // find remaining digits
    while(k>0 && curr_idx < s.length()){
        bool found = false;
        for(int d = 0 ;d<=9;d++){
            auto it = lower_bound(pos[d].begin(),pos[d].end(),curr_idx);
            if(it != pos[d].end() && *it - curr_idx <= k){
                int found_idx = *it;
                k -= (found_idx - curr_idx);
                curr_idx = found_idx + 1;
                ans += s[found_idx];
                found = true;
                break;
            } 
        }
        if(!found) break;
    }
    // curr_idx < s.length()
    if(curr_idx < s.length()){
        ans += s.substr(curr_idx);
    }
    // if k > 0
    if(k>0){
        int n = ans.length();
        ans = ans.substr(0,n-k);
    }
    cout<< ans << endl;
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
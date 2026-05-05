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

// Fast IO
#define fast_io           ios::sync_with_stdio(false); cin.tie(nullptr)

void solve() {
    ll n, k;
    cin >> n >> k;
    vll a(n);
    repl(i, 0, n-1) cin >> a[i];
    
    vll odd_pos;
    repl(i, 0, n-1) {
        if(a[i] & 1) odd_pos.pb(i);
    }
    
    if(len(odd_pos) < k || k <= 0) {
        cout << 0 << endl;
        return;
    }
    
    ll ans = 0;
    
    for(int start = 0; start <= len(odd_pos) - k; start++) {
        int end = start + k - 1;

        ll left_start = (start == 0) ? 0 : odd_pos[start-1] + 1;
        ll left_end = odd_pos[start];
        ll left_ways = left_end - left_start + 1;
        

        ll right_start = odd_pos[end];
        ll right_end = (end == len(odd_pos) - 1) ? n - 1 : odd_pos[end+1] - 1;
        ll right_ways = right_end - right_start + 1;
        
        ans += left_ways * right_ways;
    }
    
    cout << ans << endl;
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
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
    int N;
    ll K;
    cin >> N >> K;
    vll P(N + 1), A(N + 1);
    for(int i = 2; i <= N; ++i) cin >> P[i];
    for(int i = 2; i <= N; ++i) cin >> A[i];

    // Precompute paths from each city to root
    vector<vector<int>> paths(N + 1);
    for(int i = 1; i <= N; ++i) {
        int curr = i;
        while(curr != 0) {
            paths[i].push_back(curr);
            curr = P[curr];
        }
        reverse(paths[i].begin(), paths[i].end()); // Path from 1 to i
    }

    // Compute initial water received (R_i)
    vll R(N + 1);
    for(int i = 1; i <= N; ++i) {
        ll water = K;
        if(i == 1) {
            R[i] = water;
            continue;
        }
        for(int j : paths[i]) {
            if(j == 1) continue;
            water -= water / A[j];
        }
        R[i] = water;
    }

    // Binary search on the minimum water M
    ll low = 0, high = K, ans = 0;
    while(low <= high) {
        ll M = (low + high) / 2;
        bool feasible = false;

        // Compute extra water needed at root for each city
        vector<ll> extra(N + 1, 0);
        for(int i = 1; i <= N; ++i) {
            if(R[i] < M) {
                extra[i] = M - R[i]; // Extra water needed at root
            }
        }

        // Check no-fix case
        if(*max_element(extra.begin() + 1, extra.end()) == 0) {
            feasible = true;
        } else {
            // Try fixing each pipe
            for(int fix = 2; fix <= N; ++fix) {
                bool ok = true;
                ll saved = 0;
                if(fix != 1) {
                    int p = P[fix];
                    ll water_at_p = K; // Water at parent before fixing
                    for(int j : paths[p]) {
                        if(j == 1) continue;
                        water_at_p -= water_at_p / A[j];
                    }
                    saved = water_at_p / A[fix]; // Water saved by fixing pipe
                }
                for(int i = 1; i <= N; ++i) {
                    if(extra[i] == 0) continue; // No extra water needed
                    if(find(paths[i].begin(), paths[i].end(), fix) != paths[i].end()) {
                        // Pipe fix affects this city
                        if(saved < extra[i]) {
                            ok = false; // Cannot satisfy this city
                            break;
                        }
                    } else if(R[i] < M) {
                        ok = false; // City needs extra water but pipe doesn't help
                        break;
                    }
                }
                if(ok) {
                    feasible = true;
                    break;
                }
            }
        }

        if(feasible) {
            ans = M;
            low = M + 1;
        } else {
            high = M - 1;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while(T--) solve();
    return 0;
}
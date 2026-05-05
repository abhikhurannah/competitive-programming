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
#include <map>
#include <set>
#include <limits>
#include <random>
#include <iomanip>
#include <numeric>
#include <cassert>
#include <bitset>
using namespace std;

// Type aliases
using ll    = long long;
using pii   = pair<int, int>;
using pll   = pair<ll, ll>;
using vi    = vector<int>;
using vll   = vector<ll>;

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
#define rep(i, a, b)      for (int i = (a); i <=(b); ++i)
#define per(i, a, b)      for (int i = (b); i >= (a); --i)
#define repl(i, a, b)      for (ll i = (a); i <= (b); ++i)
#define perl(i, a, b)      for (ll i = (b); i >= (a); --i)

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

// Fast IO
#define fast_io           ios::sync_with_stdio(false); cin.tie(nullptr)

// Bit operations
#define setbits(x)        __builtin_popcountll(x)
#define zerobits(x)       __builtin_ctzll(x)

// Heaps
using minheap_i = priority_queue<int, vector<int>, greater<int>>;
using maxheap_i = priority_queue<int>;
using minheap_pii = priority_queue<pii, vector<pii>, greater<pii>>;
using maxheap_pii = priority_queue<pii>;


// Print vector
template <typename T>
void print(const vector<T> &v) {
    for (const auto &x : v) {
        cout << x << " ";
    }
    cout << "\n";
}

// Debug (comment out in submission)
#define debug(x)         cerr << #x << " = " << (x) << '\n'

// DSU with union by rank and size
struct DisjointSet {
    vector<int> parent, rnk, sizeArr;
    DisjointSet(int n) : parent(n+1), rnk(n+1, 0), sizeArr(n+1, 1) {
        rep(i, 0, n+1) parent[i] = i;
    }
    int findUPar(int u) {
        return parent[u] == u ? u : parent[u] = findUPar(parent[u]);
    }
    void unionByRank(int u, int v) {
        u = findUPar(u);
        v = findUPar(v);
        if (u == v) return;
        if (rnk[u] < rnk[v]) swap(u, v);
        parent[v] = u;
        if (rnk[u] == rnk[v]) rnk[u]++;
    }
    void unionBySize(int u, int v) {
        u = findUPar(u);
        v = findUPar(v);
        if (u == v) return;
        if (sizeArr[u] < sizeArr[v]) swap(u, v);
        parent[v] = u;
        sizeArr[u] += sizeArr[v];
    }
};

// Custom comparator example
struct cmpPair {
    bool operator()(const pii &a, const pii &b) const {
        if (a.F != b.F)
            return a.F < b.F;
        return a.S > b.S;
    }
};
ll next_prime(ll n) {
    for (ll i = n; ; ++i) { // O(log(n)) to base e for small n
        bool is_prime = true;
        for(ll j = 2; j * j <= i; ++j) {
            if (i % j == 0) {
                is_prime = false;
                break;
            }
        }
        if (is_prime) {
            return i;
        }
    }
}

void solve() {
    int d;
    cin >> d;
    // case 1 : p^3 
    ll p = next_prime(d+1);

    // case 2 : p^1 * q^1
    ll q = next_prime(d+p);
    
    cout << min(1LL * p * p * p, 1LL * p * q) << "\n";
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



// Problem Statement
// Given integer d, find the smallest positive integer a such that:

// a has at least 4 divisors.

// The absolute difference between any two divisors is ≥ d.

// Key Observations
// To minimize a, target exactly 4 divisors instead of “at least 4”.

// A number has exactly 4 divisors in only two cases:
// Case 1: n = p³ (where p is prime)
// Case 2: n = p * q (where p and q are distinct primes)

// Number of Divisors Formula
// If n = p₁^α * p₂^β * ...,
// Number of divisors = (α+1)(β+1)....

// Conditions for d
// Case 1: n = p³
// Divisors: {1, p, p², p³}

// Condition: p - 1 ≥ d

// Choose smallest prime p ≥ d + 1 → answer = p³.

// Case 2: n = p * q
// Divisors: {1, p, q, pq} (assume p < q)

// Conditions:

// p - 1 ≥ d

// q - p ≥ d

// Choose smallest primes satisfying both → answer = p * q.

// Algorithm
// Find smallest prime p ≥ d + 1.

// Case 1 candidate: p³.

// Find smallest prime q ≥ p + d.

// Case 2 candidate: p * q.

// Output the smaller of the two candidates.

// Complexity Analysis
// Prime search via trial division up to √n.

// Each prime check: O(√n), with n ≤ 10⁴.

// Total per test case: ~O(10³) → well within limits.

// Example
// d = 3:

// p = 5 → p³ = 125

// q = 11 → p*q = 55

// Answer = 55.
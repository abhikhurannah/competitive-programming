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

using ll    = long long;
using pii   = pair<int, int>;
using pll   = pair<ll, ll>;
using vi    = vector<int>;
using vll   = vector<ll>;
using vpii  = vector<pii>;
using vpll  = vector<pll>;
using vvi   = vector<vi>;

const int MOD    = 1e9 + 7;
const int INF    = 1e9;
const ll  LLINF  = 1e18;

#define all(x)            (x).begin(), (x).end()
#define len(x)            static_cast<int>((x).size())
#define F                 first
#define S                 second
#define pb                push_back
#define mpr               make_pair

#define rep(i, a, b)      for (int i = (a); i <= (b); ++i)
#define per(i, a, b)      for (int i = (b); i >= (a); --i)
#define repl(i, a, b)     for (ll i = (a); i <= (b); ++i)
#define perl(i, a, b)     for (ll i = (b); i >= (a); --i)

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

template <typename T>
T sum(const vector<T>& v) {
    return accumulate(v.begin(), v.end(), T(0));
}

template <typename T>
T sum(const vector<vector<T>>& v) {
    T total = 0;
    for (const auto& row : v) {
        total += accumulate(row.begin(), row.end(), T(0));
    }
    return total;
}

template <typename T>
void print(const vector<T>& v) {
    for (const auto& elem : v) {
        cout << elem << " ";
    }
    cout << endl;
}

template <typename T>
void print(const vector<vector<T>>& v) {
    for (const auto& row : v) {
        print(row);
    }
}

template <typename T1, typename T2>
void print(const pair<T1, T2>& p) {
    cout << "(" << p.first << ", " << p.second << ")" << endl;
}

#define fast_io           ios::sync_with_stdio(false); cin.tie(nullptr)

int N;
vi F;

bool build_PS_from_xp(const vi &xp, vi &P, vi &S) {
    vi P_list, S_list;
    for (int v = 1; v <= N; ++v) {
        for (int k = 0; k < xp[v]; ++k) P_list.push_back(v);
        for (int k = 0; k < F[v] - xp[v]; ++k) S_list.push_back(v);
    }
    if (P_list.size() != N || S_list.size() != N) return false;

    for (int i = 1; i < N; ++i) {
        if (P_list[i] < P_list[i-1]) return false;
    }
    for (int i = 1; i < N; ++i) {
        if (S_list[i] > S_list[i-1]) return false;
    }
    for (int i = 0; i < N; ++i) {
        if (S_list[i] > P_list[i]) return false;
    }

    P.assign(N + 1, 0);
    S.assign(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        P[i + 1] = P_list[i];
        S[i + 1] = S_list[i];
    }
    return true;
}

bool construct_A(const vi &P, const vi &S, vi &A) {
    A.assign(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        A[i] = S[i];
        if (A[i] > P[i]) return false;
    }
    return true;
}

bool solve(vi &A) {
    long long sumF = 0;
    for (int v = 1; v <= N; ++v) sumF += F[v];
    if (sumF != 2LL * N || F[1] < N) return false;

    vi xp(N + 1, 0);
    int rem = N;
    for (int v = N; v >= 1 && rem > 0; --v) {
        if (F[v] == 0) continue;
        int can = min(F[v], rem);
        xp[v] = can;
        rem -= can;
    }
    if (rem != 0) return false;

    vi P, S;
    if (!build_PS_from_xp(xp, P, S)) return false;

    if (!construct_A(P, S, A)) return false;

    vi Fc(N + 1, 0);
    vi Pp(N + 1), Ss(N + 1);
    Pp[1] = A[1];
    for (int i = 2; i <= N; ++i) Pp[i] = max(Pp[i-1], A[i]);
    Ss[N] = A[N];
    for (int i = N-1; i >= 1; --i) Ss[i] = min(Ss[i+1], A[i]);
    for (int i = 1; i <= N; ++i) {
        Fc[Pp[i]]++;
        Fc[Ss[i]]++;
    }
    for (int v = 1; v <= N; ++v) {
        if (Fc[v] != F[v]) return false;
    }

    return true;
}

int main() {
    fast_io;
    int T;
    cin >> T;
    while (T--) {
        cin >> N;
        F.assign(N + 1, 0);
        for (int i = 1; i <= N; ++i) cin >> F[i];
        vi A;
        if (!solve(A)) {
            cout << -1 << '\n';
        } else {
            for (int i = 1; i <= N; ++i) {
                cout << A[i] << (i == N ? '\n' : ' ');
            }
        }
    }
    return 0;
}
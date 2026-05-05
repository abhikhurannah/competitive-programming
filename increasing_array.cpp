#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define pb push_back
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vi vector<int>
#define vll vector<ll>
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
#define F first
#define S second
#define mpr make_pair
#define endl "\n"
#define minheap_i priority_queue<int, vector<int>, greater<int>>
#define maxheap_i priority_queue<int>
#define minheap_pii priority_queue<pii, vector<pii>, greater<pii>>
#define maxheap_pii priority_queue<pii>
#define fast_io ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
#define setbits(x) __builtin_popcountll(x)
#define zerobits(x) __builtin_ctzll(x)
#define umap_ii unordered_map<int, int>
#define umap_ll unordered_map<ll, ll>
void print(vector<int> &arr){for(int ele : arr){cout<<ele<<" ";} cout<<endl;}
struct fd_si {
    bool operator()(const pair<int,int>& a, const pair<int,int>& b) const {
        if (a.first != b.first)
            return a.first < b.first;   
        return a.second > b.second;     
    }
};



const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LLINF = 1e18;


void solve() {
    ll n;
    cin >> n;
    vll arr(n);
    for(ll i = 0; i < n; i++) {
        cin >> arr[i];  
    }
    ll moves=0;
    for(ll i = 1; i < n; i++) {
        if(arr[i] < arr[i-1]) {
            moves += (arr[i-1] - arr[i]);
            arr[i] = arr[i-1];
        }
    }
    cout << moves << endl;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int tc = 1; 
    // cin >> tc;
    while (tc--) {
        solve();
    }

    return 0;
}

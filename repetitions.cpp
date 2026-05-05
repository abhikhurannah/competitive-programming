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
    string s;
    cin>> s;
    int n = s.size();
    int i=0;
    int j=1;
    if(n==1){
        cout << n << endl;
        return;
    }
    int len=1;
    int maxlen=1;
    while(j<n){
        if(s[i] == s[j]){
            len++;
            maxlen = max(maxlen, len);
        } else {
            i = j;
            len = 1;
        }
        j++;
    }
    cout << maxlen << endl;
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

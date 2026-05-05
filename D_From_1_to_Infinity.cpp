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
using int64 = long long;
using i128 = __int128_t;

// sum of digits of all numbers from 1 to n
int64 sumDigitsUpto(int64 n) {
    if (n <= 0) return 0;
    int64 res = 0;
    int64 factor = 1;
    while (n / factor > 0) {
        int64 lower = n % factor;
        int64 cur = (n / factor) % 10;
        int64 higher = n / (factor * 10);

        // contribution of full cycles of 0..9 at this position
        res += higher * 45LL * factor;

        // contribution of current digit
        res += (cur * (cur - 1) / 2) * factor;
        res += cur * (lower + 1);

        if (factor > (long long)1e18 / 10) break; // avoid overflow in next multiply
        factor *= 10;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int64 k;
        cin >> k;

        int64 digits = 1;
        int64 cnt = 9;        // count of numbers with 'digits' digits
        int64 start = 1;      // first number of current block
        long long sum = 0;

        while (true) {
            // blockDigits = digits * cnt, compute safely with i128
            i128 blockDigits128 = (i128)digits * (i128)cnt;
            if ((i128)k > blockDigits128) {
                // consume full block
                int64 end = start + cnt - 1;
                sum += sumDigitsUpto(end) - sumDigitsUpto(start - 1);
                // subtract block digit count
                k -= (long long)blockDigits128;
                // move to next block
                start = end + 1;
                digits++;
                cnt *= 10;
            } else {
                // we finish inside this block
                int64 numbers_full = k / digits; // full numbers we can take
                int64 rem = k % digits;          // leftover digits from next number
                if (numbers_full > 0) {
                    int64 end = start + numbers_full - 1;
                    sum += sumDigitsUpto(end) - sumDigitsUpto(start - 1);
                }
                if (rem > 0) {
                    int64 nextNum = start + numbers_full;
                    string s = to_string(nextNum);
                    // add first 'rem' digits of nextNum (left to right)
                    for (int i = 0; i < (int)rem; ++i) sum += s[i] - '0';
                }
                break;
            }
        }

        cout << sum << '\n';
    }
    return 0;
}

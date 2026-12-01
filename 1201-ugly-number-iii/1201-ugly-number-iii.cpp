
class Solution {
public:
    using ll = long long;

    ll getLCM(ll a, ll b) {
        ll g = gcd(a, b);
        a /= g;

        if (a > (ll)INT_MAX / b)
            return (ll)INT_MAX + 1;

        return a * b;
    }

    int nthUglyNumber(int n, int a, int b, int c) {

        ll limit = INT_MAX;

        ll ab = getLCM(a, b);
        ll ac = getLCM(a, c);
        ll bc = getLCM(b, c);

        ll abc = getLCM(ab, c);

        ll low = 1, high = limit;

        while (low < high) {

            ll mid = low + (high - low) / 2;

            ll cnt = mid / a + mid / b + mid / c
                   - mid / ab - mid / ac - mid / bc
                   + mid / abc;

            if (cnt >= n)
                high = mid;
            else
                low = mid + 1;
        }

        return (int)low;
    }
};

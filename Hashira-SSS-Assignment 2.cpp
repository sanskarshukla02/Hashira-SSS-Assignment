#include <bits/stdc++.h>
using namespace std;

using int128 = __int128;

// Convert base string to decimal (__int128)
int128 toDecimal(const string &s, int base) {
    int128 val = 0;
    for (char c : s) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = tolower(c) - 'a' + 10;
        val = val * base + digit;
    }
    return val;
}

// Convert __int128 to string
string toString(int128 x) {
    if (x == 0) return "0";
    bool neg = (x < 0);
    if (neg) x = -x;
    string s;
    while (x > 0) {
        s.push_back('0' + (x % 10));
        x /= 10;
    }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

// Evaluate polynomial
int128 evalPoly(const vector<long double> &coeff, int128 x) {
    long double res = 0, p = 1;
    for (long double c : coeff) {
        res += c * p;
        p *= (long double)x;
    }
    return (int128)llround(res);
}

// Interpolation (Lagrange)
vector<long double> interpolate(const vector<pair<int128,int128>> &pts, int k) {
    vector<long double> poly(k, 0.0);
    for (int i = 0; i < k; i++) {
        vector<long double> basis = {1.0};
        long double denom = 1.0;
        for (int j = 0; j < k; j++) {
            if (i == j) continue;
            vector<long double> newBasis(basis.size() + 1, 0.0);
            for (int b = 0; b < (int)basis.size(); b++) {
                newBasis[b] -= basis[b] * (long double)pts[j].first;
                newBasis[b+1] += basis[b];
            }
            denom *= (long double)(pts[i].first - pts[j].first);
            basis = newBasis;
        }
        for (int b = 0; b < (int)basis.size(); b++) {
            poly[b] += basis[b] * (long double)pts[i].second / denom;
        }
    }
    return poly;
}

int main() {
    int n = 10, k = 7;
    map<int,pair<int,string>> shares = {
        {1,{6,"13444211440455345511"}},
        {2,{15,"aed7015a346d635"}},
        {3,{15,"6aeeb69631c227c"}},
        {4,{16,"e1b5e05623d881f"}},
        {5,{8,"316034514573652620673"}},
        {6,{3,"2122212201122002221120200210011020220200"}},
        {7,{3,"20120221122211000100210021102001201112121"}},
        {8,{6,"20220554335330240002224253"}},
        {9,{12,"45153788322a1255483"}},
        {10,{7,"1101613130313526312514143"}}
    };

    vector<pair<int128,int128>> points;
    for (auto &p : shares) {
        points.push_back({p.first, toDecimal(p.second.second, p.second.first)});
    }

    vector<pair<int128,int128>> subset(points.begin(), points.begin()+k);
    vector<long double> coeff = interpolate(subset, k);

    cout << "===== Test Case 2 =====\n";
    cout << "Wrong Shares:\n";
    vector<pair<int128,int128>> rightShares;
    for (auto &pt : points) {
        if (evalPoly(coeff, pt.first) != pt.second) {
            cout << "(" << pt.first << "," << toString(pt.second) << ")\n";
        } else {
            rightShares.push_back(pt);
        }
    }
    cout << "Right Shares:\n";
    for (auto &pt : rightShares) {
        cout << "(" << pt.first << "," << toString(pt.second) << ")\n";
    }
}

#include <bits/stdc++.h>
using namespace std;

//Trim whitespace
static inline string trim(const string& s) {
    size_t i = 0, j = s.size();
    while (i < j && isspace((unsigned char)s[i])) ++i;
    while (j > i && isspace((unsigned char)s[j-1])) --j;
    return s.substr(i, j - i);
}

//Check all digits
static bool all_digits(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit((unsigned char)c)) return false;
    return true;
}

//Validate double-like format
bool isValidDoubleLike(const string& raw) {
    string s = trim(raw);
    if (s.empty()) return false;

    size_t pos = 0;
    if (s[pos] == '+' || s[pos] == '-') {
        ++pos;
        if (pos == s.size()) return false;
    }

    size_t dot = s.find('.', pos);
    if (dot == string::npos) {
        string intPart = s.substr(pos);
        return all_digits(intPart);
    } else {
        if (s.find('.', dot + 1) != string::npos) return false;

        string intPart = s.substr(pos, dot - pos);
        string fracPart = s.substr(dot + 1);

        if (intPart.empty() || fracPart.empty()) return false;
        if (!all_digits(intPart) || !all_digits(fracPart)) return false;
        return true;
    }
}

struct BigDec {
    int sign = +1;
    string intPart;
    string fracPart;
};

//Remove leading zeros in integer part
static void normalizeInt(string& a) {
    size_t i = 0;
    while (i + 1 < a.size() && a[i] == '0') ++i;
    a.erase(0, i);
    if (a.empty()) a = "0";
}

//Remove trailing zeros from fractional part
static void trimFrac(string& b) {
    while (!b.empty() && b.back() == '0') b.pop_back();
}

//Convert valid string into structured number
BigDec parseBigDec(const string& raw) {
    string s = trim(raw);
    BigDec out;
    size_t pos = 0;

    if (s[pos] == '+') out.sign = +1, ++pos;
    else if (s[pos] == '-') out.sign = -1, ++pos;

    size_t dot = s.find('.', pos);
    if (dot == string::npos) {
        out.intPart = s.substr(pos);
        out.fracPart.clear();
    } else {
        out.intPart = s.substr(pos, dot - pos);
        out.fracPart = s.substr(dot + 1);
    }

    normalizeInt(out.intPart);
    return out;
}

//Compare magnitudes (ignore sign)
int cmpMag(const BigDec& a, const BigDec& b) {
    size_t fa = a.fracPart.size(), fb = b.fracPart.size();
    size_t fmax = max(fa, fb);

    if (a.intPart.size() < b.intPart.size()) return -1;
    if (a.intPart.size() > b.intPart.size()) return +1;

    if (a.intPart < b.intPart) return -1;
    if (a.intPart > b.intPart) return +1;

    for (size_t i = 0; i < fmax; i++) {
        char da = (i < fa) ? a.fracPart[i] : '0';
        char db = (i < fb) ? b.fracPart[i] : '0';
        if (da < db) return -1;
        if (da > db) return +1;
    }
    return 0;
}

//Add magnitudes
BigDec addMag(BigDec a, BigDec b) {
    BigDec r;
    r.sign = +1;

    size_t fa = a.fracPart.size(), fb = b.fracPart.size();
    size_t fmax = max(fa, fb);
    a.fracPart.append(fmax - fa, '0');
    b.fracPart.append(fmax - fb, '0');

    int carry = 0;
    string fsum(fmax, '0');
    for (int i = (int)fmax - 1; i >= 0; --i) {
        int s = (a.fracPart[i]-'0') + (b.fracPart[i]-'0') + carry;
        fsum[i] = char('0' + (s % 10));
        carry = s / 10;
    }

    string isum;
    int ia = (int)a.intPart.size()-1, ib = (int)b.intPart.size()-1;
    while (ia >= 0 || ib >= 0 || carry) {
        int da = (ia >= 0) ? a.intPart[ia]-'0' : 0;
        int db = (ib >= 0) ? b.intPart[ib]-'0' : 0;
        int s = da + db + carry;
        isum.push_back(char('0' + (s % 10)));
        carry = s / 10;
        ia--; ib--;
    }
    reverse(isum.begin(), isum.end());

    r.intPart = isum;
    r.fracPart = fsum;
    normalizeInt(r.intPart);
    return r;
}

//Subtract magnitudes (big >= small)
BigDec subMag(BigDec big, BigDec small) {
    BigDec r;
    r.sign = +1;

    size_t fb = big.fracPart.size(), fs = small.fracPart.size();
    size_t fmax = max(fb, fs);
    big.fracPart.append(fmax - fb, '0');
    small.fracPart.append(fmax - fs, '0');

    int borrow = 0;
    string fdiff(fmax, '0');
    for (int i = (int)fmax - 1; i >= 0; --i) {
        int d = (big.fracPart[i]-'0') - (small.fracPart[i]-'0') - borrow;
        if (d < 0) d += 10, borrow = 1;
        else borrow = 0;
        fdiff[i] = char('0' + d);
    }

    string idiff;
    int ib = (int)big.intPart.size()-1, is = (int)small.intPart.size()-1;
    while (ib >= 0) {
        int d = (big.intPart[ib]-'0') - ((is >= 0) ? small.intPart[is]-'0' : 0) - borrow;
        if (d < 0) d += 10, borrow = 1;
        else borrow = 0;
        idiff.push_back(char('0' + d));
        ib--; is--;
    }

    while (idiff.size() > 1 && idiff.back() == '0') idiff.pop_back();
    reverse(idiff.begin(), idiff.end());

    r.intPart = idiff;
    r.fracPart = fdiff;
    normalizeInt(r.intPart);
    return r;
}

//Signed addition
BigDec add(const BigDec& a, const BigDec& b) {
    BigDec r;
    if (a.sign == b.sign) {
        r = addMag(a, b);
        r.sign = a.sign;
    } else {
        int cmp = cmpMag(a, b);
        if (cmp == 0) {
            r.sign = +1; r.intPart = "0"; r.fracPart.clear();
            return r;
        } else if (cmp > 0) {
            r = subMag(a, b); r.sign = a.sign;
        } else {
            r = subMag(b, a); r.sign = b.sign;
        }
    }
    if (r.intPart == "0") {
        bool allz = true;
        for (char c : r.fracPart) if (c != '0') allz = false;
        if (allz) r.sign = +1;
    }
    return r;
}

//Format final output string
string toStringForPrint(BigDec x) {
    trimFrac(x.fracPart);
    if (x.intPart == "0" && x.fracPart.empty()) return "0";
    string out;
    if (x.sign < 0) out.push_back('-');
    out += x.intPart;
    if (!x.fracPart.empty()) out += "." + x.fracPart;
    return out;
}

int main(int argc, char* argv[]) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    ifstream fin(argv[1]);
    if (!fin) {
        cerr << "Error: cannot open file\n";
        return 1;
    }

    string line;
    size_t lineNo = 0;

    while (getline(fin, line)) {
        lineNo++;
        string raw = trim(line);
        if (raw.empty() || raw[0] == '#') continue;

        string aStr, bStr, extra;
        stringstream ss(raw);
        if (!(ss >> aStr >> bStr) || (ss >> extra)) {
            cout << "Line " << lineNo << ": invalid format\n";
            continue;
        }

        bool aOk = isValidDoubleLike(aStr);
        bool bOk = isValidDoubleLike(bStr);

        if (!aOk || !bOk) {
            cout << "Line " << lineNo << ": INVALID\n";
            continue;
        }

        BigDec A = parseBigDec(aStr);
        BigDec B = parseBigDec(bStr);
        BigDec C = add(A, B);

        cout << "Line " << lineNo << ": " << toStringForPrint(A)
             << " + " << toStringForPrint(B)
             << " = " << toStringForPrint(C) << "\n";
    }

    return 0;
}

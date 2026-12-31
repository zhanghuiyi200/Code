#include "High_precision.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {

// ---------- 内部工具（仅本文件使用） ----------

// 是否为负数
inline bool isNeg(const std::string& s) {
    return !s.empty() && s[0] == '-';
}

// 取绝对值：去掉符号与无意义前导 0，返回非负规范串
std::string absVal(const std::string& s) {
    std::string r = isNeg(s) ? s.substr(1) : s;
    std::size_t pos = r.find_first_not_of('0');
    return pos == std::string::npos ? "0" : r.substr(pos);
}

// 取相反数
std::string negate(const std::string& s) {
    if (absVal(s) == "0") return "0";
    return isNeg(s) ? s.substr(1) : "-" + s;
}

// 比较两个非负规范串的大小：返回 -1 / 0 / 1
int cmpAbs(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

// 两个非负规范串相加，返回非负规范串
std::string addAbs(const std::string& a, const std::string& b) {
    std::string x = a, y = b;
    std::reverse(x.begin(), x.end());
    std::reverse(y.begin(), y.end());
    std::string ans;
    int carry = 0;
    std::size_t n = std::max(x.size(), y.size());
    for (std::size_t i = 0; i < n; ++i) {
        int s = carry;
        if (i < x.size()) s += x[i] - '0';
        if (i < y.size()) s += y[i] - '0';
        ans.push_back(static_cast<char>('0' + s % 10));
        carry = s / 10;
    }
    if (carry) ans.push_back(static_cast<char>('0' + carry));
    std::reverse(ans.begin(), ans.end());
    return ans; // 不会产生前导 0（除结果本身为 0）
}

// 两个非负规范串相减，要求 |a| >= |b|，返回非负规范串
std::string subAbs(const std::string& a, const std::string& b) {
    std::string x = a, y = b;
    std::reverse(x.begin(), x.end());
    std::reverse(y.begin(), y.end());
    std::string ans;
    int borrow = 0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        int d = (x[i] - '0') - borrow;
        borrow = 0;
        if (i < y.size()) d -= y[i] - '0';
        if (d < 0) { d += 10; borrow = 1; }
        ans.push_back(static_cast<char>('0' + d));
    }
    std::reverse(ans.begin(), ans.end());
    std::size_t pos = ans.find_first_not_of('0');
    return pos == std::string::npos ? "0" : ans.substr(pos);
}

// 两个非负规范串相乘（竖式），返回非负规范串
std::string mulAbs(const std::string& a, const std::string& b) {
    if (a == "0" || b == "0") return "0";
    std::string x = a, y = b;
    std::reverse(x.begin(), x.end());
    std::reverse(y.begin(), y.end());
    const std::size_t lena = x.size(), lenb = y.size();
    std::string res(lena + lenb, '0'); // 两数乘积最多 lena+lenb 位
    for (std::size_t i = 0; i < lena; ++i) {
        unsigned long long carry = 0;
        for (std::size_t j = 0; j < lenb || carry; ++j) {
            unsigned long long cur = res[i + j] - '0';
            if (j < lenb) cur += static_cast<unsigned long long>(x[i] - '0') * (y[j] - '0');
            cur += carry;
            res[i + j] = static_cast<char>('0' + cur % 10);
            carry = cur / 10;
        }
    }
    std::reverse(res.begin(), res.end());
    std::size_t pos = res.find_first_not_of('0');
    return pos == std::string::npos ? "0" : res.substr(pos);
}

// 非负长除法，返回 {商, 余数}，要求除数非 0
std::pair<std::string, std::string> divmodAbs(const std::string& a, const std::string& b) {
    std::string quot, rem;
    for (char c : a) {
        rem.push_back(c);
        std::size_t p = rem.find_first_not_of('0');
        rem = (p == std::string::npos) ? "0" : rem.substr(p);
        int qd = 0;
        while (cmpAbs(rem, b) >= 0) {
            rem = subAbs(rem, b);
            ++qd;
        }
        quot.push_back(static_cast<char>('0' + qd));
    }
    std::size_t p = quot.find_first_not_of('0');
    if (p == std::string::npos) quot = "0"; else quot = quot.substr(p);
    return {quot, rem};
}

} // namespace

// ---------- 公开接口 ----------

std::string add(const std::string& a, const std::string& b) {
    const bool na = isNeg(a), nb = isNeg(b);
    const std::string pa = absVal(a), pb = absVal(b);
    if (na == nb) {
        std::string s = addAbs(pa, pb);
        return (na && s != "0") ? "-" + s : s;
    }
    // 一正一负：异号相加，实际是比较绝对值后相减
    const std::string& pos = na ? pb : pa;
    const std::string& neg = na ? pa : pb;
    const int c = cmpAbs(neg, pos);
    if (c == 0) return "0";
    if (c < 0) return subAbs(pos, neg);
    return "-" + subAbs(neg, pos);
}

std::string minus(const std::string& a, const std::string& b) {
    return add(a, negate(b));
}

std::string multiplication(const std::string& a, const std::string& b) {
    const bool neg = isNeg(a) != isNeg(b);
    std::string r = mulAbs(absVal(a), absVal(b));
    return (neg && r != "0") ? "-" + r : r;
}

std::string mul(const std::string& a, const std::string& b) {
    return multiplication(a, b);
}

std::string division(const std::string& a, const std::string& b) {
    const std::string bb = absVal(b);
    if (bb == "0") throw std::invalid_argument("High_precision: division by zero");
    const bool neg = isNeg(a) != isNeg(b);
    std::string q = divmodAbs(absVal(a), bb).first;
    return (neg && q != "0") ? "-" + q : q;
}

std::string mod(const std::string& a, const std::string& b) {
    const std::string bb = absVal(b);
    if (bb == "0") throw std::invalid_argument("High_precision: modulo by zero");
    std::string r = divmodAbs(absVal(a), bb).second;
    // 余数符号与被除数一致（与 C++ 整数 % 语义一致）
    return (isNeg(a) && r != "0") ? "-" + r : r;
}

int compare(const std::string& a, const std::string& b) {
    const bool na = isNeg(a), nb = isNeg(b);
    if (na && !nb) return -1;
    if (!na && nb) return 1;
    const int c = cmpAbs(absVal(a), absVal(b));
    if (c == 0) return 0;
    return na ? -c : c;
}

bool cmp(const std::string& a, const std::string& op, const std::string& b) {
    const int c = compare(a, b);
    if (op == ">")  return c > 0;
    if (op == ">=") return c >= 0;
    if (op == "<")  return c < 0;
    if (op == "<=") return c <= 0;
    if (op == "==" || op == "=") return c == 0;
    if (op == "!=") return c != 0;
    throw std::invalid_argument("High_precision: unknown comparator \"" + op + "\"");
}

std::string power(const std::string& a, long long n) {
    if (n < 0) throw std::invalid_argument("High_precision: negative exponent");
    const bool negRes = isNeg(a) && (n % 2 == 1);
    std::string base = absVal(a), result = "1";
    while (n > 0) {
        if (n & 1) result = mulAbs(result, base);
        n >>= 1;
        if (n) base = mulAbs(base, base);
    }
    return (negRes && result != "0") ? "-" + result : result;
}

std::string factorial(long long n) {
    if (n < 0) throw std::invalid_argument("High_precision: factorial of negative number");
    std::string result = "1";
    for (long long i = 2; i <= n; ++i)
        result = mulAbs(result, std::to_string(i));
    return result;
}

std::string gcd(const std::string& a, const std::string& b) {
    std::string x = absVal(a), y = absVal(b);
    while (y != "0") {
        std::string t = y;
        y = mod(x, y); // x、y 均为非负，余数非负
        x = t;
    }
    return x;
}

std::string lcm(const std::string& a, const std::string& b) {
    const std::string x = absVal(a), y = absVal(b);
    if (x == "0" || y == "0") return "0";
    const std::string g = gcd(x, y);
    // lcm = (x / gcd) * y，先除后乘可减小中间结果规模
    return absVal(multiplication(division(x, g), y));
}

#ifndef HIGH_PRECISION_H
#define HIGH_PRECISION_H

#include <string>

/*
 * 高精度整数库（支持任意位数的有符号整数运算）
 *
 * 约定：
 *  - 所有入参均为合法的十进制整数字符串，可带可选的 '-' 号，例如 "123"、"-9876543210"。
 *  - 内部统一把 "+0"、"-0"、"00" 视为 "0"。
 *  - division / mod 除数不能为 0，否则抛出 std::invalid_argument。
 *  - power / factorial 指数、阶乘参数为非负整数，负数会抛出 std::invalid_argument。
 */

std::string add(const std::string& a, const std::string& b);              // a + b
std::string minus(const std::string& a, const std::string& b);            // a - b
std::string multiplication(const std::string& a, const std::string& b);   // a * b
std::string mul(const std::string& a, const std::string& b);              // a * b（multiplication 的别名）
std::string division(const std::string& a, const std::string& b);         // a / b（整除，向零截断）
std::string mod(const std::string& a, const std::string& b);              // a % b（余数符号与被除数一致）
int compare(const std::string& a, const std::string& b);                  // -1 / 0 / 1
bool cmp(const std::string& a, const std::string& op, const std::string& b); // 支持 > >= < <= == !=
std::string power(const std::string& a, long long n);                     // a^n
std::string factorial(long long n);                                       // n!
std::string gcd(const std::string& a, const std::string& b);              // 最大公约数
std::string lcm(const std::string& a, const std::string& b);              // 最小公倍数

#endif // HIGH_PRECISION_H

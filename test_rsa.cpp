//#include "rsa.h"
//#include <iostream>
//
//using namespace std;
//
//int test_number = 0;
//int failures = 0;
//
//void check(bool ok) {
//    test_number++;
//    if (!ok) {
//        failures++;
//        cout << "Test " << test_number << " FAILED" << endl;
//    }
//}
//int main() {
//    check(mul_mod(7, 8, 5) == 1);
//    check(mul_mod(0, 99, 7) == 0);
//    check(mul_mod(123456789012ULL, 987654321098ULL, 1000036000099ULL) == 813538246183ULL);
//    check(mod_exp(3, 644, 645) == 36);
//    check(mod_exp(1819, 13, 2537) == 2081);
//    check(mod_exp(5, 0, 7) == 1);
//    check(mod_exp(2, 1000000000ULL, 1000000007ULL) == 140625001ULL);
//    check(gcd(252, 198) == 18);
//    check(gcd(13, 2436) == 1);
//    check(gcd(17, 0) == 17);
//    long long s, t;
//    long long g = extended_gcd(252, 198, s, t);
//    check(g == 18 && s == 4 && t == -5);
//    g = extended_gcd(4620, 101, s, t);
//    check(g == 1 && s == -35 && t == 1601);
//    check(mod_inverse(3, 7) == 5);
//    check(mod_inverse(101, 4620) == 1601);
//    check(mod_inverse(13, 2436) == 937);
//    bool threw = false;
//    try { mod_inverse(2, 6); }
//    catch (const invalid_argument&) { threw = true; }
//    check(threw);
//    check(is_prime(2) && is_prime(2539) && is_prime(1000003));
//    check(!is_prime(0) && !is_prime(1) && !is_prime(2537) && !is_prime(561));
//    unsigned long long n, d;
//    generate_keys(43, 59, 13, n, d);
//    check(n == 2537 && d == 937);
//    threw = false;
//    try { generate_keys(42, 59, 13, n, d); }
//    catch (const invalid_argument&) { threw = true; }
//    check(threw);
//    threw = false;
//    try { generate_keys(43, 43, 13, n, d); }
//    catch (const invalid_argument&) { threw = true; }
//    check(threw);
//    threw = false;
//    try { generate_keys(43, 59, 2, n, d); }
//    catch (const invalid_argument&) { threw = true; }
//    check(threw);
//    check(encrypt(1819, 2537, 13) == 2081);
//    check(encrypt(1415, 2537, 13) == 2182);
//    check(decrypt(981, 2537, 937) == 704);
//    check(decrypt(461, 2537, 937) == 1115);
//    check(block_size(2537) == 2);
//    check(encrypt_text("STOP", 2537, 13) == "2081 2182");
//    check(encrypt_text("Stop!", 2537, 13) == "2081 2182");
//    check(encrypt_text("abc", 2537, 13) == "0001 0027");
//    check(decrypt_text("0981 0461", 2537, 937) == "HELP");
//    check(decrypt_text(encrypt_text("DISCRETE", 2537, 13), 2537, 937) == "DISCRETE");
//    if (failures == 0) cout << "All tests passed" << endl;
//    else cout << failures << " test(s) failed" << endl;
//    return 0;
//}
//#include "rsa.h"
//#include <iostream>
//
//using namespace std;
//int main() {
//    unsigned long long n = 1000036000099ULL, e = 65537;
//    string ct = "0614157364221 0502078796304 0031583460315";
//    unsigned long long p = 2;
//    while (n % p != 0) p++;
//    unsigned long long q = n / p;
//    unsigned long long phi = (p - 1) * (q - 1);
//    unsigned long long d = mod_inverse(e, phi);
//    cout << "p = " << p << "\nq = " << q << "\nd = " << d << "\nMessage: "
//        << decrypt_text(ct, n, d) << endl;
//}
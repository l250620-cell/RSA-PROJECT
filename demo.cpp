#include "rsa.h"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;
int main() {
    unsigned long long p, q, e, n = 0, d = 0;
    while (true) {
        cout << "Enter p q e: ";
        if (!(cin >> p >> q >> e)) return 1;
        try { generate_keys(p, q, e, n, d); break; }
        catch (const invalid_argument& ex) { cout << "Error: " << ex.what() << endl; }
    }
    int k = block_size(n);
    cout << "Public key: n = " << n << ", e = " << e << "\nPrivate key: d = " << d
        << "\nBlock size: " << k << " letters\n";
    string msg;
    getline(cin, msg);
    cout << "Message: ";
    getline(cin, msg);
    string clean;
    for (size_t i = 0; i < msg.size(); i++)
        if (isalpha((unsigned char)msg[i])) clean += (char)toupper((unsigned char)msg[i]);
    while (clean.size() % k) clean += 'X';
    cout << "Cleaned: " << clean << "\nPlaintext blocks:";
    for (size_t i = 0; i < clean.size(); i += k) {
        unsigned long long M = 0;
        for (int j = 0; j < k; j++) M = M * 100 + (clean[i + j] - 'A');
        cout << " " << M;
    }
    string c = encrypt_text(clean, n, e);
    cout << "\nCiphertext: " << c << "\nDecrypted: " << decrypt_text(c, n, d) << endl;
}
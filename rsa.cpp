#include "rsa.h"
#include <string>
#include <cctype>
#include <vector>


using namespace std;

unsigned long long mul_mod(unsigned long long a, unsigned long long b, unsigned long long m) {
    a %= m; b %= m;
    unsigned long long result = 0;
    while (b > 0) {
        if (b % 2 == 1) result = (result + a) % m;
        a = (a + a) % m;
        b = b / 2;
    }
    return result;
}

unsigned long long mod_exp(unsigned long long b, unsigned long long n, unsigned long long m) {
    unsigned long long x = 1 % m, power = b % m;
    while (n > 0) {
        if (n % 2 == 1) x = mul_mod(x, power, m);
        power = mul_mod(power, power, m);
        n = n / 2;
    }
    return x;
}

unsigned long long encrypt(unsigned long long M, unsigned long long n, unsigned long long e) {
    if (M >= n) throw invalid_argument("M >= n");
    return mod_exp(M, e, n);
}

unsigned long long decrypt(unsigned long long C, unsigned long long n, unsigned long long d) {
    if (C >= n) throw invalid_argument("C >= n");
    return mod_exp(C, d, n);
}

int block_size(unsigned long long n) {
    unsigned long long z = 25;
    if (z >= n) throw invalid_argument("n too small");
    int k = 1;
    while (k < 9) {
        unsigned long long next = z * 100 + 25;
        if (next >= n) break;
        z = next; k++;
    }
    return k;
}

string encrypt_text(const string& text, unsigned long long n, unsigned long long e) {
    int k = block_size(n);
    string clean;
    for (size_t i = 0; i < text.size(); i++) {
        unsigned char c = (unsigned char)text[i];
        if (isalpha(c)) clean += (char)toupper(c);
    }
    while (clean.size() % k != 0) clean += 'X';
    size_t width = to_string(n).length();
    string out;
    for (size_t i = 0; i < clean.size(); i += k) {
        unsigned long long M = 0;
        for (int j = 0; j < k; j++) M = M * 100 + (unsigned long long)(clean[i + j] - 'A');
        string c = to_string(encrypt(M, n, e));
        while (c.length() < width) c = "0" + c;
        if (!out.empty()) out += ' ';
        out += c;
    }
    return out;
}

string decrypt_text(const string& blocks, unsigned long long n, unsigned long long d) {
    int k = block_size(n);
    string out;
    unsigned long long num = 0;
    bool have = false;
    for (size_t i = 0; i <= blocks.size(); i++) {
        if (i < blocks.size() && blocks[i] >= '0' && blocks[i] <= '9') {
            num = num * 10 + (unsigned long long)(blocks[i] - '0');
            have = true;
        }
        else {
            if (have) {
                unsigned long long M = decrypt(num, n, d);
                string letters(k, 'A');
                for (int j = k - 1; j >= 0; j--) {
                    unsigned long long v = M % 100; M /= 100;
                    if (v > 25) throw invalid_argument("wrong key");
                    letters[j] = (char)('A' + v);
                }
                out += letters;
            }
            num = 0; have = false;
        }
    }
    return out;
}
//HAFSAS PART


// B2: gcd (Euclidean algorithm)
// Finds the greatest common divisor of a and b.
// basically we divide b util it becomes 0 as remainder
unsigned long long gcd(unsigned long long a, unsigned long long b)
{
    while (b != 0)
    {
        unsigned long long r = a % b;
        a = b;
        b = r; //store remainder as b to check condition b does not equal to 0
    }
    return a;
}

// B3: extended_gcd
// bascially first of all we find the gcd of a and b and then two number s,t such that  g = s*a + t*b.
//  Go forward: run the Euclidean algorithm and save every quotient (a / b) in a vector.
//  Go backward: start with x = 1, y = 0 (g = 1*g + 0*0).
//  For each quotient q, from last to first, update x to y,and y = x - q*y).
//  At the end s = x and t = y, then return the gcd.
long long extended_gcd(long long a, long long b, long long& s, long long& t)
{
    vector<long long> quotients;
    long long r0 = a, r1 = b;
    //forward euclidean algorithm step 1
    while (r1 != 0)
    {
        quotients.push_back(r0 / r1); // storing all the quotients in a vector
        long long r = r0 % r1;
        r0 = r1; //The old divisor becomes the new number
        r1 = r;  //and the remainder becomes the new divisor.
    }
    // Back substituition
    long long x = 1, y = 0;
    for (int i = (int)quotients.size() - 1; i >= 0; i--)
    {
        long long temp = y;           // we store the old value of y in temp bc we need to use it to update x
        y = x - quotients[i] * y;     // New y = Old x − q × Old y
        x = temp;                     // New x = Old y
    }
    s = x;
    t = y;
    return r0;
}

// B4: mod_inverse
// Finds the number between 0 and m-1 that multiplies with a to give 1 (mod m).

unsigned long long mod_inverse(unsigned long long a, unsigned long long m)
{
    long long s, t;
    if (m == 0 || extended_gcd((long long)a, (long long)m, s, t) != 1)
        throw invalid_argument("no inverse");
    long long r = s % (long long)m;
    if (r < 0) r += (long long)m;
    return (unsigned long long)r;
}

// B5: is_prime by trial division
// Checks whether n is prime.

bool is_prime(unsigned long long n)
{
    if (n < 2) return false;
    for (unsigned long long d = 2; d <= n / d; d++)
        if (n % d == 0) return false;
    return true;
}

// B6: generate_keys
// Here we basically make our public and private keys 

void generate_keys(unsigned long long p, unsigned long long q, unsigned long long e,
    unsigned long long& n, unsigned long long& d)
{
    if (!is_prime(p) || !is_prime(q) || p == q) //check p and q are prime and different
        throw invalid_argument("p and q must be distinct primes");

    unsigned long long phi = (p - 1) * (q - 1); //totient calculation

    if (e <= 1 || e >= phi || gcd(e, phi) != 1) //Check that e is valid : 1 < e < phi and gcd(e, phi) = 1, else throw an error.
        throw invalid_argument("invalid e");
    n = p * q;                                  // n = pq
    d = mod_inverse(e, phi);                    // Set d as inverse of e mod phi, using mod_inverse
}
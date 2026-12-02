#pragma once
#ifndef RSA_H
#define RSA_H
#include <string>
#include <stdexcept>
unsigned long long mul_mod(unsigned long long a, unsigned long long b, unsigned long long m); //b0
unsigned long long mod_exp(unsigned long long b, unsigned long long n, unsigned long long m); //b1
unsigned long long gcd(unsigned long long a, unsigned long long b); //b2
long long extended_gcd(long long a, long long b, long long& s, long long& t); //b3
unsigned long long mod_inverse(unsigned long long a, unsigned long long m); //b4
bool is_prime(unsigned long long n); //b5
void generate_keys(unsigned long long p, unsigned long long q, unsigned long long e, unsigned long long& n, unsigned long long& d); //b6
unsigned long long encrypt(unsigned long long M, unsigned long long n, unsigned long long e); //b7
unsigned long long decrypt(unsigned long long C, unsigned long long n, unsigned long long d); //b7
int block_size(unsigned long long n); //b8
std::string encrypt_text(const std::string& text, unsigned long long n, unsigned long long e); //b8
std::string decrypt_text(const std::string& blocks, unsigned long long n, unsigned long long d); //b8
#endif
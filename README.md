# RSA Project

## Build and run
g++ -std=c++17 -O2 rsa.cpp test_rsa.cpp -o test_rsa
./test_rsa

g++ -std=c++17 -O2 rsa.cpp demo.cpp -o demo
./demo

g++ -std=c++17 -O2 rsa.cpp break_key.cpp -o break_key
./break_key

## break_key output
p = 1000003
q = 1000033
d = 983264276609
Message: NUMBERTHEORYISFUNX

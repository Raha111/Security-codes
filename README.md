# Cryptography Lab Implementations

C++ implementations of classical and public-key cryptography, written for the Computer and Network Security Lab at Khulna University of Engineering & Technology (KUET).

> These are textbook versions written for learning. Do not use them to protect real data.

## Contents

| File | What it does | Input |
|---|---|---|
| `rsa.cpp` | RSA key generation, encryption and decryption | primes `p`, `q`, message |
| `rsa_signature.cpp` | RSA signing and verification | none |
| `RSAmul.cpp` | RSA multiplicative homomorphic property | `p`, `q`, two messages |
| `productcipher.cpp` | RSA encryption and decryption of two messages and their product | two messages, `p`, `q` |
| `elgamal.cpp` | ElGamal encryption and decryption | none |
| `elgamal_signature.cpp` | ElGamal signing and verification | none |
| `elgamal_product.cpp` | ElGamal multiplicative homomorphic property | two messages |
| `primitive root.cpp` | Finds primitive elements modulo a small prime | prime `p` |
| `ceasar cipher.cpp` | Caesar cipher | text, shift |
| `transposition cipher.cpp` | Columnar transposition cipher | plaintext and key, without spaces |

## Requirements

- A C++17 compiler
- [Boost.Multiprecision](https://www.boost.org/libs/multiprecision) headers for the RSA and ElGamal programs

On Ubuntu or Debian:

```bash
sudo apt install g++ libboost-dev
```

## Build and run

```bash
g++ -std=c++17 rsa.cpp -o rsa
./rsa
```

Put quotes around file names that contain spaces:

```bash
g++ -std=c++17 "primitive root.cpp" -o primitive_root
./primitive_root
```

For RSA, each message (and, in the product examples, the product of the two messages) should be a number smaller than `n = p × q`.

## Limitations

- RSA is used without padding, and signatures are computed without hashing the message.
- Random values come from an unseeded `rand()`, which is predictable and not cryptographically secure.
- Several programs use fixed or small parameters for demonstration.

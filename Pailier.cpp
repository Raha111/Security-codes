#include <iostream>
#include <boost/multiprecision/cpp_int.hpp>
#include <boost/integer/common_factor_rt.hpp>
#include <boost/multiprecision/integer.hpp>
#include <vector>
#include <random>

using namespace boost::multiprecision;
using namespace std;

// Function to generate a random number in the range [1, max_val - 1]
cpp_int generateRandomLessThan(const cpp_int& max_val)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<uint64_t> dis(1, static_cast<uint64_t>(max_val - 1));
    return dis(gen);
}

// Function to compute L(u, n) = (u - 1) / n
cpp_int L(const cpp_int& u, const cpp_int& n)
{
    return (u - 1) / n;
}

cpp_int modInverse(const cpp_int& a, const cpp_int& mod) {
    cpp_int m0 = mod;

    cpp_int x = 1;
    cpp_int y = 0;

    if (mod == 1) {
        return 0;
    }
    cpp_int A = a;
    cpp_int M = mod;

    while (A > 1) {
        cpp_int quotient = A / M;

        cpp_int temp = M;
        M = A % M;
        A = temp;

        temp = y;
        y = x - quotient * y;
        x = temp;
    }

    if (x < 0) {
        x += m0;
    }

    return x;
}


// Function for modular exponentiation (a^b mod c)
cpp_int power(const cpp_int& base, const cpp_int& exp, const cpp_int& mod)
{
    cpp_int result = 1;
    cpp_int base_power = base % mod;
    cpp_int exponent = exp;

    while (exponent > 0)
    {
        if (exponent % 2 == 1)
        {
            result = (result * base_power) % mod;
        }
        base_power = (base_power * base_power) % mod;
        exponent /= 2;
    }

    return result;
}

cpp_int gcdExtended(cpp_int a, cpp_int b, cpp_int* x, cpp_int* y)
{
    if (a == 0)
    {
        *x = 0, *y = 1;
        return b;
    }
    cpp_int x1, y1;
    cpp_int gcd = gcdExtended(b % a, a, &x1, &y1);
    *x = y1 - (b / a) * x1;
    *y = x1;

    return gcd;
}

// Function to generate keys for Paillier Cryptosystem
void keygeneration(cpp_int p,cpp_int q,cpp_int& n,cpp_int& g,cpp_int& lamda, cpp_int& miu)
{
    cpp_int pp,qq,phi;
    n = p*q;
    phi = (p-1)*(q-1);
    lamda = phi / gcdExtended(p-1,q-1,&pp,&qq); // lcm(a,b) = (a*b)/gcd(a,b)
    g = n+1;
    cpp_int t1 = power(g,lamda,n*n);
    t1 = L(t1,n);
    miu = modInverse(t1,n);

    cout<<"Public Key: "<<endl;
    cout<<"n = "<<n<<endl<<"g = "<<g<<endl<<endl;
    cout<<"Private key: "<<endl;
    cout<<"lamda = "<<lamda<<endl<<"miu = "<<miu<<endl<<endl;
}

// Function to encrypt a message using the Paillier Cryptosystem
cpp_int encryption(cpp_int m,cpp_int g, cpp_int n)
{
    cpp_int r = generateRandomLessThan(n);
    cpp_int pp,qq;
    while(gcdExtended(r,n,&pp,&qq)!=1)
    {
        r = generateRandomLessThan(n);
    }
    // ci = (g^m)*(r^n) (mod n^2) = ((g^m mod n^2) * (r^n mod n^2)) mod n^2
    cpp_int t1 = power(g,m,n*n);
    cpp_int t2 = power(r,n,n*n);
    cpp_int cipher_text = t1*t2 % (n*n);
    cout<<"Encrypted Message: "<<endl<<cipher_text<<endl<<endl;
    return cipher_text;
}
// Function to decrypt a message using the Paillier Cryptosystem
cpp_int decryption(cpp_int ci, cpp_int lamda, cpp_int miu, cpp_int n)
{
    cpp_int t1 = power(ci,lamda,n*n);
    t1 = L(t1,n);

    cpp_int decm = t1*miu % n;
    cout<<"Decrypted Message: "<<decm<<endl;
    return decm;
}


int main()
{
    cpp_int n,g;
    cpp_int lamda,miu;
    // prime number p and q of length 80, you can take more if you want
    cpp_int p("38236289378762802208129591020540989640630538880089999715186673623174676559929521");
    cpp_int q("39160469598201570358315088717907109528604441783358229668244717495525724508959783");

    //function call for key generation
    keygeneration(p,q,n,g,lamda,miu);

    //original message
    cpp_int msg = 123456789;

    //function call for encryption
    cpp_int c = encryption(msg,g,n);
    cout<<"Original message: "<<msg<<endl;

    //function call for decryption
    cpp_int d = decryption(c,lamda,miu,n);

    if(msg==d)
    {
        cout<<endl<<"Encryption - Decryption successful"<<endl;
    }

    return 0;
}

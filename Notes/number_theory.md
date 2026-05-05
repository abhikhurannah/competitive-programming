
## Number theory

1. **primality test**

    - The sieve of Eratosthenes is much faster than checking each number individually (O(n^2) for brute force, O(n sqrt(n)) for sqrt method).
    - It efficiently finds all primes up to n in a single pass, using marking instead of repeated division.
    - For large ranges, sieve is the preferred method for generating primes, especially when multiple queries or prime lists are needed.

    ```cpp
    // bruteforce  O(N)
    bool isPrime(int n){
        for(int i=2 ; i<n ; i++){
            if(n%i ==0){
                return false;
            }
        }
        return n > 1;
    }

    // square root method O(sqrt(N))
    bool isPrime(int n){
        for(int i=2; i*i <n ; i++){
            if(n%i ==0){
                return false;
            }
        }
        return n > 1;
    }

    // sieve of erathosthenes O(n log log n)
    void sieve(int n){
        bool primes[n+1];
        fill(primes,primes+n+1,true);

        primes[0] = primes[1] = false;

        for(int i=2;i*i<=n;i++){
            if(primes[i]){
                // print all primes
                cout<<i<<" ";
                for(int j=i*i;j<=n;j+=i){
                    primes[j] = false;
                }
            }
        }       
    }
    ```

2. **Prime Factorisation**

    - finding all factors of a number

    ```cpp
        // trial factorisation 
        void factorise(int n){
            for(int i=2;i*i<=n ;i++){
                while(n% i ==0){
                    cout<< i <<endl;
                    n/=i;
                }
            }
            if(n!=1) cout<< n <<endl;
        }

    ```

3. **GCD and LCM**

    - GCD (Greatest Common Divisor) is the largest number that divides two numbers.
    - LCM (Least Common Multiple) is the smallest number divisible by both numbers.
    - Euclidean algorithm computes GCD in O(log min(a, b)).
    - Formula: lcm(a, b) = (a * b) / gcd(a, b)

    ```cpp
    // Euclidean algorithm for GCD
    int gcd(int a, int b){
        return b == 0 ? a : gcd(b, a % b);
    }

    // LCM using GCD
    int lcm(int a, int b){
        return (a / gcd(a, b)) * b;
    }
    ```

4. **Euler's Totient Function (phi)**

    - phi(n) counts numbers from 1 to n that are coprime to n.
    - Formula: If n = p1^a1 * p2^a2 * ... * pk^ak, then phi(n) = n * (1 - 1/p1) * (1 - 1/p2) ...
    - Complexity: O(sqrt(n))

    ```cpp
    int phi(int n){
        int result = n;
        for(int i=2;i*i<=n;i++){
            if(n%i==0){
                while(n%i==0) n/=i;
                result -= result/i;
            }
        }
        if(n>1) result -= result/n;
        return result;
    }
    ```

5. **Modular Exponentiation**

    - Computes (a^b) % m efficiently.
    - Useful for large powers and cryptography.
    - Complexity: O(log b)

    ```cpp
    int mod_pow(int a, int b, int m){
        int res = 1;
        a %= m;
        while(b > 0){
            if(b & 1) res = (1LL * res * a) % m;
            a = (1LL * a * a) % m;
            b >>= 1;
        }
        return res;
    }
    ```



6. **Modular Inverse & Inverse Modular Exponentiation**

    - The modular inverse of a number a modulo m is a number x such that (a * x) % m = 1.
    - Modular inverse exists only if gcd(a, m) = 1.
    - If m is prime, use Fermat's Little Theorem: a^{-1} ≡ a^{m-2} (mod m).
    - For non-prime m, use Extended Euclidean Algorithm.

    ```cpp

    int mod_inverse(int a, int m) {
        return mod_pow(a, m-2, m); 
    }

    // Modular inverse using Extended Euclidean Algorithm (works for any m)
    int extended_gcd(int a, int b, int &x, int &y) {
        if (b == 0) {
            x = 1; y = 0;
            return a;
        }
        int x1, y1;
        int d = extended_gcd(b, a % b, x1, y1);
        x = y1;
        y = x1 - y1 * (a / b);
        return d;
    }

    int mod_inverse_euclid(int a, int m) {
        int x, y;
        int g = extended_gcd(a, m, x, y);
        if (g != 1) return -1; // Inverse doesn't exist
        x = (x % m + m) % m;
        return x;
    }
    ```

    - Inverse modular exponentiation: To solve for x in a^x ≡ b (mod m), use discrete logarithm algorithms (not covered here; usually not efficient for large m).   



### **Modular Arithmetic**

Modular arithmetic deals with remainders after division by a fixed modulus m.
For any integers a, b and modulus m:

1. addition :
    - (a + b) % m = ((a % m) + (b % m)) % m
2. subtraction :
    - (a - b) % m = ((a % m) - (b % m) + m) % m
3. multiplication :
    - (a * b) % m = ((a % m) * (b % m)) % m
4. division :
    - (a / b) % m = (a * b^{-1}) % m, where b^{-1} is the modular inverse of b modulo m
    - Modular inverse exists only if gcd(b, m) = 1
    - To compute b^{-1}, use Fermat's Little Theorem if m is prime: b^{-1} = b^{m-2} % m


```cpp
    int m = 1e9 + 7;

    int mod_add(int a,int b,int m){ // addition
        return (a%m + b*m) % m ;
    }
    int mod_sub(int a,int b,int m){ // subtraction
        return (a%m - b*m + m) % m ;
    }
    int mod_mul(int a,int b,int m){ // multiplication
        return (a%m * b*m) % m ;
    }
    int mod_expo(int a,int b,int m){ // exponentiation
        if(b==0) return 1;
        int res = mod_expo(a,b/2,m);
        res = mod_mul(res,res,m);
        if(b% 2==1) res = mod_mul(res,a,m);
        return res;
    }
    int mod_inv(int a, int m){ // a^-1
        return mod_expo(a,m-2,m);  // Fermat's Little Theorem
    } 

    int mod_div(int a,int b,int m){   // division
        return mod_mul(a,mod_inv(b));
    }

```

### 
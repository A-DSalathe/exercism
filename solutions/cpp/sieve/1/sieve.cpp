#include "sieve.h"

namespace sieve {

// TODO: add your solution here
std::vector<int> primes(int limit) {
    std::vector<int> primes;
    if (limit < 2) {
        return primes;
    }

    std::vector<bool> is_prime(limit + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int num = 2; num <= limit; ++num) {
        if (is_prime[num]) {
            primes.push_back(num);
            for (int multiple = num * 2; multiple <= limit; multiple += num) {
                is_prime[multiple] = false;
            }
        }
    }

    return primes;
}
}  // namespace sieve

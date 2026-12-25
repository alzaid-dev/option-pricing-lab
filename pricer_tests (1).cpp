#include <cassert>
#include <iostream>
#include "option_pricing.h"

bool close(double a, double b, double tol) {
    return std::fabs(a - b) < tol;
}

int main() {
    Option call{100, 100, 0.05, 0.2, 1.0, true};
    Option put = call;
    put.isCall = false;

    // known textbook values
    assert(close(blackScholes(call), 10.4506, 0.001));
    assert(close(blackScholes(put), 5.5735, 0.001));

    // put-call parity
    assert(close(blackScholes(call) - blackScholes(put),
                 100 - 100 * std::exp(-0.05), 1e-9));

    assert(close(monteCarlo(call, 1000000), blackScholes(call), 0.1));
    assert(close(delta(call), 0.6368, 0.001));
    assert(close(impliedVol(call, blackScholes(call)), 0.2, 1e-4));
    assert(impliedVol(call, 500) < 0);

    std::cout << "All tests passed\n";
}

#include <iostream>
#include "option_pricing.h"

int main() {
    Option o;
    char type;

    std::cout << "Spot Strike Rate Vol Years Type(c/p)\n";
    std::cout << "Example: 100 100 0.07 0.2 1 c\n";
    if (!(std::cin >> o.spot >> o.strike >> o.rate >> o.vol >> o.time >> type)
        || o.spot <= 0 || o.strike <= 0 || o.vol <= 0 || o.time <= 0
        || (type != 'c' && type != 'p')) {
        std::cout << "Invalid input\n";
        return 1;
    }
    o.isCall = (type == 'c');

    std::cout << "Black-Scholes: " << blackScholes(o) << '\n';
    for (int paths = 1000; paths <= 1000000; paths *= 10)
        std::cout << "Monte Carlo " << paths << " paths: " << monteCarlo(o, paths) << '\n';

    std::cout << "Delta: " << delta(o) << '\n';
    std::cout << "Gamma: " << gammaValue(o) << '\n';
    std::cout << "Vega:  " << vega(o) << '\n';

    double market;
    std::cout << "Market price for implied vol: ";
    if (std::cin >> market) {
        double iv = impliedVol(o, market);
        if (iv < 0) std::cout << "No volatility matches this price\n";
        else std::cout << "Implied vol: " << iv << '\n';
    }
}

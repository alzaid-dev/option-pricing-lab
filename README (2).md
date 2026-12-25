# Option Pricing Lab (C++17)

Prices European call and put options in two ways and compares them.

- Black-Scholes formula
- Monte Carlo simulation of the price at expiry
- Delta, Gamma, Vega
- Implied volatility (Newton's method with a bisection fallback)

## Run

    g++ -std=c++17 -O2 pricer.cpp -o pricer && ./pricer
    g++ -std=c++17 -O2 pricer_tests.cpp -o tests && ./tests

Try the input `100 100 0.07 0.2 1 c`.

## Assumptions

Constant volatility and rate, no dividends, exercise only at expiry.
Real markets do not fully follow these.

Built with AI assistance. I am still learning parts of this code.

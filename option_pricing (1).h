#pragma once
#include <algorithm>
#include <cmath>
#include <random>

struct Option {
    double spot;    // current stock price
    double strike;
    double rate;    // risk-free rate per year, 0.07 means 7%
    double vol;     // volatility per year
    double time;    // years to expiry
    bool isCall;
};

// All functions assume spot, strike, vol and time are positive.

// Probability that a standard normal value is below x
inline double normCdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

inline double normPdf(double x) {
    return std::exp(-0.5 * x * x) / std::sqrt(2.0 * std::acos(-1.0));
}

inline double d1(const Option& o) {
    return (std::log(o.spot / o.strike) + (o.rate + 0.5 * o.vol * o.vol) * o.time)
           / (o.vol * std::sqrt(o.time));
}

inline double blackScholes(const Option& o) {
    double a = d1(o);
    double b = a - o.vol * std::sqrt(o.time);
    double discountedStrike = o.strike * std::exp(-o.rate * o.time);
    if (o.isCall)
        return o.spot * normCdf(a) - discountedStrike * normCdf(b);
    return discountedStrike * normCdf(-b) - o.spot * normCdf(-a);
}

// Simulate the price at expiry many times and average the payoff
inline double monteCarlo(const Option& o, int paths, unsigned seed = 42) {
    std::mt19937 gen(seed);
    std::normal_distribution<double> normal(0.0, 1.0);

    double drift = (o.rate - 0.5 * o.vol * o.vol) * o.time;
    double spread = o.vol * std::sqrt(o.time);
    double sum = 0.0;

    for (int i = 0; i < paths; i++) {
        double finalPrice = o.spot * std::exp(drift + spread * normal(gen));
        double payoff = o.isCall ? finalPrice - o.strike : o.strike - finalPrice;
        sum += std::max(payoff, 0.0);
    }
    return std::exp(-o.rate * o.time) * sum / paths;
}

// Greeks: how the option price changes
inline double delta(const Option& o) {
    return o.isCall ? normCdf(d1(o)) : normCdf(d1(o)) - 1.0;
}

inline double gammaValue(const Option& o) {
    return normPdf(d1(o)) / (o.spot * o.vol * std::sqrt(o.time));
}

inline double vega(const Option& o) {
    return o.spot * normPdf(d1(o)) * std::sqrt(o.time);  // per 1.00 change in vol
}

// Find the volatility that gives the market price. Uses Newton's method,
// and halves the range instead if Newton jumps outside it.
// Returns -1 if no volatility between 0.01% and 500% fits.
inline double impliedVol(Option o, double marketPrice) {
    double low = 0.0001, high = 5.0;

    o.vol = low;
    if (marketPrice < blackScholes(o)) return -1;
    o.vol = high;
    if (marketPrice > blackScholes(o)) return -1;

    o.vol = 0.3;  // first guess
    for (int i = 0; i < 100; i++) {
        double diff = blackScholes(o) - marketPrice;
        if (std::fabs(diff) < 1e-8) return o.vol;

        if (diff > 0) high = o.vol;
        else low = o.vol;

        double next = o.vol - diff / vega(o);
        if (!(next > low && next < high)) next = 0.5 * (low + high);
        o.vol = next;
    }
    return o.vol;
}

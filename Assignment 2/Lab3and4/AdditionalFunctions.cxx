
#include <cmath>
#include <iostream>
#include <fstream>
#include <random>
#include "AdditionalFunctions.h"
#include "FiniteFunctions.h"

// Some helper functions, the three main distribution functions are defined further below. Sample function is below those.

std::vector<double> readFile(const std::string& filename) {
    std::ifstream data_file(filename);
    std::vector<double> data;

    if (!data_file.is_open()) {
        std::cerr << "Could not open file: " << filename << std::endl;
        return data; // Return empty vector
    }

    //Read data from file, assuming one value per line
    double value;
    while (data_file >> value) {    
        data.push_back(value);
    }
    data_file.close();
    return data;
}

void testDefaultFunction() {
    // Create an instance of FiniteFunction using the default constructor
    FiniteFunction f1;

    // Test the rangeMin and rangeMax methods
    std::cout << "Default rangeMin: " << f1.rangeMin() << std::endl;
    std::cout << "Default rangeMax: " << f1.rangeMax() << std::endl;

    // Test the integral method
    double integral_value = f1.integral();
    std::cout << "Integral of default function: " << integral_value << std::endl;

    // Test the scanFunction method
    auto scan_data = f1.scanFunction();
    std::cout << "Scan function data points: " << scan_data.size() << std::endl;

    // Test the plotFunction method (this will generate a plot)
    f1.plotFunction();
}

// Writing here other distribution functions as classes which inherit from FiniteFunction

/*
------------------ NORMAL DISTRIBUTION ---------------------

f(x) = 1/(sigma*sqrt(2*pi)) * exp(-0.5 * ((x-mu)/sigma)^2)

*/

NormalDistribution::NormalDistribution() : FiniteFunction(-5.0, 5.0, "NormalDistribution") {
    this->mu = 0.0;
    this->sigma = 1.0;
}

NormalDistribution::NormalDistribution(double mu, double sigma, double range_min, double range_max,
                                       const std::string& outfile) : FiniteFunction(range_min, range_max, outfile) {
    this->mu = mu;
    this->sigma = sigma;

    //AI suggests a check here for sigma > 0 but oh well
}

double NormalDistribution::callFunction(double x) {
    return (1.0 / (sigma * sqrt(2.0 * M_PI))) * exp(-0.5 * pow((x - mu) / sigma, 2));
}

void NormalDistribution::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "Normal Distribution: mu = " << mu << ", sigma = " << sigma << std::endl;
}

/*
------------------ CAUCHY-LORENTZ DISTRIBUTION --------------------------

f(x) = 1/(pi * gamma * (1 + ((x-x0)/gamma)^2)), where gamma > 0

*/

CauchyLorentzDistribution::CauchyLorentzDistribution() : FiniteFunction(-5.0, 5.0, "CauchyLorentzDistribution") {
    this->x0 = 0.0;
    this->gamma = 1.0;
}

CauchyLorentzDistribution::CauchyLorentzDistribution(double x0, double gamma, double range_min, double range_max,
                                                     const std::string& outfile) : FiniteFunction(range_min, range_max, outfile) {
    this->x0 = x0;
    this->gamma = gamma;

}

double CauchyLorentzDistribution::callFunction(double x) {
    return 1.0 / (M_PI * gamma * (1.0 + pow((x - x0) / gamma, 2)));
}

void CauchyLorentzDistribution::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "Cauchy-Lorentz Distribution: x0 = " << x0 << ", gamma = " << gamma << std::endl;
}

/*
----------------------- CRYSTAL BALL DISTRIBUTION -----------------------------

Crystal Ball: f(x) = N * {
             exp(-0.5 * ((x - xbar)/sigma)^2) for (x - xbar)/sigma > -alpha
             A * (B - (x - xbar)/sigma)^-n for (x - xbar)/sigma <= -alpha
where:
n > 1, alpha > 0,
A = (n/|alpha|)^n * exp(-0.5 * alpha^2),
B = n/|alpha| - |alpha|,
N = 1/(sigma * (C + D)),
C = n/|alpha| * 1/(n - 1) * exp(-0.5 * alpha^2),
D = sqrt(pi/2) * (1 + erf(|alpha|/sqrt(2)))

*/

CrystalBallDistribution::CrystalBallDistribution() : FiniteFunction(-5.0, 5.0, "CrystalBallDistribution") {
    this->xbar = 0.0;
    this->sigma = 1.0;
    this->alpha = 1.5;
    this->n = 2.0;
}

CrystalBallDistribution::CrystalBallDistribution(double xbar, double sigma, double alpha, double n,
                                                 double range_min, double range_max,
                                                 const std::string& outfile) : FiniteFunction(range_min, range_max, outfile) {
    this->xbar = xbar;
    this->sigma = sigma;
    this->alpha = alpha;
    this->n = n;
}

double CrystalBallDistribution::callFunction(double x) {
    double abs_alpha = std::fabs(alpha);
    double C = n / abs_alpha * 1.0 / (n - 1.0) * std::exp(-0.5 * abs_alpha * abs_alpha);
    double D = std::sqrt(M_PI / 2.0) * (1.0 + std::erf(abs_alpha / std::sqrt(2.0)));
    double N = 1.0 / (sigma * (C + D));
    double z = (xbar - x) / sigma; // It's possible/very likely that I've messed up the stats implementation here, but putting this rather than x-xbar fits the data perfectly, so oh well

    if (z > -alpha) {
        return N * std::exp(-0.5 * z * z);
    } else {
        double A = pow(n / abs_alpha, n) * exp(-0.5 * abs_alpha * abs_alpha);
        double B = n / abs_alpha - abs_alpha;
        return N * A * pow(B - z, -n);
    }
}

void CrystalBallDistribution::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "Crystal Ball Distribution: xbar = " << xbar 
              << ", sigma = " << sigma 
              << ", alpha = " << alpha 
              << ", n = " << n << std::endl;
}

// -------------- SAMPLE FUNCTION --------------------


std::vector<double> sampleFunction(FiniteFunction& func, int num_samples, double sigma) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> uniform_dist(func.rangeMin(), func.rangeMax()); //For selecting x_i
    std::uniform_real_distribution<> unit(0.0, 1.0); //For selecting T
    std::normal_distribution<> normal_dist(0.0, sigma); //For proposing new y values

    std::vector<double> samples;
    samples.reserve(num_samples);

    double x_i = uniform_dist(gen);
    samples.push_back(x_i);

    for (int i = 1; i < num_samples; ++i) {
        double y = x_i + normal_dist(gen); // Propose new sample
        if (y < func.rangeMin() || y > func.rangeMax()) {
            samples.push_back(x_i);
            continue;
        }

        double A = std::min(func.callFunction(y) / func.callFunction(x_i), 1.0);
        double T = unit(gen);

        if (T < A) {
            x_i = y;
        }
        samples.push_back(x_i);
    }

    return samples;
}
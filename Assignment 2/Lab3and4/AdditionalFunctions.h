
#include <string>
#include <vector>
#include "FiniteFunctions.h"

#pragma once

std::vector<double> readFile(const std::string& filename);
void testDefaultFunction();
std::vector<double> sampleFunction(FiniteFunction& func, int num_samples, double sigma = 1.0);

class NormalDistribution : public FiniteFunction {

public:
    NormalDistribution();
    NormalDistribution(double mu, double sigma, double range_min, double range_max, 
                       const std::string& outfile = "NormalDistribution");
    double callFunction(double x) override;
    void printInfo() override;

private:
    double mu = 0.0;
    double sigma = 1.0;
};

class CauchyLorentzDistribution : public FiniteFunction {

public:
    CauchyLorentzDistribution();
    CauchyLorentzDistribution(double x0, double gamma, double range_min, double range_max, 
                              const std::string& outfile = "CauchyLorentzDistribution");

    double callFunction(double x) override;
    void printInfo() override;

private:
    double x0 = 0.0;
    double gamma = 1.0;
};

class CrystalBallDistribution : public FiniteFunction {

public:
    CrystalBallDistribution();
    CrystalBallDistribution(double xbar, double sigma, double alpha, double n, 
                            double range_min, double range_max,\
                            const std::string& outfile = "CrystalBallDistribution");

    double callFunction(double x) override;
    void printInfo() override;

private:
    double xbar = 0.0;
    double sigma = 1.0;
    double alpha = 1.5;
    double n = 2.0;
};
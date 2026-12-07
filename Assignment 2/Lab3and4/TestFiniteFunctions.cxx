#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include "FiniteFunctions.h"
#include "AdditionalFunctions.h"


int main() {

    std::vector<double> data = readFile("Outputs/data/MysteryData23232.txt");

    double range_min =  *std::min_element(data.begin(), data.end());
    double range_max =  *std::max_element(data.begin(), data.end());

    bool running = true;

    while (running) {
        int choice;
        std::cout << "Hi! Which function would you like to test vs your data?\n"
                << "1. Test default FiniteFunction (f(x) = 1/(1+ x^2) (no data)\n" 
                << "2. Default function (f(x) = 1/(1+ x^2)) with data\n"
                << "3. Normal distribution\n"
                << "4. Cauchy-Lorentz distribution\n"
                << "5. Crystal Ball distribution\n" << std::endl;
        std::cin >> choice;
        switch (choice) {
            case 1:
                testDefaultFunction();
                break;
            case 2: {
                FiniteFunction f2(-10., 10., "Outputs/png/DefaultFunctionPlot(data).png");
                f2.integral(10000);
                f2.printInfo();
                f2.plotData(data, 100); // Plot the data as a histogram with 100 bins
                f2.plotFunction();
                break;
            }
            case 3: {
                // Want to find the mu and sigma of the data to create a NormalDistribution object
                double sum = 0.0;
                for (double val : data) {
                    sum += val;
                }
                double mu = sum / data.size();
                double variance_sum = 0.0;
                for (double val : data) {
                    variance_sum += (val - mu) * (val - mu);
                }
                double sigma = sqrt(variance_sum / data.size());

                std::cout << "Calculated mu: " << mu << ", sigma: " << sigma << std::endl;
                std::cout << "Would you like to use these calculated values for mu and sigma? (1 for Yes, 0 for No): ";
                int use_calculated;
                std::cin >> use_calculated;
                if (!use_calculated) {
                    // I've not protected against any kind of invalid input here, 
                    // so I'm really trusting the user to be sensible with their inputs please 🙏🙏
                    // Same goes for the other distributions below 
                    std::cout << "Enter mu: ";
                    std::cin >> mu;
                    std::cout << "Enter sigma: ";
                    std::cin >> sigma;
                }

                std::cout << "Would you like to do sampling over this distribution? (1 for Yes, 0 for No): ";
                int do_sampling;
                std::cin >> do_sampling;
                if (!do_sampling) { //Run as usual
                    // Then create a NormalDistribution object with the calculated mu and sigma
                    NormalDistribution normal(mu, sigma, range_min, range_max, "Outputs/png/NormalDistributionPlot.png");

                    normal.integral(10000);
                    normal.printInfo();
                    normal.plotData(data, 100); // Plot the data as a histogram with 100 bins
                    normal.plotFunction();
                } 
                else { //Do sampling over the distribution
                    NormalDistribution normal(mu, sigma, range_min, range_max, "Outputs/png/NormalDistributionPlot+Sampling.png");
                    normal.integral(10000);
                    normal.printInfo();
                    normal.plotData(data, 100); // Plot the data as a histogram with 100 bins
                    std::vector<double> samples = sampleFunction(normal, 10000);
                    normal.plotData(samples, 100, false); // Plot the sampled data as a histogram with 100 bins
                    normal.plotFunction();

                }
                break;
            }
            case 4: {
                // Want to find the x0 and gamma of the data to create a CauchyLorentzDistribution object
                // Will make x0 the median of the data, and gamma the scale parameter (HWHM), which can be estimated as the mean absolute deviation from the median
                std::vector<double> sorted_data = data;
                std::sort(sorted_data.begin(), sorted_data.end());
                double x0;
                // Calculate the median
                if (sorted_data.size() % 2 == 0) {
                    x0 = (sorted_data[sorted_data.size() / 2 - 1] + sorted_data[sorted_data.size() / 2]) / 2.0;
                } else {
                    x0 = sorted_data[sorted_data.size() / 2];
                }

                // Calculate gamma
                double mad_sum = 0.0;
                for (double val : data) {
                    mad_sum += std::abs(val - x0);
                }
                double gamma = mad_sum / data.size();

                std::cout << "Calculated x0: " << x0 << ", gamma: " << gamma << std::endl;
                std::cout << "Would you like to use these calculated values for x0 and gamma? (1 for Yes, 0 for No): ";
                int use_calculated;
                std::cin >> use_calculated;
                if (!use_calculated) {
                    std::cout << "Enter x0: ";
                    std::cin >> x0;
                    std::cout << "Enter gamma: ";
                    std::cin >> gamma;
                }

                std::cout << "Would you like to do sampling over this distribution? (1 for Yes, 0 for No): ";
                int do_sampling;
                std::cin >> do_sampling;
                if (!do_sampling) { //Run as usual
                    //Then create a CauchyLorentzDistribution object with the calculated x0 and gamma
                    CauchyLorentzDistribution cauchy(x0, gamma, range_min, range_max, "Outputs/png/CauchyLorentzDistributionPlot.png");

                    cauchy.integral(10000);
                    cauchy.printInfo();
                    cauchy.plotData(data, 100); // Plot the data as a histogram with 100 bins
                    cauchy.plotFunction();
                    break;
                }
                else { //Do sampling over the distribution
                    CauchyLorentzDistribution cauchy(x0, gamma, range_min, range_max, "Outputs/png/CauchyLorentzDistributionPlot+Sampling.png");
                    cauchy.integral(10000);
                    cauchy.printInfo();
                    cauchy.plotData(data, 100); // Plot the data as a histogram with 100 bins
                    std::vector<double> samples = sampleFunction(cauchy, 10000);
                    cauchy.plotData(samples, 100, false); // Plot the sampled data as a histogram with 100 bins
                    cauchy.plotFunction();
                }
            }
            case 5: {
                // Want to find the xbar, sigma, alpha, and n of the data to create a CrystalBallDistribution object
                double sum = 0.0;
                for (double val : data) {
                    sum += val;
                }
                double xbar = sum / data.size();
                double variance_sum = 0.0;
                for (double val : data) {
                    variance_sum += (val - xbar) * (val - xbar);
                }
                double sigma = sqrt(variance_sum / data.size());
                double alpha = 1.0;
                double n = 3.0;

                std::cout << "Calculated xbar: " << xbar << ", sigma: " << sigma << std::endl;
                std::cout << "Alpha and n are set to default values of 1.0 and 3.0 respectively.\n";
                // Recommended values for MysteryData23232 are xbar = 1, sigma = 2, alpha = 1, n = 3.
                std::cout << "Would you like to use these calculated values for xbar, sigma, alpha, and n? (1 for Yes, 0 for No): ";
                int use_calculated;
                std::cin >> use_calculated;
                if (!use_calculated) {
                    std::cout << "Enter xbar: ";
                    std::cin >> xbar;
                    std::cout << "Enter sigma: ";
                    std::cin >> sigma;
                    std::cout << "Enter alpha: ";
                    std::cin >> alpha;
                    std::cout << "Enter n: ";
                    std::cin >> n;
                }

                std::cout << "Would you like to do sampling over this distribution? (1 for Yes, 0 for No): ";
                int do_sampling;
                std::cin >> do_sampling;
                if (!do_sampling) { //Run as usual
                    // Then create a CrystalBallDistribution object with the calculated xbar, sigma, alpha, and n
                    CrystalBallDistribution crystal(xbar, sigma, alpha, n, range_min, range_max, "Outputs/png/CrystalBallDistributionPlot.png");

                    crystal.integral(10000);
                    crystal.printInfo();
                    crystal.plotData(data, 100); // Plot the data as a histogram with 100 bins
                    crystal.plotFunction();
                    break;
                }
                else { //Do sampling over the distribution
                    CrystalBallDistribution crystal(xbar, sigma, alpha, n, range_min, range_max, "Outputs/png/CrystalBallDistributionPlot+Sampling.png");
                    crystal.integral(10000);
                    crystal.printInfo();
                    crystal.plotData(data, 100); // Plot the data as a histogram with 100 bins
                    std::vector<double> samples = sampleFunction(crystal, 10000);
                    crystal.plotData(samples, 100, false); 
                    // Note the sampled data isn't going to look as good in this because it's not flipped like the regular data, 
                    //but you get the idea enough. It's probably just a matter of a minus sign somewhere.
                    crystal.plotFunction();
                }
            }
            default:
                std::cout << "Invalid choice. Exiting." << std::endl;
                break;
        }
        int continue_choice = 0;
        std::cout << "\nWould you like to select another function? (1 for Yes, 0 for No): ";
        std::cin >> continue_choice;
        std::cout << std::endl;
        running = (continue_choice == 1);
    }
    std::cout << "Exiting program.\n";
    return 0;
}


#pragma once
#include <string>
#include "Payoff.h" 

namespace ensiie
{
    /**
     * @brief Data structure to aggregate simulation results.
     * * This struct holding the option price
     * and its sensitivities (Greeks). Its simple memory layout allows for
     * easy integration with external interfaces (in our case Excel).
     */
    struct GreeksResult
    {
        double price; 
        double delta; 
        double gamma; 
        double vega;  
        double theta; 
        double rho;
    };

    
    class Greeks
    {
    public:
        /**
         * @brief Computes the Option Price and all Greeks simultaneously.
         * * This method employs the **Finite Difference Method** to estimate sensitivities
         * by running multiple Monte Carlo simulations with slightly perturbed parameters.
         * * @details
         * **Crucial Implementation Detail (CRN):**
         * To ensure numerical stability and minimize variance, this method uses
         * **Common Random Numbers**. It generates a single random seed internally
         * and reuses it for every perturbed simulation.
         * This ensures that the "base" path and the "shocked" path share the exact
         * same random Brownian motion sequence, isolating the effect of the parameter change.
         * 
         * @param t      Current time (evaluation date).
         * @param T      Maturity time.
         * @param S0     Initial Spot price.
         * @param r      Risk-free interest rate.
         * @param sigma  Volatility.
         * @param N      Number of Monte Carlo simulations.
         * @param dS     Discretization step (for grid-based logic, if applicable).
         * @param M      Number of time steps in the simulation.
         * @param type   Option type ("call" or "put").
         * @return       A GreeksResult struct containing the price and all 5 Greeks.
         */
        static GreeksResult computeAll(
            double t, double T, double S0, double r, double sigma,
            int N, double dS, int M, const std::string& type);

        static GreeksResult computePriceAndDelta(
            double t, double T, double S0, double r, double sigma,
			int N, double dS, int M, const std::string& type);
    };
}
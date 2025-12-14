#pragma once
#include <string>

namespace ensiie
{   /**
	* @brief Convert a double to a string formatted for Excel (with comma as decimal separator).*/
    std::string toExcelStr(double value);

    class Interface
    {
    public:
        /**
         * @brief Generate a CSV file with data for Excel charts (Price vs S, Delta vs S).
         * * @param filename Output file name (e.g. "results.csv").
         * @param t Initial time.
		 * @param T Maturity time.
		 * @param S0 Initial (spot) price.
		 * @param r Risk-free interest rate.
		 * @param sigma Underlying asset's volatility.
		 * @param N Number of Monte Carlo Simulations.
		 * @param dS Price grid step.
		 * @param M Number of discrete price nodes.
		 * @param optionStr Option type as string (\"call\" or \"put\", any casing).
         */
        static void exportGraphsData(
            const std::string& filename,  //File name
            double t, double T, double S0, double r, double sigma,
            int N, double dS, int M, const std::string& type);
    };
}
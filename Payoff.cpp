#include "Payoff.h"
#include <algorithm> 
#include <cmath>


namespace ensiie
{
    LookbackOption::LookbackOption(double t, double T, double S0, double r, double sigma,
        int N, double dS, int M, const std::string& optionType , unsigned long seed)
        : Pricing(t, T, S0, r, sigma, N, dS, M, optionType, seed)
    {
        // Constructor passes parameters to Pricing
        
    }

    double LookbackOption::payoff(const std::vector<double>& path) const
    {
        // The path vector contains the price evolution: S(t0), S(t1), ..., S(T).
        
        const double S_T = path.back();  //To Get the last price S(T)

        if (get_option_type() == OptionType::Call)
        {
           
            // Find the minimum element in the entire path
            const double S_min = *std::min_element(path.begin(), path.end());

            // Return payoff for call
            return std::max(0.0, S_T - S_min);
        }
        else 
        {

            // Find the maximum element in the entire path
            const double S_max = *std::max_element(path.begin(), path.end());

            // Return payoff for put
            return std::max(0.0, S_max - S_T);
        }
    }
}
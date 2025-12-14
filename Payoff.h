#pragma once

#include "pricing.h"
#include <vector>
#include <string>

namespace ensiie
{
	/**
	 
	 * @brief Implementation of the payoff for call and Put Lookback options. 
	 * 
	 * Implements the payoff() method that was abstract in Pricing
	 * 
	 * This class inherits from Pricing and implements the specific payoff
	 * 
	 * Payoff formulas:
     * - Call: max(0, S_T - S_min)
     * - Put:  max(0, S_max - S_T)
	 
	 */
	
	
	class LookbackOption : public Pricing
	{
	public:
		LookbackOption(double t, double T, double S0, double r, double sigma,
			int N, double dS, int M, const std::string& optionType, unsigned long seed = 0);


		~LookbackOption() = default;

		/**@brief Computes the payoff for a specific path.
		
		@param Path Vector containing the simulated price trajectory.
		@return The payoff value for this path.
		
		*/
		
		double payoff(const std::vector<double>& path) const override;

	};
} 
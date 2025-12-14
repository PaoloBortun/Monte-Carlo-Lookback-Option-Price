#include "Greeks.h"
#include <cmath>
#include <random>
#include <algorithm>

namespace ensiie
{	
	GreeksResult Greeks::computeAll(
		double t, double T, double S0, double r, double sigma,
		int N, double dS, int M, const std::string& type)
	{
		GreeksResult res;
		
		// Generate the random seed for CRN
		std::random_device rd;
		unsigned long seed = rd();

	

		//PRICE WITHOUT ANY SHOCK
		LookbackOption baseOpt(t, T, S0, r, sigma, N, dS, M, type, seed);
		res.price = baseOpt.price();

		//DELTA COMPUTATION
		double eps_delta = S0 * std::pow(N, -0.5);
		if (eps_delta < 1e-4) eps_delta = 1e-4;

		
		LookbackOption deltaOpt(t, T, S0 + eps_delta, r, sigma, N, dS, M, type, seed);
		double P_delta_up = deltaOpt.price();

		res.delta = (P_delta_up - res.price) / eps_delta; 

		//GAMMA COMPUTATION

		double eps_gamma = S0 * std::pow(N, -0.25);
		if (eps_gamma < 1e-4) eps_gamma = 1e-4;

		
		LookbackOption gammaUp(t, T, S0 + eps_gamma, r, sigma, N, dS, M, type, seed);
		LookbackOption gammaDown(t, T, S0 - eps_gamma, r, sigma, N, dS, M, type, seed);
		double P_gamma_up = gammaUp.price();
		double P_gamma_down = gammaDown.price();

		res.gamma = (P_gamma_up - 2 * res.price + P_gamma_down) / (eps_gamma * eps_gamma);

		//VEGA COMPUTATION 
		double eps_vega = 0.01;
		LookbackOption vegaUp(t, T, S0, r, sigma + eps_vega, N, dS, M, type, seed);
		double P_vega_up = vegaUp.price();

		res.vega = (P_vega_up - res.price) / eps_vega;


		//THETA COMPUTATION

		double eps_theta = 1.0 / 365.0;
		if (t + eps_theta >= T) eps_theta = (T - t) * 0.5; 

		LookbackOption thetaOpt(t + eps_theta, T, S0, r, sigma, N, dS, M, type, seed);
		double P_theta_up = thetaOpt.price();

		res.theta = (P_theta_up - res.price) / eps_theta;

		//RHO COMPUTATION 
		double eps_rho = 0.0001;
		LookbackOption rhoOpt(t, T, S0, r + eps_rho, sigma, N, dS, M, type, seed);
		double P_rho_up = rhoOpt.price();
		res.rho = (P_rho_up - res.price) / eps_rho;

		return res;
	}

	GreeksResult Greeks::computePriceAndDelta(
		double t, double T, double S0, double r, double sigma,
		int N, double dS, int M, const std::string& type)
	{
		GreeksResult res = { 0.0 }; 
		

		std::random_device rd;
		unsigned long seed = rd();

		//PRICE COMPUTATION
		LookbackOption baseOpt(t, T, S0, r, sigma, N, dS, M, type, seed);
		res.price = baseOpt.price();

		//DELTA COMPUTATION
		double eps_delta = S0 * std::pow(N, -0.5);
		if (eps_delta < 1e-4) eps_delta = 1e-4;
		
		LookbackOption deltaOpt(t, T, S0 + eps_delta, r, sigma, N, dS, M, type, seed);
		double P_delta_up = deltaOpt.price();
		
		res.delta = (P_delta_up - res.price) / eps_delta;

		return res;
	}
}
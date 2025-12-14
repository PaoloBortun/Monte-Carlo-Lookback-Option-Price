#include "Interface.h"
#include "Greeks.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm> 
#include <iomanip>   
#include <sstream>   

namespace ensiie
{
    // To convert double to string with comma
    std::string toExcelStr(double value)
    {
        std::stringstream ss;
        // We set it to 6 decimal
        ss << std::fixed << std::setprecision(6) << value;
        std::string s = ss.str();

        // Replaces the point with the comma
        std::replace(s.begin(), s.end(), '.', ',');
        return s;
    }

    void Interface::exportGraphsData(
        const std::string& filename,
        double t, double T, double S0, double r, double sigma,
        int N, double dS, int M, const std::string& type)
    {
        std::cout << "[Interface] Starting data generation for Excel..." << std::endl;

        std::ofstream file(filename); //If the file already exists, it will be overwritten
        if (!file.is_open())
        {
            std::cerr << "ERROR: Unable to create file, the file excel is open, you have to close it. " << filename << std::endl;
            return;
        }

		// To name columns in Excel
        file << "Spot;Price;Delta\n";

        // Let's define the range for the axis X (Price of the underlying asset)
        double Smin = S0 - (M * dS / 2.0);
        if (Smin < 0.0) Smin = 0.0;

        // We iterate to create the points of the graph
        for (int i = 0; i <= M; ++i)
        {
            double currentS = Smin + i * dS;

            if (currentS < 1e-4) currentS = 1e-4;

            
            GreeksResult res = Greeks::computePriceAndDelta(t, T, currentS, r, sigma, N, dS, M, type);

            // We write the line into the CSV using the comma helper function
            file << toExcelStr(currentS) << ";"
                << toExcelStr(res.price) << ";"
                << toExcelStr(res.delta) << "\n";
                
        }

        file.close();
        std::cout << "[Interface] Data saved successfully in '" << filename << "'" << std::endl;
    }
}   
#include <iostream>
#include <iomanip>  
#include <fstream>
#include <cstdlib>
#include <string>
#include <vector>
#include "Greeks.h" 
#include "Interface.h" 

int main(int argc, char* argv[])
{
    try
    {
        if (argc < 10) {
            
            std::cerr << "You have to put 9 variable, you forgot something" << std::endl;
            
            return -1;
        }

        double t = std::stod(argv[1]);
        double T = std::stod(argv[2]);
        double S0 = std::stod(argv[3]);
        double r = std::stod(argv[4]);
        double sigma = std::stod(argv[5]);
        int N = std::stoi(argv[6]);
        double dS = std::stod(argv[7]);
        int M = std::stoi(argv[8]);
        std::string type = argv[9];


        ensiie::GreeksResult res = ensiie::Greeks::computeAll(t, T, S0, r, sigma, N, dS, M, type);

        std::ofstream outFile("result.csv");
        if (outFile.is_open()) {
            outFile << ensiie::toExcelStr(res.price) << ";"
                << ensiie::toExcelStr(res.delta) << ";"
                << ensiie::toExcelStr(res.gamma) << ";"
                << ensiie::toExcelStr(res.vega) << ";"
                << ensiie::toExcelStr(res.theta) << ";"
                << ensiie::toExcelStr(res.rho);
            outFile.close();
        }
        else {
            std::cerr << "You have to close the file results.csv before to proceed" << std::endl;
            return 1;
        }
        

     
		ensiie::Interface::exportGraphsData("graphs.csv", t, T, S0, r, sigma, N, dS, M, type); 
    }
    catch (const std::exception& e)
    {
        
        std::cerr << "ERROR: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
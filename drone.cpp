// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include <iomanip>
#include "OPTTSP.hpp"
#include "Options.hpp"

int main(int argc, char* argv[])
{
    std::ios_base::sync_with_stdio(false);
    std::cout << std::setprecision(2);
    std::cout << std::fixed;
    
    Options options;
    getOptions(argc, argv, options);
    
    if (options.mode == Mode::MST)
    {
        MSTGraph mst;
        mst.calcMST();
        mst.outputMST();
    }
    else if (options.mode == Mode::FASTTSP)
    {
        FASTTSPArb tsp;
        tsp.calcTSP();
        tsp.outputTSP();
    }
    else if (options.mode == Mode::OPTTSP)
    {
        OPTTSP tsp;
        tsp.calcTSP();
        tsp.outputTSP();
    }
}
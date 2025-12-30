// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0

#include <iostream>
#include <fstream>
#include <getopt.h>

enum class Mode {
    MST, FASTTSP, OPTTSP
}; // Mode{}

struct Options {
    Mode mode;
};  // Options{}

void printHelp()
{
    std::cout << "poo poo";
}

void getOptions(int argc, char **argv, Options &options) {
    // These are used with getopt_long()
    opterr = static_cast<int>(false);  // Let us handle all error output for command line options
    int choice = 0;
    int index = 0;

    // NOLINTBEGIN: getopt predates C++ style, this usage is from `man getopt`
    option longOptions[] = {
  // Insert two lines for the "mode" ('m') and the "help" ('h') options.
        {"help", no_argument, nullptr, 'h'},
        {"mode", required_argument, nullptr, 'm'},
        {nullptr, 0, nullptr, '\0'},
    };  // longOptions[]
    // NOLINTEND

    // Fill in the double quotes, to match the mode and help options.
    while ((choice = getopt_long(argc, argv, "hm:", static_cast<option *>(longOptions), &index)) != -1) {
        switch (choice) {
        case 'h':
            printHelp();
            exit(0);
        case 'm': {
            std::string arg = {optarg};
            if (arg == "MST") options.mode = Mode::MST;
            else if (arg == "FASTTSP") options.mode = Mode::FASTTSP;
            else if (arg == "OPTTSP") options.mode = Mode::OPTTSP;
            else {}// TODO: Error handling stuff
            break;
        }
        default:
            std::cerr << "Unknown command line option" << std::flush;
            exit(1);
        }  // switch ..choice
    }  // while

}  // getOptions()

/* void optionCheck(Options &options)
{
    return;
} */
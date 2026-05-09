#include <iostream>

#include "FileTape.hpp"
#include "TapeConfig.hpp"
#include "TapeSorter.hpp"

int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cout << "Usage: TapeSorter <input_file> <output_file> [config_file]" << std::endl;
        return 1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = argv[2];
    std::string configPath = (argc > 3) ? argv[3] : "config.txt";


    try {
        TapeConfig cfg = TapeConfig::Load(configPath);

        FileTape inputTape(inputPath, cfg, false);
        FileTape outputTape(outputPath, cfg, true);

        const size_t M = 1024 * 1024;

        std::cout << "Sorting started...\n";
        std::cout << "Input: " << inputPath << '\n';
        std::cout << "Output: " << outputPath << '\n';
        std::cout << "Memory Limit: " << M << " bytes" << std::endl;

        TapeSorter::Sort(inputTape, outputTape, M, cfg);

        std::cout << "Sorting finished" << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "ERROR: " << e.what() << std::endl;
    }
}

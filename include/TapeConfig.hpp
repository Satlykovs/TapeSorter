#pragma once
#include <fstream>
#include <sstream>
#include <string>

struct TapeConfig {
    int readDelayMs = 0;
    int writeDelayMs = 0;
    int rewindDelayMs = 0;
    int moveDelayMs = 0;

    static TapeConfig Load(const std::string &filename) {
        TapeConfig cfg;

        std::fstream file(filename);

        if (!file.is_open()) return cfg;

        std::string line;

        while (std::getline(file, line)) {
            std::istringstream iss(line);

            std::string key;
            int value;

            if (iss >> key >> value) {
                if (key == "read") cfg.readDelayMs = value;
                else if (key == "write") cfg.writeDelayMs = value;
                else if (key == "rewind") cfg.rewindDelayMs = value;
                else if (key == "move") cfg.moveDelayMs = value;
            }
        }
        return cfg;
    }
};

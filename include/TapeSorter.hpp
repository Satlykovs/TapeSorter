#include <filesystem>

#include "ITape.hpp"
#include "TapeConfig.hpp"

class TapeSorter {
public:
    static void Sort(ITape &input, ITape &output, size_t memoryLimitBytes, const TapeConfig &cfg);
};

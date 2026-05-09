#pragma once
#include <gtest/gtest.h>
#include <filesystem>
#include <vector>
#include <chrono>
#include "FileTape.hpp"

namespace fs = std::filesystem;

class TapeTest : public ::testing::Test {
protected:
    const std::string inPath = "test_input.bin";
    const std::string outPath = "test_output.bin";
    TapeConfig cfg;

    void SetUp() override {
        CleanFiles();
        if (!fs::exists("tmp")) fs::create_directory("tmp");
    }

    void TearDown() override {
        CleanFiles();
    }

    void CleanFiles() {
        if (fs::exists(inPath)) fs::remove(inPath);
        if (fs::exists(outPath)) fs::remove(outPath);
        if (fs::exists("tmp")) fs::remove_all("tmp");
    }

    void FillTape(const std::string &path, const std::vector<int32_t> &data) {
        FileTape tape(path, cfg, true);
        for (int32_t val: data) {
            tape.Write(val);
            tape.MoveNext();
        }
    }

    std::vector<int32_t> ReadTape(const std::string &path) {
        FileTape tape(path, cfg);
        tape.Rewind();
        std::vector<int32_t> result;
        while (!tape.IsEnd()) {
            result.push_back(tape.Read());
            tape.MoveNext();
        }
        return result;
    }
};

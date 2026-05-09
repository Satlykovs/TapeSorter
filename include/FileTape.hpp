#pragma once
#include "ITape.hpp"
#include "TapeConfig.hpp"
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

class FileTape : public ITape {
public:
    FileTape(const fs::path &path, TapeConfig cfg, bool createIfNotExists = false);
    ~FileTape() override;

    void Write(int32_t value) override;

    int32_t Read() override;

    void MovePrev() override;

    void MoveNext() override;

    void Rewind() override;

    bool IsEnd() const override;
    bool IsBegin() const override;

private:

    std::fstream file_;
    fs::path path_;
    TapeConfig config_;
    size_t curPos_ = 0;
    size_t totalElements_ = 0;

    void ApplyDelay(int ms);
    void UpdateFileSize();
};

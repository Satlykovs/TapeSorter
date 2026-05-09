#include "FileTape.hpp"

#include <filesystem>
#include <thread>
#include <chrono>


FileTape::FileTape(const fs::path &path, TapeConfig cfg, bool createIfNotExists) : path_(path), config_(cfg) {
    const auto flags = std::ios::binary | std::ios::in | std::ios::out;


    if (!fs::exists(path) && createIfNotExists) {
        std::ofstream tmp(path, std::ios::binary);
    }

    file_.open(path, flags);

    if (!file_.is_open()) {
        throw std::runtime_error("Could not open tape file: " + path.string());
    }

    UpdateFileSize();
}

FileTape::~FileTape() {
    if (file_.is_open()) {
        file_.flush();
        file_.close();
    }
}


void FileTape::ApplyDelay(int ms) {
    if (ms > 0) std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void FileTape::UpdateFileSize() {
    auto curPosOld = file_.tellg();
    file_.seekg(0, std::ios::end);
    totalElements_ = static_cast<size_t>(file_.tellg() / sizeof(int32_t));
    file_.seekg(curPosOld);
}

int32_t FileTape::Read() {
    if (IsEnd()) throw std::runtime_error("Trying to read at the tape end");

    ApplyDelay(config_.readDelayMs);

    int32_t value;
    file_.seekg(curPos_ * sizeof(int32_t));
    file_.read(reinterpret_cast<char *>(&value), sizeof(int32_t));
    return value;
}

void FileTape::Write(int32_t value) {
    ApplyDelay(config_.writeDelayMs);

    file_.seekp(curPos_ * sizeof(int32_t));
    file_.write(reinterpret_cast<const char *>(&value), sizeof(int32_t));

    if (curPos_ >= totalElements_) totalElements_ = curPos_ + 1;
}

void FileTape::MoveNext() {
    ApplyDelay(config_.moveDelayMs);
    curPos_++;
}

void FileTape::MovePrev() {
    if (curPos_ > 0) {
        ApplyDelay(config_.moveDelayMs);
        curPos_--;
    }
}

void FileTape::Rewind() {
    ApplyDelay(config_.rewindDelayMs);
    file_.flush();
    curPos_ = 0;
    file_.seekg(0, std::ios::beg);
    file_.seekp(0, std::ios::beg);
}

bool FileTape::IsEnd() const {
    return curPos_ >= totalElements_;
}

bool FileTape::IsBegin() const {
    return curPos_ == 0;
}

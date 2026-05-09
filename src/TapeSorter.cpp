#include "TapeSorter.hpp"

#include <algorithm>
#include <filesystem>
#include <queue>
#include <vector>

#include "FileTape.hpp"
#include "ITape.hpp"
#include "TapeConfig.hpp"

namespace fs = std::filesystem;


struct Node {
    int32_t value;
    size_t tapeIndex;

    bool operator>(const Node &other) const { return value > other.value; }
};


void MergeTapesTo(const std::vector<fs::path> &sources, ITape &dst, const TapeConfig &cfg) {
    std::priority_queue<Node, std::vector<Node>, std::greater<> > heap;
    std::vector<std::unique_ptr<FileTape> > batchTapes;

    for (size_t i = 0; i < sources.size(); i++) {
        auto t = std::make_unique<FileTape>(sources[i], cfg);
        t->Rewind();
        if (!t->IsEnd()) {
            heap.push({t->Read(), i});
        }
        batchTapes.push_back(std::move(t));
    }

    dst.Rewind();
    while (!heap.empty()) {
        auto [value, tapeIndex] = heap.top();
        heap.pop();

        dst.Write(value);
        dst.MoveNext();

        auto &src = batchTapes[tapeIndex];
        src->MoveNext();
        if (!src->IsEnd()) {
            heap.push({src->Read(), tapeIndex});
        }
    }
}


void TapeSorter::Sort(ITape &input, ITape &output, size_t memoryLimitBytes, const TapeConfig &cfg) {
    size_t maxElems = memoryLimitBytes / sizeof(int32_t);
    if (maxElems < 2) maxElems = 2;

    fs::create_directory("tmp");

    std::vector<std::vector<fs::path> > tapesByLevel;
    const size_t K = 4;
    int chunkIdx = 0;

    input.Rewind();

    while (!input.IsEnd()) {
        std::vector<int32_t> buffer;
        buffer.reserve(maxElems);

        for (int i = 0; i < maxElems && !input.IsEnd(); i++) {
            buffer.push_back(input.Read());
            input.MoveNext();
        }

        if (buffer.empty()) break;

        std::ranges::sort(buffer);


        fs::path chunkPath = fs::path("tmp") / ("chunk_" + std::to_string(chunkIdx++) + ".bin");

        {
            FileTape tempTape(chunkPath, cfg, true);
            for (int32_t v: buffer) {
                tempTape.Write(v);
                tempTape.MoveNext();
            }
        }


        if (tapesByLevel.empty()) tapesByLevel.emplace_back();

        tapesByLevel[0].push_back(chunkPath);

        for (size_t lvl = 0; lvl < tapesByLevel.size(); lvl++) {
            if (tapesByLevel[lvl].size() >= K) {
                if (lvl + 1 == tapesByLevel.size()) {
                    tapesByLevel.emplace_back();
                }

                fs::path nextLevelPath =
                        fs::path("tmp") / ("lvl_" + std::to_string(lvl + 1) + "_" + std::to_string(chunkIdx) + ".bin");

                {
                    FileTape nextLevelTape(nextLevelPath, cfg, true);
                    MergeTapesTo(tapesByLevel[lvl], nextLevelTape, cfg);
                }

                for (const auto &p: tapesByLevel[lvl]) fs::remove(p);
                tapesByLevel[lvl].clear();


                tapesByLevel[lvl + 1].push_back(nextLevelPath);
            } else { break; }
        }
    }

    std::vector<fs::path> remaining;

    for (const auto &level: tapesByLevel) {
        for (const auto &p: level) {
            remaining.push_back(p);
        }
    }

    if (remaining.empty()) return;

    MergeTapesTo(remaining, output, cfg);


    output.Rewind();

    for (const auto &p: remaining) { fs::remove(p); }
}

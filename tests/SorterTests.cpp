#include "TestBase.hpp"
#include "TapeSorter.hpp"
#include <algorithm>
#include <random>


TEST_F(TapeTest, EmptyTape) {
    FillTape(inPath, {});
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);
    TapeSorter::Sort(in, out, 1024, cfg);
    EXPECT_TRUE(ReadTape(outPath).empty());
}


TEST_F(TapeTest, SingleElement) {
    FillTape(inPath, {42});
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);
    TapeSorter::Sort(in, out, 1024, cfg);
    EXPECT_EQ(ReadTape(outPath), std::vector{42});
}

TEST_F(TapeTest, SortSmallData) {
    std::vector data = {5, 3, 8, 1, 9, -10, 0};
    FillTape(inPath, data);
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);

    TapeSorter::Sort(in, out, 1024, cfg);

    std::vector<int32_t> expected = data;
    std::ranges::sort(expected);
    EXPECT_EQ(ReadTape(outPath), expected);
}


TEST_F(TapeTest, MinimalMemoryTorture) {
    std::vector data = {10, 1, 9, 2, 8, 3, 7, 4, 6, 5};
    FillTape(inPath, data);
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);

    TapeSorter::Sort(in, out, 8, cfg);

    std::vector expected = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    EXPECT_EQ(ReadTape(outPath), expected);
}

TEST_F(TapeTest, DuplicatesAndLimits) {
    int32_t min = -2147483648;
    int32_t max = 2147483647;
    std::vector data = {max, min, 0, max, min, 42, -42};
    FillTape(inPath, data);
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);

    TapeSorter::Sort(in, out, 12, cfg);

    std::vector<int32_t> expected = data;
    std::ranges::sort(expected);
    EXPECT_EQ(ReadTape(outPath), expected);
}

TEST_F(TapeTest, LargeStressTest) {
    const int N = 200000;
    std::vector<int32_t> data(N);

    std::mt19937 gen(42);
    std::uniform_int_distribution dist(-1000000, 1000000);
    for (int i = 0; i < N; ++i) data[i] = dist(gen);

    FillTape(inPath, data);
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);

    TapeSorter::Sort(in, out, 2048, cfg);

    std::vector<int32_t> result = ReadTape(outPath);
    std::ranges::sort(data);

    ASSERT_EQ(result.size(), data.size());
    EXPECT_EQ(result, data);
}

TEST_F(TapeTest, ReverseOrderWorstCase) {
    std::vector<int32_t> data;
    for (int i = 500; i > 0; --i) data.push_back(i);

    FillTape(inPath, data);
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);

    TapeSorter::Sort(in, out, 64, cfg);

    std::vector<int32_t> expected = data;
    std::ranges::reverse(expected);
    EXPECT_EQ(ReadTape(outPath), expected);
}


TEST_F(TapeTest, FileDescriptorLimitIsOk) {
    const int N = 4000;

    std::vector<int32_t> data(N);
    std::mt19937 gen(42);
    std::uniform_int_distribution dist(1, 10000);
    for (int i = 0; i < N; ++i) data[i] = dist(gen);

    FillTape(inPath, data);
    FileTape in(inPath, cfg);
    FileTape out(outPath, cfg, true);

    const size_t smallMemoryLimit = 40;

    EXPECT_NO_THROW(TapeSorter::Sort(in, out, smallMemoryLimit, cfg));


    std::ranges::sort(data);
    EXPECT_EQ(ReadTape(outPath), data);
}

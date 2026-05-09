#include "TestBase.hpp"

TEST_F(TapeTest, BasicReadWrite) {
    FileTape tape(inPath, cfg, true);
    tape.Write(42);
    EXPECT_EQ(tape.Read(), 42);
    tape.Write(std::numeric_limits<int32_t>::min());
    EXPECT_EQ(tape.Read(), std::numeric_limits<int32_t>::min());
}

TEST_F(TapeTest, MovementAndRewind) {
    FillTape(inPath, {1, 2, 3});
    FileTape tape(inPath, cfg);
    tape.MoveNext();
    EXPECT_EQ(tape.Read(), 2);
    tape.Rewind();
    EXPECT_EQ(tape.Read(), 1);
}

TEST_F(TapeTest, MovePrevAtBegin) {
    FillTape(inPath, {10, 20});
    FileTape tape(inPath, cfg);
    tape.MovePrev();
    EXPECT_EQ(tape.Read(), 10);
    EXPECT_TRUE(tape.IsBegin());
}

TEST_F(TapeTest, ConfigParserLoad) {
    fs::path testCfgPath("tmp/test_config.txt");
    std::ofstream configFile(testCfgPath);

    configFile << "read 15\n";
    configFile << "write 25\n";
    configFile << "move 35\n";
    configFile << "rewind 45\n";
    configFile.close();


    TapeConfig loadedCfg = TapeConfig::Load(testCfgPath.string());

    EXPECT_EQ(loadedCfg.readDelayMs, 15);
    EXPECT_EQ(loadedCfg.writeDelayMs, 25);
    EXPECT_EQ(loadedCfg.moveDelayMs, 35);
    EXPECT_EQ(loadedCfg.rewindDelayMs, 45);
}

TEST_F(TapeTest, DelayEmulation) {
    TapeConfig slowCfg;
    slowCfg.readDelayMs = 10;
    slowCfg.writeDelayMs = 20;
    slowCfg.moveDelayMs = 30;
    slowCfg.rewindDelayMs = 40;

    FileTape tape(inPath, slowCfg, true);

    auto measureTime = [](auto action) {
        const auto start = std::chrono::steady_clock::now();
        action();
        const auto end = std::chrono::steady_clock::now();
        return std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    };

    EXPECT_GE(measureTime([&]() { tape.Write(10); }), 15);

    EXPECT_GE(measureTime([&]() { tape.MoveNext(); }), 25);

    EXPECT_GE(measureTime([&]() { tape.MovePrev(); }), 25);

    EXPECT_GE(measureTime([&]() { tape.Read(); }), 5);

    EXPECT_GE(measureTime([&]() { tape.Rewind(); }), 35);
}

TEST_F(TapeTest, OverwriteInMiddle) {
    FillTape(inPath, {1, 2, 3});
    FileTape tape(inPath, cfg);
    tape.MoveNext();
    tape.Write(99);
    tape.Rewind();
    EXPECT_EQ(ReadTape(inPath), std::vector({1, 99, 3}));
}

TEST_F(TapeTest, Boundaries) {
    FillTape(inPath, {10});
    FileTape tape(inPath, cfg);
    EXPECT_FALSE(tape.IsEnd());
    tape.MoveNext();
    EXPECT_TRUE(tape.IsEnd());
    EXPECT_THROW(tape.Read(), std::runtime_error);
}

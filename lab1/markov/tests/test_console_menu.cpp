#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "ConsoleMenu.h"

namespace {

struct StreamRedirect {
    std::streambuf* oldIn;
    std::streambuf* oldOut;
    std::istringstream in;
    std::ostringstream out;

    explicit StreamRedirect(const std::string& input)
        : oldIn(std::cin.rdbuf(in.rdbuf())),
          oldOut(std::cout.rdbuf(out.rdbuf())),
          in(input) {}

    ~StreamRedirect() {
        std::cin.rdbuf(oldIn);
        std::cout.rdbuf(oldOut);
    }
};

} // namespace

TEST(MarkovConsoleMenuTest, InteractiveWorkflowAndFileIO) {
    const std::string tmpFile = "tmp_markov_menu_test.txt";
    const std::string input =
        "3 ab\n"
        "4\n"
        "a -> b\n"
        "6\n"
        "7 aba\n"
        "8\n"
        "9\n"
        "2 " + tmpFile + "\n"
        "1 " + tmpFile + "\n"
        "10\n"
        "5 0\n"
        "5 99\n"
        "bad_input\n"
        "99\n"
        "11\n";

    StreamRedirect io(input);
    ConsoleMenu menu;
    menu.setLogMode(true);
    EXPECT_TRUE(menu.isLogMode());

    menu.runInteractive();

    EXPECT_EQ(menu.getAlgorithm().getTape(), "bbb");
    EXPECT_FALSE(menu.loadFromFile("nonexistent_markov_file_12345.txt"));
    std::remove(tmpFile.c_str());
}

TEST(MarkovConsoleMenuTest, RunWithLogFromLoadedAlgorithm) {
    MarkovAlgorithm alg;
    Alphabet alpha;
    alpha.add('0');
    alpha.add('1');
    alg.setAlphabet(alpha);
    alg.addRule(Rule("0", "1", false));
    alg.setTape("00");

    StreamRedirect io("");
    ConsoleMenu menu;
    menu.setAlgorithm(alg);
    menu.setLogMode(true);
    menu.runWithLog();

    EXPECT_EQ(menu.getAlgorithm().getTape(), "11");
    EXPECT_NE(io.out.str().find("Результат:"), std::string::npos);
}

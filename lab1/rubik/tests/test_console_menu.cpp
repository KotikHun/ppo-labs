#include <gtest/gtest.h>
#include <cstdio>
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

TEST(RubikConsoleMenuTest, InteractiveMenuCommandsAndFileIO) {
    const std::string tmpFile = "tmp_rubik_menu_test.txt";
    const std::string input =
        "1\n"
        "7\n"
        "5 4 1\n"
        "7\n"
        "4 " + tmpFile + "\n"
        "2\n"
        "3 " + tmpFile + "\n"
        "6\n"
        "5 99\n"
        "3 nonexistent_rubik_12345.txt\n"
        "bad_input\n"
        "99\n"
        "8\n";

    StreamRedirect io(input);
    ConsoleMenu menu;
    menu.setCube(Cube());
    menu.runInteractive();

    EXPECT_FALSE(menu.getCube().isSolved());
    std::string outStr = io.out.str();
    EXPECT_NE(outStr.find("Кубик собран!"), std::string::npos);
    EXPECT_NE(outStr.find("Кубик не собран."), std::string::npos);
    std::remove(tmpFile.c_str());
}

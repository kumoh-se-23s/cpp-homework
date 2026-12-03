#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "App.h"

namespace {
    class StdStreamRedirect {
    public:
        explicit StdStreamRedirect(const std::string &stdinContent)
            : input_(stdinContent),
              oldCinBuf_(std::cin.rdbuf(input_.rdbuf())),
              oldCoutBuf_(std::cout.rdbuf(output_.rdbuf())) {
            std::cin.clear();
        }

        ~StdStreamRedirect() {
            std::cin.rdbuf(oldCinBuf_);
            std::cout.rdbuf(oldCoutBuf_);
            std::cin.clear();
        }

        std::string stdoutStr() const { return output_.str(); }

    private:
        std::istringstream input_;
        std::ostringstream output_;
        std::streambuf *oldCinBuf_;
        std::streambuf *oldCoutBuf_;
    };

    class TempInputFile {
    public:
        TempInputFile(const std::string &filename, const std::string &content)
            : path_(filename) {
            std::remove(path_.c_str());
            std::ofstream out(path_);
            out << content;
        }

        ~TempInputFile() {
            std::remove(path_.c_str());
        }

        const std::string &path() const { return path_; }

    private:
        std::string path_;
    };

    const char *SAMPLE_INPUT_TXT =
        "ShortTermEdu S00004 Adam CAD MECA 010-3738-5465\n"
        "EmployeeEdu E00002 Alex ZigTop PM CMS 010-7895-6587\n"
        "EmployeeEdu E00001 Ben Hexagon Staff SuperCom 010-1234-5678\n"
        "Gifted 230602 Cathy HyunggokMid Info 010-9999-8888 Jeny 010-9898-8888\n"
        "LifeLong Y240134 Daniel Yoga 160000 010-9876-4545\n"
        "LifeLong 23144 Henry Golf 400000 010-1212-3434\n"
        "ShortTermEdu S00001 Jack Info CS 010-4567-9876\n"
        "Gifted 220107 Jimin HaemaruEle MathEle 010-4535-7544 Diana 010-9865-7544\n"
        "Gifted J240209 Kathy BonggokEle ScienceEle 010-9876-5432 Monica 010-7546-5431\n";
} // namespace

TEST(AppTest, LoadFileAndRunCommandRouting) {
    TempInputFile file("_asan_gtest_app_routing.txt", SAMPLE_INPUT_TXT);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    StdStreamRedirect io("");
    App app(2, argv);

    const std::string initialOut = io.stdoutStr();
    EXPECT_NE(std::string::npos, initialOut.find("--------- AdStudent List ---------"));
    EXPECT_NE(std::string::npos, initialOut.find("[ShortTermEdu] Adam(S00004)"));
    EXPECT_NE(std::string::npos, initialOut.find("[Gifted] Kathy(J240209)"));

    EXPECT_EQ(-1, app.run(MyString("")));
    EXPECT_EQ(-1, app.run(MyString("12")));
    EXPECT_EQ(-1, app.run(MyString("9")));
    EXPECT_EQ(0, app.run(MyString("6")));
}

TEST(AppTest, FullInteractiveSessionInsertSearchModifyDeleteAndSave) {
    TempInputFile file("_asan_gtest_app_session.txt", SAMPLE_INPUT_TXT);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    const std::string commands =
        "1\n"
        "2\n"
        "Info\n"
        "3\n"
        "LifeLong L99001 Zack Dance 300000 010-2222-9999\n"
        "3\n"
        "LifeLong L99001 Dup Dance 300000 010-1111-9999\n"
        "3\n"
        "UnknownType foo bar\n"
        "4\n"
        "L99001\n"
        "Singing 350000 010-2222-8888\n"
        "5\n"
        "23144\n"
        "N\n"
        "5\n"
        "Y240134\n"
        "Y\n"
        "6\n"
        "W\n";

    StdStreamRedirect io(commands);
    App app(2, argv);
    app.start();

    const std::string out = io.stdoutStr();
    EXPECT_NE(std::string::npos, out.find("[Gifted] Cathy(230602)"));
    EXPECT_NE(std::string::npos, out.find("[ShortTermEdu] Jack(S00001)"));
    EXPECT_NE(std::string::npos, out.find("<INSERT> [LifeLong] Zack(L99001) Dance 300000 010-2222-9999"));
    EXPECT_NE(std::string::npos, out.find("<ERROR> The same ID already exists."));
    EXPECT_NE(std::string::npos, out.find("<ERROR> Invalid Input"));
    EXPECT_NE(std::string::npos, out.find("<UPDATE> [LifeLong] Zack(L99001) Singing 350000 010-2222-8888"));
    EXPECT_NE(std::string::npos, out.find("<DELETE> [LifeLong] Daniel(Y240134) Yoga 160000 010-9876-4545"));
    EXPECT_NE(std::string::npos, out.find("--------- Save changes and Exit ---------"));

    // 저장된 파일 내용 검증 (다시 로드 가능한 파일 포맷 기준)
    std::ifstream saved(file.path());
    std::stringstream buffer;
    buffer << saved.rdbuf();
    const std::string savedContent = buffer.str();

    EXPECT_NE(std::string::npos, savedContent.find("LifeLong L99001 Zack Singing 350000 010-2222-8888"));
    EXPECT_NE(std::string::npos, savedContent.find("LifeLong 23144 Henry Golf 400000 010-1212-3434"));
    EXPECT_EQ(std::string::npos, savedContent.find("Y240134"));
}

TEST(AppTest, ExitWithoutSavingLeavesFileUnchanged) {
    const std::string original = "LifeLong 23144 Henry Golf 400000 010-1212-3434\n";
    TempInputFile file("_asan_gtest_app_nosave.txt", original);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    const std::string commands =
        "5\n"
        "23144\n"
        "Y\n"
        "6\n"
        "C\n";

    StdStreamRedirect io(commands);
    App app(2, argv);
    app.start();

    EXPECT_NE(std::string::npos, io.stdoutStr().find("--------- Exit without Saving ---------"));

    std::ifstream afterFile(file.path());
    std::stringstream buffer;
    buffer << afterFile.rdbuf();
    EXPECT_EQ(original, buffer.str());
}

TEST(AppTest, DefaultConstructorAndInvalidKeyErrors) {
    const std::string commands =
        "4\n"
        "NON_EXISTENT_ID\n"
        "5\n"
        "NON_EXISTENT_ID\n"
        "6\n"
        "C\n";

    StdStreamRedirect io(commands);
    App defaultApp;
    defaultApp.start();

    const std::string out = io.stdoutStr();
    EXPECT_NE(std::string::npos, out.find("<ERROR> ID or Phone Number is invalid"));
}

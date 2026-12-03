#include <gtest/gtest.h>

#include <sys/wait.h>
#include <unistd.h>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "ManageStudentApp.h"

namespace {
    const char *FILE_NAME = "TestCase1";

    const std::string MENU = "\n[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit : ";

    const char *SPEC_FILE_BEFORE =
        "ShortTermEdu S00004 Adam CAD MECA 010-3738-5465\n"
        "EmployeeEdu E00002 Alex ZigTop PM CMS 010-7895-6587\n"
        "EmployeeEdu E00001 Ben Hexagon Staff SuperCom 010-1234-5678\n"
        "Gifted 230602 Cathy HyunggokMid Info 010-9999-8888 Jeny 010-9898-8888\n"
        "LifeLong Y240134 Daniel Yoga 160000 010-9876-4545\n"
        "LifeLong 23144 Henry Golf 400000 010-1212-3434\n"
        "ShortTermEdu S00001 Jack Info CS 010-4567-9876\n"
        "Gifted 220107 Jimin HaemaruEle MathEle 010-4535-7544 Diana 010-9865-7544\n"
        "Gifted J240209 Kathy BonggokEle ScienceEle 010-9876-5432 Monica 010-7546-5431\n";

    const std::string SPEC_LIST_BEFORE =
        "--------- AdStudent List ---------\n"
        "[ShortTermEdu] Adam(S00004) CAD MECA 010-3738-5465\n"
        "[EmployeeEdu] Alex(E00002) ZigTop PM CMS 010-7895-6587\n"
        "[EmployeeEdu] Ben(E00001) Hexagon Staff SuperCom 010-1234-5678\n"
        "[Gifted] Cathy(230602) HyunggokMid Info 010-9999-8888 Jeny(010-9898-8888)\n"
        "[LifeLong] Daniel(Y240134) Yoga 160000 010-9876-4545\n"
        "[LifeLong] Henry(23144) Golf 400000 010-1212-3434\n"
        "[ShortTermEdu] Jack(S00001) Info CS 010-4567-9876\n"
        "[Gifted] Jimin(220107) HaemaruEle MathEle 010-4535-7544 Diana(010-9865-7544)\n"
        "[Gifted] Kathy(J240209) BonggokEle ScienceEle 010-9876-5432 Monica(010-7546-5431)\n";

    const std::string SPEC_LIST_AFTER =
        "[ShortTermEdu] Adam(S00004) SuperCom CS 010-3738-5465\n"
        "[EmployeeEdu] Alex(E00002) ZigTop Director CMS 010-7895-6587\n"
        "[EmployeeEdu] Ben(E00001) Hexagon Staff SuperCom 010-1234-5678\n"
        "[Gifted] Cathy(230602) SangjuMid Info 010-9999-8888 Jeny(010-9898-8888)\n"
        "[LifeLong] Daniel(Y240134) Yoga 160000 010-9876-4545\n"
        "[LifeLong] Henry(23144) Yoga 160000 010-1212-3434\n"
        "[Gifted] Jimin(220107) HaemaruEle MathEle 010-4535-7544 Diana(010-9865-7544)\n"
        "[Gifted] Jisu(240614) GumiMid Info 010-2345-6543 Emile(010-7845-6565)\n"
        "[Gifted] Kathy(J240209) BonggokEle ScienceEle 010-9876-5432 Monica(010-7546-5431)\n"
        "[EmployeeEdu] Roxy(E00003) OneTech Senior SuperCom 010-7843-1275\n";

    const std::string SPEC_INPUT =
        "2\n"
        "Info\n"
        "3\n"
        "Gifted 230602 Jisuk SongjungMid Info 010-2345-6543 Emile 010-7845-6565\n"
        "3\n"
        "Gifted 240614 Jisu GumiMid Info 010-2345-6543 Emile 010-7845-6565\n"
        "3\n"
        "EmployeeEdu Roxy OneTech Senior SuperCom 010-7843-1275\n"
        "4\n"
        "010-1212-1234\n"
        "4\n"
        "010-1212-3434\n"
        "Yoga 160000 010-1212-3434\n"
        "4\n"
        "S00004\n"
        "SuperCom CS 010-3738-5465\n"
        "4\n"
        "E00002\n"
        "ZigTop Director CMS 010-7895-6587\n"
        "4\n"
        "010-9999-8888\n"
        "SangjuMid Info 010-9999-8888 Jeny 010-9898-8888\n"
        "5\n"
        "010-1212-1234\n"
        "5\n"
        "S00001\n"
        "Y\n"
        "1\n"
        "6\n";

    const std::string SPEC_TRANSCRIPT =
        SPEC_LIST_BEFORE
        + MENU + "2\n"
        "Input Course : Info\n"
        "[Gifted] Cathy(230602) HyunggokMid Info 010-9999-8888 Jeny(010-9898-8888)\n"
        "[ShortTermEdu] Jack(S00001) Info CS 010-4567-9876\n"
        + MENU + "3\n"
        "Input: Gifted 230602 Jisuk SongjungMid Info 010-2345-6543 Emile 010-7845-6565\n"
        "<ERROR> The same ID already exists.\n"
        + MENU + "3\n"
        "Input: Gifted 240614 Jisu GumiMid Info 010-2345-6543 Emile 010-7845-6565\n"
        "<INSERT> [Gifted] Jisu(240614) GumiMid Info 010-2345-6543 Emile(010-7845-6565)\n"
        + MENU + "3\n"
        "Input: EmployeeEdu Roxy OneTech Senior SuperCom 010-7843-1275\n"
        "<INSERT> [EmployeeEdu] Roxy(E00003) OneTech Senior SuperCom 010-7843-1275\n"
        + MENU + "4\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): 010-1212-1234\n"
        "<ERROR> ID or Phone Number is invalid\n"
        + MENU + "4\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): 010-1212-3434\n"
        "Current: [LifeLong] Henry(23144) Golf 400000 010-1212-3434\n"
        "Input Modified Info with Course Amount Tel\n"
        "Yoga 160000 010-1212-3434\n"
        "<UPDATE> [LifeLong] Henry(23144) Yoga 160000 010-1212-3434\n"
        + MENU + "4\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): S00004\n"
        "Current: [ShortTermEdu] Adam(S00004) CAD MECA 010-3738-5465\n"
        "Input Modified Info with Course Dept Tel\n"
        "SuperCom CS 010-3738-5465\n"
        "<UPDATE> [ShortTermEdu] Adam(S00004) SuperCom CS 010-3738-5465\n"
        + MENU + "4\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): E00002\n"
        "Current: [EmployeeEdu] Alex(E00002) ZigTop PM CMS 010-7895-6587\n"
        "Input Modified Info with Company Position Course Tel\n"
        "ZigTop Director CMS 010-7895-6587\n"
        "<UPDATE> [EmployeeEdu] Alex(E00002) ZigTop Director CMS 010-7895-6587\n"
        + MENU + "4\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): 010-9999-8888\n"
        "Current: [Gifted] Cathy(230602) HyunggokMid Info 010-9999-8888 Jeny(010-9898-8888)\n"
        "Input Modified Info with School Course Tel ParentName ParentTel\n"
        "SangjuMid Info 010-9999-8888 Jeny 010-9898-8888\n"
        "<UPDATE> [Gifted] Cathy(230602) SangjuMid Info 010-9999-8888 Jeny(010-9898-8888)\n"
        + MENU + "5\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): 010-1212-1234\n"
        "<ERROR> ID or Phone Number is invalid\n"
        + MENU + "5\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): S00001\n"
        "[ShortTermEdu] Jack(S00001) Info CS 010-4567-9876 will be deleted. OK? [Y/N] Y\n"
        "<DELETE> [ShortTermEdu] Jack(S00001) Info CS 010-4567-9876\n"
        + MENU + "1\n"
        + SPEC_LIST_AFTER
        + MENU + "6\n";

    const std::string SAVE_TRANSCRIPT =
        "W/w to save changes to TestCase1, C/c otherwise: W\n"
        "--------- Save changes and Exit ---------\n";

    const std::string CANCEL_TRANSCRIPT =
        "W/w to save changes to TestCase1, C/c otherwise: C\n"
        "--------- Exit without Saving ---------\n";

    const char *SPEC_FILE_AFTER =
        "ShortTermEdu S00004 Adam SuperCom CS 010-3738-5465\n"
        "EmployeeEdu E00002 Alex ZigTop Director CMS 010-7895-6587\n"
        "EmployeeEdu E00001 Ben Hexagon Staff SuperCom 010-1234-5678\n"
        "Gifted 230602 Cathy SangjuMid Info 010-9999-8888 Jeny 010-9898-8888\n"
        "LifeLong Y240134 Daniel Yoga 160000 010-9876-4545\n"
        "LifeLong 23144 Henry Yoga 160000 010-1212-3434\n"
        "Gifted 220107 Jimin HaemaruEle MathEle 010-4535-7544 Diana 010-9865-7544\n"
        "Gifted 240614 Jisu GumiMid Info 010-2345-6543 Emile 010-7845-6565\n"
        "Gifted J240209 Kathy BonggokEle ScienceEle 010-9876-5432 Monica 010-7546-5431\n"
        "EmployeeEdu E00003 Roxy OneTech Senior SuperCom 010-7843-1275\n";

    const std::string RELOAD_TRANSCRIPT =
        "--------- AdStudent List ---------\n"
        + SPEC_LIST_AFTER
        + MENU + "3\n"
        "Input: EmployeeEdu Lily NewTech Junior CMS 010-5555-6666\n"
        "<INSERT> [EmployeeEdu] Lily(E00004) NewTech Junior CMS 010-5555-6666\n"
        + MENU + "6\n"
        + CANCEL_TRANSCRIPT;

    const std::string EDGE_INPUT =
        "7\n"
        "12\n"
        "3\n"
        "Foo a b c\n"
        "3\n"
        "ShortTermEdu Zed Web CS 010-1111-2222\n"
        "5\n"
        "S00005\n"
        "Y\n"
        "3\n"
        "ShortTermEdu Zoe Web CS 010-3333-4444\n"
        "5\n"
        "010-9876-4545\n"
        "N\n"
        "2\n"
        "Nothing\n"
        "6\n"
        "X\n"
        "c\n";

    const std::string EDGE_TRANSCRIPT =
        SPEC_LIST_BEFORE
        + MENU + "7\n"
        "<ERROR> Unknown command\n"
        + MENU + "12\n"
        "<ERROR> Unknown command\n"
        + MENU + "3\n"
        "Input: Foo a b c\n"
        "<ERROR> Unknown course type.\n"
        + MENU + "3\n"
        "Input: ShortTermEdu Zed Web CS 010-1111-2222\n"
        "<INSERT> [ShortTermEdu] Zed(S00005) Web CS 010-1111-2222\n"
        + MENU + "5\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): S00005\n"
        "[ShortTermEdu] Zed(S00005) Web CS 010-1111-2222 will be deleted. OK? [Y/N] Y\n"
        "<DELETE> [ShortTermEdu] Zed(S00005) Web CS 010-1111-2222\n"
        + MENU + "3\n"
        "Input: ShortTermEdu Zoe Web CS 010-3333-4444\n"
        "<INSERT> [ShortTermEdu] Zoe(S00005) Web CS 010-3333-4444\n"
        + MENU + "5\n"
        "Input ID or Phone Number(XXX-XXXX-XXXX): 010-9876-4545\n"
        "[LifeLong] Daniel(Y240134) Yoga 160000 010-9876-4545 will be deleted. OK? [Y/N] N\n"
        + MENU + "2\n"
        "Input Course : Nothing\n"
        + MENU + "6\n"
        "W/w to save changes to TestCase1, C/c otherwise: X\n"
        "W/w to save changes to TestCase1, C/c otherwise: c\n"
        "--------- Exit without Saving ---------\n";

    class EchoInputBuffer : public std::streambuf {
        std::istringstream m_source;
        std::ostream &m_echo;
        std::string m_line;

        public:
            EchoInputBuffer(const std::string &input, std::ostream &echo)
                : m_source(input), m_echo(echo) {
            }

        protected:
            int_type underflow() override {
                if (!std::getline(this->m_source, this->m_line)) {
                    return traits_type::eof();
                }

                this->m_line += '\n';
                this->m_echo << this->m_line;
                this->setg(this->m_line.data(), this->m_line.data(), this->m_line.data() + this->m_line.size());

                return traits_type::to_int_type(this->m_line[0]);
            }
    };

    struct RunResult {
        bool is_exited_normally;
        std::string transcript;
    };

    class ManageStudentAppTest : public ::testing::Test {
        protected:
            std::filesystem::path m_directory;

            void SetUp() override {
                const auto *info = ::testing::UnitTest::GetInstance()->current_test_info();
                this->m_directory = std::filesystem::temp_directory_path() / (std::string("week8_") + info->name());

                std::filesystem::create_directories(this->m_directory);
                this->write_file(SPEC_FILE_BEFORE);
            }

            void TearDown() override {
                std::filesystem::remove_all(this->m_directory);
            }

            void write_file(const std::string &content) const {
                std::ofstream output_stream(this->m_directory / FILE_NAME);
                output_stream << content;
            }

            std::string read_file() const {
                return read_text(this->m_directory / FILE_NAME);
            }

            static std::string read_text(const std::filesystem::path &path) {
                std::ifstream input_stream(path);
                std::stringstream buffer;
                buffer << input_stream.rdbuf();
                return buffer.str();
            }

            RunResult run_app(const std::string &input) const {
                std::filesystem::path transcript_path = this->m_directory / "transcript";
                std::cout.flush();

                pid_t pid = fork();
                if (pid == 0) {
                    std::filesystem::current_path(this->m_directory);

                    std::ostringstream screen;
                    EchoInputBuffer keyboard(input, screen);
                    std::cin.rdbuf(&keyboard);
                    std::cout.rdbuf(screen.rdbuf());
                    {
                        ManageStudentApp app(FILE_NAME);
                        app.run();
                    }

                    std::ofstream(transcript_path) << screen.str();
                    std::_Exit(0);
                }

                int status = 0;
                waitpid(pid, &status, 0);

                std::string transcript = read_text(transcript_path);
                std::filesystem::remove(transcript_path);

                return RunResult{WIFEXITED(status) && WEXITSTATUS(status) == 0, transcript};
            }
    };
}

TEST_F(ManageStudentAppTest, SpecTranscriptWithSave) {
    RunResult result = this->run_app(SPEC_INPUT + "W\n");

    EXPECT_TRUE(result.is_exited_normally);
    EXPECT_EQ(result.transcript, SPEC_TRANSCRIPT + SAVE_TRANSCRIPT);
}

TEST_F(ManageStudentAppTest, SpecSavedFile) {
    this->run_app(SPEC_INPUT + "W\n");

    EXPECT_EQ(this->read_file(), SPEC_FILE_AFTER);
}

TEST_F(ManageStudentAppTest, SpecTranscriptWithoutSave) {
    RunResult result = this->run_app(SPEC_INPUT + "C\n");

    EXPECT_TRUE(result.is_exited_normally);
    EXPECT_EQ(result.transcript, SPEC_TRANSCRIPT + CANCEL_TRANSCRIPT);
    EXPECT_EQ(this->read_file(), SPEC_FILE_BEFORE);
}

TEST_F(ManageStudentAppTest, SpecSavedFileRunsAgain) {
    this->run_app(SPEC_INPUT + "W\n");
    RunResult result = this->run_app("3\nEmployeeEdu Lily NewTech Junior CMS 010-5555-6666\n6\nC\n");

    EXPECT_TRUE(result.is_exited_normally);
    EXPECT_EQ(result.transcript, RELOAD_TRANSCRIPT);
    EXPECT_EQ(this->read_file(), SPEC_FILE_AFTER);
}

TEST_F(ManageStudentAppTest, EdgeTranscript) {
    RunResult result = this->run_app(EDGE_INPUT);

    EXPECT_TRUE(result.is_exited_normally);
    EXPECT_EQ(result.transcript, EDGE_TRANSCRIPT);
    EXPECT_EQ(this->read_file(), SPEC_FILE_BEFORE);
}

TEST_F(ManageStudentAppTest, EmptyFileStartsWithEmptyList) {
    this->write_file("");
    RunResult result = this->run_app("1\n3\nLifeLong 1 Amy Golf 100000 010-1000-2000\n6\nW\n");

    EXPECT_TRUE(result.is_exited_normally);
    EXPECT_EQ(result.transcript,
              "--------- AdStudent List ---------\n"
              + MENU + "1\n"
              + MENU + "3\n"
              "Input: LifeLong 1 Amy Golf 100000 010-1000-2000\n"
              "<INSERT> [LifeLong] Amy(1) Golf 100000 010-1000-2000\n"
              + MENU + "6\n"
              + SAVE_TRANSCRIPT);
    EXPECT_EQ(this->read_file(), "LifeLong 1 Amy Golf 100000 010-1000-2000\n");
}

TEST_F(ManageStudentAppTest, EndOfInputWithoutExitDoesNotSave) {
    RunResult result = this->run_app("5\nS00001\nY\n");

    EXPECT_TRUE(result.is_exited_normally);
    EXPECT_EQ(result.transcript,
              SPEC_LIST_BEFORE
              + MENU + "5\n"
              "Input ID or Phone Number(XXX-XXXX-XXXX): S00001\n"
              "[ShortTermEdu] Jack(S00001) Info CS 010-4567-9876 will be deleted. OK? [Y/N] Y\n"
              "<DELETE> [ShortTermEdu] Jack(S00001) Info CS 010-4567-9876\n"
              + MENU);
    EXPECT_EQ(this->read_file(), SPEC_FILE_BEFORE);
}

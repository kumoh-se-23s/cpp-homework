#include <gtest/gtest.h>
#include <cstdio>
#include <initializer_list>
#include <sstream>
#include <string>
#include <utility>

#include "EmployeeEdu.h"
#include "Gifted.h"
#include "LifeLong.h"
#include "MyStringFileIO.h"
#include "ShortTermEdu.h"
#include "StudentController.h"

namespace {
    MyArrayList<MyString> make_fields(std::initializer_list<const char *> items) {
        MyArrayList<MyString> list;
        for (const char *item : items) {
            list.append(MyString(item));
        }
        return list;
    }

    class TempFile {
    public:
        explicit TempFile(const std::string &name) : path_(name) {
            std::remove(path_.c_str());
        }

        ~TempFile() {
            std::remove(path_.c_str());
        }

        const char *c_str() const { return path_.c_str(); }

    private:
        std::string path_;
    };
} // namespace

// =====================================================================
// 1. MyStringFileIO 테스트
// =====================================================================

TEST(MyStringFileIOTest, EmptyAndInvalidPaths) {
    MyStringFileIO defaultIO;
    EXPECT_FALSE(defaultIO.isPath());
    EXPECT_STREQ("<Empty Path>", defaultIO.getFilePath());
    EXPECT_FALSE(defaultIO.openRead());
    EXPECT_FALSE(defaultIO.openWrite());

    MyString line;
    EXPECT_FALSE(defaultIO.readLine(line));

    MyStringFileIO emptyStrIO("");
    EXPECT_FALSE(emptyStrIO.isPath());
}

TEST(MyStringFileIOTest, WriteAndReadLinesRoundTrip) {
    TempFile temp("_asan_gtest_fileio.txt");
    MyStringFileIO io(temp.c_str());

    EXPECT_TRUE(io.isPath());
    EXPECT_STREQ(temp.c_str(), io.getFilePath());

    ASSERT_TRUE(io.openWrite());
    io.writeLine(MyString("First line"));
    io.writeLine(MyString("Second line"));
    io.closeWrite();

    ASSERT_TRUE(io.openRead());
    MyString line1, line2, line3;
    EXPECT_TRUE(io.readLine(line1));
    EXPECT_EQ(MyString("First line"), line1);
    EXPECT_TRUE(io.readLine(line2));
    EXPECT_EQ(MyString("Second line"), line2);
    EXPECT_FALSE(io.readLine(line3)); // EOF
    io.closeRead();
}

// =====================================================================
// 2. StudentController 테스트
// =====================================================================

TEST(StudentControllerTest, InsertRejectsDuplicatesAndMaintainsSortedOrder) {
    StudentController controller;

    auto *ben = new EmployeeEdu(MyString("E00001"), make_fields({"Ben", "Hexagon", "Staff", "SuperCom", "010-1234-5678"}));
    auto *adam = new ShortTermEdu(MyString("S00004"), make_fields({"Adam", "CAD", "MECA", "010-3738-5465"}));
    auto *cathy = new Gifted(MyString("230602"), make_fields({"Cathy", "HyunggokMid", "Info", "010-9999-8888", "Jeny", "010-9898-8888"}));

    EXPECT_TRUE(controller.insert(ben));
    EXPECT_TRUE(controller.insert(adam));
    EXPECT_TRUE(controller.insert(cathy));

    // 동일 ID 또는 동일 전화번호 중복 삽입 거부
    auto *dupId = new LifeLong(MyString("E00001"), make_fields({"Other", "Yoga", "100000", "010-0000-0000"}));
    EXPECT_FALSE(controller.insert(dupId));
    delete dupId;

    auto *dupPhone = new LifeLong(MyString("L99999"), make_fields({"Other2", "Yoga", "100000", "010-3738-5465"}));
    EXPECT_FALSE(controller.insert(dupPhone));
    delete dupPhone;

    // 이름 오름차순(Adam -> Ben -> Cathy) 출력 검증
    std::ostringstream oss;
    oss << controller;
    const std::string expected =
        "[ShortTermEdu] Adam(S00004) CAD MECA 010-3738-5465\n"
        "[EmployeeEdu] Ben(E00001) Hexagon Staff SuperCom 010-1234-5678\n"
        "[Gifted] Cathy(230602) HyunggokMid Info 010-9999-8888 Jeny(010-9898-8888)\n";
    EXPECT_EQ(expected, oss.str());
}

TEST(StudentControllerTest, FindByCourseAndFindByKey) {
    StudentController controller;
    controller.insert(new ShortTermEdu(MyString("S00001"), make_fields({"Jack", "Info", "CS", "010-4567-9876"})));
    controller.insert(new Gifted(MyString("230602"), make_fields({"Cathy", "HyunggokMid", "Info", "010-9999-8888", "Jeny", "010-9898-8888"})));
    controller.insert(new LifeLong(MyString("23144"), make_fields({"Henry", "Golf", "400000", "010-1212-3434"})));

    MyArrayList<AdStudent *> infoStudents = controller.findByCourse(MyString("Info"));
    ASSERT_EQ(2, infoStudents.getSize());
    EXPECT_EQ(MyString("Cathy"), infoStudents.at(0)->getStudentName());
    EXPECT_EQ(MyString("Jack"), infoStudents.at(1)->getStudentName());

    EXPECT_EQ(0, controller.findByCourse(MyString("NonExistent")).getSize());

    AdStudent *byId = controller.findByKey(MyString("23144"));
    ASSERT_NE(nullptr, byId);
    EXPECT_EQ(MyString("Henry"), byId->getStudentName());

    AdStudent *byPhone = controller.findByKey(MyString("010-4567-9876"));
    ASSERT_NE(nullptr, byPhone);
    EXPECT_EQ(MyString("Jack"), byPhone->getStudentName());

    EXPECT_EQ(nullptr, controller.findByKey(MyString("UNKNOWN")));
}

TEST(StudentControllerTest, UpdateRemoveToFileStringAndMove) {
    StudentController controller;
    auto *daniel = new LifeLong(MyString("Y240134"), make_fields({"Daniel", "Yoga", "160000", "010-9876-4545"}));
    controller.insert(daniel);

    // 정상 수정 시 수정된 새 포인터 반환 (원본 daniel 포인터와 다름)
    AdStudent *updated = controller.update(daniel, make_fields({"Swimming", "250000", "010-1111-2222"}));
    ASSERT_NE(nullptr, updated);
    EXPECT_NE(static_cast<AdStudent *>(daniel), updated);
    EXPECT_EQ(MyString("Swimming"), updated->getCourse());
    EXPECT_EQ(MyString("010-1111-2222"), updated->getStudentTel());

    auto *updatedLifeLong = dynamic_cast<LifeLong *>(updated);
    ASSERT_NE(nullptr, updatedLifeLong);
    EXPECT_EQ(250000, updatedLifeLong->getTutionFee());

    EXPECT_EQ(MyString("LifeLong Y240134 Daniel Swimming 250000 010-1111-2222\n"), controller.toFileString());

    // 컨트롤러 이동 시맨틱
    StudentController movedController(std::move(controller));
    AdStudent *found = movedController.findByKey(MyString("Y240134"));
    ASSERT_NE(nullptr, found);

    movedController.remove(found);
    EXPECT_EQ(nullptr, movedController.findByKey(MyString("Y240134")));
    EXPECT_EQ(MyString(""), movedController.toFileString());
}
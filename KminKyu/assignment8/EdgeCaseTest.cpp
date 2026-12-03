#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "AdStudent.h"
#include "App.h"
#include "EmployeeEdu.h"
#include "Gifted.h"
#include "LifeLong.h"
#include "MyArrayList.h"
#include "MyString.h"
#include "ShortTermEdu.h"
#include "SinglyLinkedList.h"
#include "SinglyLinkedListIterator.h"
#include "StudentController.h"

// =====================================================================
// 과제 채점/실사용 기준 엣지케이스 집중 테스트 (ASan + UBSan 호환)
// =====================================================================

namespace {
    MyArrayList<MyString> make_fields(std::initializer_list<const char *> items) {
        MyArrayList<MyString> list;
        for (const char *item : items) {
            list.append(MyString(item));
        }
        return list;
    }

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

    class TempFile {
    public:
        TempFile(const std::string &filename, const std::string &content, bool createFile = true)
            : path_(filename) {
            std::remove(path_.c_str());
            if (createFile) {
                std::ofstream out(path_, std::ios::binary);
                out << content;
            }
        }

        ~TempFile() {
            std::remove(path_.c_str());
        }

        const std::string &path() const { return path_; }

        std::string readAll() const {
            std::ifstream in(path_, std::ios::binary);
            std::stringstream buffer;
            buffer << in.rdbuf();
            return buffer.str();
        }

    private:
        std::string path_;
    };

    class DummyStudent : public AdStudent {
        MyString id;

    public:
        DummyStudent(const MyString &id, const MyString &name, const MyString &course, const MyString &tel)
            : AdStudent(name, course, tel), id(id) {}

        DummyStudent(const DummyStudent &other) = default;
        DummyStudent &operator=(const DummyStudent &other) = default;
        DummyStudent(DummyStudent &&other) noexcept = default;

        DummyStudent &operator=(DummyStudent &&other) noexcept {
            if (this != &other) {
                AdStudent::operator=(std::move(other));
                id = std::move(other.id);
            }
            return *this;
        }

        AdStudent *clone() const override { return new DummyStudent(*this); }

        const MyString &getStudentId() const override { return id; }
        MyString toFileString() const override { return MyString(""); }
        MyString toString() const override { return MyString(""); }
        int getInsertFieldCount() override { return 0; }
        int getUpdateFieldCount() override { return 0; }
        MyString getUpdateMessage() override { return MyString(""); }
        void update(const MyArrayList<MyString> &) override {}
    };
} // namespace

// =====================================================================
// 1. MyString 파싱/공백 엣지케이스
// =====================================================================

TEST(EdgeCase_MyString, SplitHandlesEmptyOnlyDelimLeadingTrailingAndConsecutiveSpaces) {
    EXPECT_EQ(0, MyString("").split(' ').getSize());
    EXPECT_EQ(0, MyString(" ").split(' ').getSize());
    EXPECT_EQ(0, MyString("     ").split(' ').getSize());

    const MyString messy("   Adam    CAD   MECA   010-1111-2222   ");
    const MyArrayList<MyString> tokens = messy.split(' ');
    ASSERT_EQ(4, tokens.getSize());
    EXPECT_EQ(MyString("Adam"), tokens.at(0));
    EXPECT_EQ(MyString("CAD"), tokens.at(1));
    EXPECT_EQ(MyString("MECA"), tokens.at(2));
    EXPECT_EQ(MyString("010-1111-2222"), tokens.at(3));

    const MyArrayList<MyString> single = MyString("SingleToken").split(' ');
    ASSERT_EQ(1, single.getSize());
    EXPECT_EQ(MyString("SingleToken"), single.at(0));
}

TEST(EdgeCase_MyString, SplitWithCapacityOverloadKeepsLastTokenWithoutTrailingDelim) {
    const MyString csv("alpha,beta,gamma");
    const MyArrayList<MyString> tokens = csv.split(4, ',');
    ASSERT_EQ(3, tokens.getSize());
    EXPECT_EQ(MyString("alpha"), tokens.at(0));
    EXPECT_EQ(MyString("beta"), tokens.at(1));
    EXPECT_EQ(MyString("gamma"), tokens.at(2));

    const MyString consecutive(",,a,,b,,");
    const MyArrayList<MyString> tokens2 = consecutive.split(4, ',');
    ASSERT_EQ(2, tokens2.getSize());
    EXPECT_EQ(MyString("a"), tokens2.at(0));
    EXPECT_EQ(MyString("b"), tokens2.at(1));
}

TEST(EdgeCase_MyString, TrimHandlesTabsAndWindowsCRLF) {
    MyString crlf("\t\r\n  LifeLong 23144 Henry  \r\n\t");
    crlf.trim();
    EXPECT_EQ(MyString("LifeLong 23144 Henry"), crlf);

    MyString onlyCRLF("\r\n\t \r\n");
    onlyCRLF.trim();
    EXPECT_EQ(MyString(""), onlyCRLF);
}

// =====================================================================
// 2. MyArrayList 메모리/재할당 엣지케이스
// =====================================================================

TEST(EdgeCase_MyArrayList, CopyAssignFromLargerListReallocatesWithoutOverflow) {
    MyArrayList<MyString> smallList;
    smallList.append(MyString("old"));

    MyArrayList<MyString> largeList;
    for (int i = 0; i < 20; ++i) {
        largeList.append(MyString("item_") + MyString::integerToString(i));
    }

    smallList = largeList;
    ASSERT_EQ(20, smallList.getSize());
    EXPECT_GE(smallList.getCapacity(), 20);
    for (int i = 0; i < 20; ++i) {
        EXPECT_EQ(MyString("item_") + MyString::integerToString(i), smallList.at(i));
    }
}

TEST(EdgeCase_MyArrayList, MoveAssignOntoNonEmptyListDoesNotLeakMemory) {
    MyArrayList<MyString> target;
    target.append(MyString("must_be_freed_1"));
    target.append(MyString("must_be_freed_2"));

    MyArrayList<MyString> source;
    source.append(MyString("new_value"));

    target = std::move(source);
    ASSERT_EQ(1, target.getSize());
    EXPECT_EQ(MyString("new_value"), target.at(0));
    EXPECT_EQ(0, source.getSize());

    MyArrayList<MyString> &alias = target;
    target = std::move(alias);
    ASSERT_EQ(1, target.getSize());
    EXPECT_EQ(MyString("new_value"), target.at(0));
}

TEST(EdgeCase_MyArrayList, ZeroInitialCapacityCanStillAppend) {
    MyArrayList<int> zeroCap(0);
    EXPECT_EQ(0, zeroCap.getSize());
    zeroCap.append(42);
    ASSERT_EQ(1, zeroCap.getSize());
    EXPECT_EQ(42, zeroCap.at(0));
}

// =====================================================================
// 3. SinglyLinkedList 정렬/삭제 경계 엣지케이스
// =====================================================================

TEST(EdgeCase_SinglyLinkedList, RemoveBoundaryPositionsAndNonExistentKeys) {
    SinglyLinkedList<MyString> list;
    EXPECT_FALSE(list.remove(MyString("A")));

    list.add(new MyString("M"));
    EXPECT_FALSE(list.remove(MyString("A")));
    EXPECT_FALSE(list.remove(MyString("Z")));
    EXPECT_EQ(1, list.getSize());
    EXPECT_TRUE(list.remove(MyString("M")));
    EXPECT_EQ(0, list.getSize());
    EXPECT_EQ(nullptr, list.getHead());

    list.add(new MyString("F"));
    list.add(new MyString("B"));
    list.add(new MyString("D"));

    EXPECT_FALSE(list.remove(MyString("A")));
    EXPECT_FALSE(list.remove(MyString("C")));
    EXPECT_FALSE(list.remove(MyString("E")));
    EXPECT_FALSE(list.remove(MyString("Z")));
    EXPECT_EQ(3, list.getSize());

    EXPECT_TRUE(list.remove(MyString("D")));
    EXPECT_TRUE(list.remove(MyString("F")));
    EXPECT_TRUE(list.remove(MyString("B")));
    EXPECT_EQ(0, list.getSize());
    EXPECT_EQ(nullptr, list.getHead());
}

TEST(EdgeCase_SinglyLinkedList, SameNameStudentsSortByTelAndDeleteCleanly) {
    SinglyLinkedList<AdStudent> list;
    list.add(new LifeLong(MyString("L3"), make_fields({"Alice", "Yoga", "100", "010-3333-3333"})));
    list.add(new LifeLong(MyString("L1"), make_fields({"Alice", "Golf", "200", "010-1111-1111"})));
    list.add(new LifeLong(MyString("L2"), make_fields({"Alice", "Swim", "300", "010-2222-2222"})));

    ASSERT_EQ(3, list.getSize());
    SinglyLinkedListIterator<AdStudent> it(list.getHead());
    EXPECT_EQ(MyString("L1"), it.peekItem()->getStudentId());
    it.getNext();
    EXPECT_EQ(MyString("L2"), it.peekItem()->getStudentId());
    it.getNext();
    EXPECT_EQ(MyString("L3"), it.peekItem()->getStudentId());

    LifeLong targetKey(MyString("L2"), make_fields({"Alice", "Swim", "300", "010-2222-2222"}));
    EXPECT_TRUE(list.remove(targetKey));
    ASSERT_EQ(2, list.getSize());
    EXPECT_EQ(MyString("L1"), list.getHead()->getItem()->getStudentId());
    EXPECT_EQ(MyString("L3"), list.getHead()->getNext()->getItem()->getStudentId());
}

// =====================================================================
// 4. AdStudent & 하위 모델 엣지케이스
// =====================================================================

TEST(EdgeCase_StudentModel, AdStudentMoveAssignmentCopiesOrMovesCourseField) {
    DummyStudent dst("D1", "OldName", "OldCourse", "010-0000-0000");
    DummyStudent src("D2", "NewName", "NewCourse", "010-9999-9999");

    dst = std::move(src);
    EXPECT_EQ(MyString("NewName"), dst.getStudentName());
    EXPECT_EQ(MyString("NewCourse"), dst.getCourse());
    EXPECT_EQ(MyString("010-9999-9999"), dst.getStudentTel());
}

TEST(EdgeCase_StudentModel, CloneCreatesIndependentDeepCopyWithoutAdvancingIdCounter) {
    EmployeeEdu beforeClone(make_fields({"One", "C1", "P1", "Course1", "010-1111-1111"}));
    const int idBefore = stoi(beforeClone.getStudentId(), 1, 10);

    AdStudent *cloned = beforeClone.clone();
    ASSERT_NE(nullptr, cloned);
    EXPECT_EQ(beforeClone.getStudentId(), cloned->getStudentId());
    EXPECT_EQ(beforeClone.toString(), cloned->toString());

    EmployeeEdu afterClone(make_fields({"Two", "C2", "P2", "Course2", "010-2222-2222"}));
    EXPECT_EQ(idBefore + 1, stoi(afterClone.getStudentId(), 1, 10));

    cloned->update(make_fields({"OtherCorp", "CEO", "AI", "010-9999-9999"}));
    EXPECT_EQ(MyString("Course1"), beforeClone.getCourse());
    EXPECT_EQ(MyString("010-1111-1111"), beforeClone.getStudentTel());
    EXPECT_EQ(MyString("AI"), cloned->getCourse());
    EXPECT_EQ(MyString("010-9999-9999"), cloned->getStudentTel());

    delete cloned;
}

TEST(EdgeCase_StudentModel, ShortTermEduFileConstructorValidatesColumnCount) {
    EXPECT_THROW(
        ShortTermEdu(MyString("S00010"), make_fields({"Adam", "CAD"})),
        std::logic_error
    );
    EXPECT_THROW(
        ShortTermEdu(MyString("S00010"), make_fields({"Adam", "CAD", "MECA", "010-1111-2222", "EXTRA_COL"})),
        std::logic_error
    );
}

TEST(EdgeCase_StudentModel, AutoGeneratedIdHandlesFiveDigitBoundaryOverflow) {
    EmployeeEdu eMax(MyString("E99999"), make_fields({"Max", "Comp", "Pos", "Course", "010-1111-1111"}));
    EmployeeEdu eNext(make_fields({"Over", "Comp", "Pos", "Course", "010-2222-2222"}));
    EXPECT_EQ(MyString("E100000"), eNext.getStudentId());

    ShortTermEdu sMax(MyString("S99999"), make_fields({"Max", "Course", "Dept", "010-3333-3333"}));
    ShortTermEdu sNext(make_fields({"Over", "Course", "Dept", "010-4444-4444"}));
    EXPECT_EQ(MyString("S100000"), sNext.getStudentId());
}

// =====================================================================
// 5. StudentController 상태 정합성 엣지케이스
// =====================================================================

TEST(EdgeCase_StudentController, CrossTypeDuplicateIdAndPhoneAreRejected) {
    StudentController controller;
    ASSERT_TRUE(controller.insert(
        new Gifted(MyString("ID100"), make_fields({"Cathy", "Mid", "Info", "010-5555-6666", "Mom", "010-7777-8888"}))
    ));

    auto *sameIdOtherType = new LifeLong(MyString("ID100"), make_fields({"Other", "Yoga", "100", "010-1234-1234"}));
    EXPECT_FALSE(controller.insert(sameIdOtherType));
    delete sameIdOtherType;

    auto *sameTelOtherType = new ShortTermEdu(MyString("S88888"), make_fields({"Other2", "CAD", "ME", "010-5555-6666"}));
    EXPECT_FALSE(controller.insert(sameTelOtherType));
    delete sameTelOtherType;
}

TEST(EdgeCase_StudentController, ModifyKeepingOwnPhoneNumberSucceeds) {
    // 자기 자신의 기존 전화번호를 그대로 유지한 채 다른 필드만 수정할 때 중복으로 오인하면 안 됨
    StudentController controller;
    auto *s1 = new LifeLong(MyString("L1"), make_fields({"Alice", "Yoga", "100000", "010-1111-1111"}));
    ASSERT_TRUE(controller.insert(s1));

    AdStudent *updated = controller.update(s1, make_fields({"Pilates", "200000", "010-1111-1111"}));
    ASSERT_NE(nullptr, updated);
    EXPECT_NE(static_cast<AdStudent *>(s1), updated);
    EXPECT_EQ(MyString("Pilates"), updated->getCourse());
    EXPECT_EQ(MyString("010-1111-1111"), updated->getStudentTel());
}

TEST(EdgeCase_StudentController, ModifyPhoneOnSameNamePreservesSortAndDeleteCapability) {
    StudentController controller;
    auto *alice1 = new LifeLong(MyString("L1"), make_fields({"Alice", "Yoga", "100000", "010-1111-1111"}));
    auto *alice2 = new LifeLong(MyString("L2"), make_fields({"Alice", "Golf", "200000", "010-2222-2222"}));
    ASSERT_TRUE(controller.insert(alice1));
    ASSERT_TRUE(controller.insert(alice2));

    AdStudent *updatedAlice1 = controller.update(alice1, make_fields({"Yoga", "100000", "010-9999-9999"}));
    ASSERT_NE(nullptr, updatedAlice1);
    EXPECT_NE(static_cast<AdStudent *>(alice1), updatedAlice1);
    EXPECT_EQ(MyString("010-9999-9999"), updatedAlice1->getStudentTel());

    // 수정 후 L2 삭제 시 내부 정렬이 유지되어 정상 삭제되어야 함
    AdStudent *targetL2 = controller.findByKey(MyString("L2"));
    ASSERT_NE(nullptr, targetL2);
    controller.remove(targetL2);
    EXPECT_EQ(nullptr, controller.findByKey(MyString("L2")));
    EXPECT_NE(nullptr, controller.findByKey(MyString("L1")));
}

TEST(EdgeCase_StudentController, ModifyToExistingPhoneNumberOfAnotherStudentReturnsOriginalPointer) {
    // 타 학생 전화번호와 충돌 시 수정이 거부되고 원본 포인터(s2)가 그대로 반환되어야 함
    StudentController controller;
    auto *s1 = new LifeLong(MyString("L1"), make_fields({"Alice", "Yoga", "100000", "010-1111-1111"}));
    auto *s2 = new LifeLong(MyString("L2"), make_fields({"Bob", "Golf", "200000", "010-2222-2222"}));
    ASSERT_TRUE(controller.insert(s1));
    ASSERT_TRUE(controller.insert(s2));

    AdStudent *res = controller.update(s2, make_fields({"Golf", "200000", "010-1111-1111"}));
    EXPECT_EQ(static_cast<AdStudent *>(s2), res);

    AdStudent *afterFail = controller.findByKey(MyString("L2"));
    ASSERT_EQ(static_cast<AdStudent *>(s2), afterFail);
    EXPECT_EQ(MyString("010-2222-2222"), afterFail->getStudentTel());
}

TEST(EdgeCase_StudentController, FindByKeyPrioritizesIdOverPhoneAndAllowsReinsertAfterDelete) {
    StudentController controller;
    auto *s1 = new LifeLong(MyString("AAA"), make_fields({"Alice", "Yoga", "100000", "12345"}));
    auto *s2 = new LifeLong(MyString("12345"), make_fields({"Bob", "Golf", "200000", "010-9999-0000"}));
    ASSERT_TRUE(controller.insert(s1));
    ASSERT_TRUE(controller.insert(s2));

    AdStudent *found = controller.findByKey(MyString("12345"));
    ASSERT_NE(nullptr, found);
    EXPECT_EQ(MyString("Bob"), found->getStudentName());

    controller.remove(s2);
    EXPECT_EQ(nullptr, controller.findByKey(MyString("010-9999-0000")));

    auto *reinserted = new LifeLong(MyString("12345"), make_fields({"Bob2", "Swim", "300000", "010-9999-0000"}));
    EXPECT_TRUE(controller.insert(reinserted));
}

// =====================================================================
// 6. App 전체 시나리오 엣지케이스 (실제 과제 채점 시나리오)
// =====================================================================

TEST(EdgeCase_App, SaveAndReloadRoundTripPreservesAllStudents) {
    const std::string initialData =
        "ShortTermEdu S00004 Adam CAD MECA 010-3738-5465\n"
        "EmployeeEdu E00002 Alex ZigTop PM CMS 010-7895-6587\n"
        "Gifted 230602 Cathy HyunggokMid Info 010-9999-8888 Jeny 010-9898-8888\n"
        "LifeLong Y240134 Daniel Yoga 160000 010-9876-4545\n";

    TempFile file("_asan_edge_roundtrip.txt", initialData);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    {
        StdStreamRedirect io(
            "3\n"
            "LifeLong L77777 Grace Piano 250000 010-7777-7777\n"
            "6\n"
            "W\n"
        );
        App app1(2, argv);
        app1.start();
    }

    {
        StdStreamRedirect io("6\nC\n");
        App app2(2, argv);
        const std::string loadedOut = io.stdoutStr();
        EXPECT_NE(std::string::npos, loadedOut.find("Adam(S00004)"));
        EXPECT_NE(std::string::npos, loadedOut.find("Alex(E00002)"));
        EXPECT_NE(std::string::npos, loadedOut.find("Cathy(230602)"));
        EXPECT_NE(std::string::npos, loadedOut.find("Daniel(Y240134)"));
        EXPECT_NE(std::string::npos, loadedOut.find("Grace(L77777)"));
        app2.start();
    }
}

TEST(EdgeCase_App, LoadCorruptedAndCRLFFileSkipsBadLinesWithoutLeaks) {
    const std::string dirtyData =
        "\n"
        "   \r\n"
        "UnknownType X001 Foo Bar 010-0000-0000\r\n"
        "LifeLong L001 BrokenOnlyTwoCols\r\n"
        "LifeLong L002 ValidOne Yoga 150000 010-1111-2222\r\n"
        "LifeLong L002 DupIdOne Golf 200000 010-3333-4444\r\n"
        "LifeLong L003 DupTelOne Golf 200000 010-1111-2222\r\n"
        "Gifted 230602 Cathy HyunggokMid Info 010-9999-8888 Jeny 010-9898-8888\n";

    TempFile file("_asan_edge_dirty.txt", dirtyData);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    StdStreamRedirect io("6\nC\n");
    App app(2, argv);
    const std::string out = io.stdoutStr();

    EXPECT_NE(std::string::npos, out.find("ValidOne(L002)"));
    EXPECT_NE(std::string::npos, out.find("Cathy(230602)"));
    EXPECT_EQ(std::string::npos, out.find("DupIdOne"));
    EXPECT_EQ(std::string::npos, out.find("DupTelOne"));
    EXPECT_EQ(std::string::npos, out.find("BrokenOnlyTwoCols"));

    app.start();
}

TEST(EdgeCase_App, ModifyWithWrongFieldCountShouldReportErrorNotUpdate) {
    const std::string data = "LifeLong 23144 Henry Golf 400000 010-1212-3434\n";
    TempFile file("_asan_edge_bad_modify.txt", data);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    StdStreamRedirect io(
        "4\n"
        "23144\n"
        "OnlyOneField\n"
        "6\n"
        "C\n"
    );
    App app(2, argv);
    app.start();

    const std::string out = io.stdoutStr();
    EXPECT_EQ(std::string::npos, out.find("<UPDATE>"));
    EXPECT_NE(std::string::npos, out.find("<ERROR>"));
}

TEST(EdgeCase_App, SearchRemoveAndSaveHandleLeadingAndTrailingSpaces) {
    const std::string data = "LifeLong 23144 Henry Golf 400000 010-1212-3434\n";
    TempFile file("_asan_edge_spaces.txt", data);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    StdStreamRedirect io(
        "  2  \n"
        "  Golf  \n"
        "  5  \n"
        "  23144  \n"
        "  y  \n"
        "  6  \n"
        "  c  \n"
    );
    App app(2, argv);
    app.start();

    const std::string out = io.stdoutStr();
    EXPECT_EQ(std::string::npos, out.find("<ERROR> ID or Phone Number is invalid"));
    EXPECT_NE(std::string::npos, out.find("<DELETE> [LifeLong] Henry(23144)"));
}

TEST(EdgeCase_App, InsertWithMultipleSpacesBetweenFieldsSucceeds) {
    TempFile file("_asan_edge_multispaces.txt", "");
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    StdStreamRedirect io(
        "3\n"
        "LifeLong   L88001   Tom    Yoga    150000    010-1234-9999  \n"
        "6\n"
        "C\n"
    );
    App app(2, argv);
    app.start();

    const std::string out = io.stdoutStr();
    EXPECT_NE(std::string::npos, out.find("<INSERT> [LifeLong] Tom(L88001) Yoga 150000 010-1234-9999"));
}

TEST(EdgeCase_App, SuddenEofDuringEveryInteractivePromptExitsCleanly) {
    const std::string data = "LifeLong 23144 Henry Golf 400000 010-1212-3434\n";
    const char *abruptInputs[] = {
        "",
        "2\n",
        "3\n",
        "3\nLifeLong\n",
        "4\n",
        "4\n23144\n",
        "5\n",
        "5\n23144\n",
        "6\n",
    };

    for (int i = 0; i < 9; ++i) {
        SCOPED_TRACE("abruptInput index: " + std::to_string(i));
        TempFile file("_asan_edge_eof.txt", data);
        char prog[] = "AdStudentApp";
        char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

        StdStreamRedirect io(abruptInputs[i]);
        App app(2, argv);
        app.start();
    }
}

TEST(EdgeCase_App, NonExistentFileStartsEmptyAndCreatesFileOnSave) {
    TempFile file("_asan_edge_newfile.txt", "", false);
    char prog[] = "AdStudentApp";
    char *argv[] = {prog, const_cast<char *>(file.path().c_str())};

    StdStreamRedirect io(
        "3\n"
        "LifeLong L55555 Newbie Tennis 120000 010-5555-5555\n"
        "6\n"
        "W\n"
    );
    App app(2, argv);
    app.start();

    const std::string saved = file.readAll();
    EXPECT_NE(std::string::npos, saved.find("Newbie"));
    EXPECT_NE(std::string::npos, saved.find("L55555"));
}
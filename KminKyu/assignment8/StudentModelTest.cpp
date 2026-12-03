#include <gtest/gtest.h>
#include <initializer_list>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "AdStudent.h"
#include "EmployeeEdu.h"
#include "Gifted.h"
#include "LifeLong.h"
#include "ShortTermEdu.h"
#include "StudentFormatter.h"

namespace {
    MyArrayList<MyString> make_fields(std::initializer_list<const char *> items) {
        MyArrayList<MyString> list;
        for (const char *item : items) {
            list.append(MyString(item));
        }
        return list;
    }
} // namespace

// =====================================================================
// 1. EmployeeEdu & StudentFormatter 테스트
// =====================================================================

TEST(EmployeeEduTest, ConsoleAndFileConstructorsIdGenerationAndUpdate) {
    // 콘솔 입력: Name Company Position Course Tel (5개)
    EmployeeEdu e1(make_fields({"Ben", "Hexagon", "Staff", "SuperCom", "010-1234-5678"}));
    ASSERT_EQ(6, e1.getStudentId().length());
    EXPECT_EQ('E', e1.getStudentId()[0]);
    const int firstNum = stoi(e1.getStudentId(), 1, 10);

    EmployeeEdu e2(make_fields({"Alex", "ZigTop", "PM", "CMS", "010-7895-6587"}));
    EXPECT_EQ(firstNum + 1, stoi(e2.getStudentId(), 1, 10));
    EXPECT_EQ(MyString("ZigTop"), e2.getCompanyName());
    EXPECT_EQ(MyString("PM"), e2.getPosition());
    EXPECT_EQ(MyString("CMS"), e2.getCourse());
    EXPECT_EQ(MyString("010-7895-6587"), e2.getStudentTel());

    // 파일 로드: 큰 ID(E00500)를 지정하면 LAST_STUDENT_ID가 갱신되어야 함
    EmployeeEdu fromFile(MyString("E00500"), make_fields({"Mark", "Naver", "Lead", "AI", "010-1111-2222"}));
    EXPECT_EQ(MyString("E00500"), fromFile.getStudentId());

    EmployeeEdu afterFile(make_fields({"Jane", "Kakao", "Dev", "Cloud", "010-3333-4444"}));
    EXPECT_EQ(MyString("E00501"), afterFile.getStudentId());

    // 수정(update): Company Position Course Tel (4개)
    EXPECT_EQ(5, e2.getInsertFieldCount());
    EXPECT_EQ(4, e2.getUpdateFieldCount());
    EXPECT_EQ(MyString("Input Modified Info with Company Position Course Tel\n"), e2.getUpdateMessage());

    const MyString e2Id = e2.getStudentId();
    e2.update(make_fields({"NewCorp", "CTO", "Security", "010-0000-0000"}));

    const MyString expectedPrint = MyString("[EmployeeEdu] Alex(") + e2Id + ") NewCorp CTO Security 010-0000-0000";
    const MyString expectedFile = MyString("EmployeeEdu ") + e2Id + " Alex NewCorp CTO Security 010-0000-0000\n";
    EXPECT_EQ(expectedPrint, e2.toString());
    EXPECT_EQ(expectedFile, e2.toFileString());

    // 잘못된 컬럼 수 예외
    EXPECT_THROW(EmployeeEdu(make_fields({"Only", "Three", "Cols"})), std::logic_error);
    EXPECT_THROW(EmployeeEdu(MyString("E00010"), make_fields({"Too", "Few"})), std::logic_error);
}

// =====================================================================
// 2. Gifted 테스트
// =====================================================================

TEST(GiftedTest, ConsoleFileConstructorsUpdateAndFormatting) {
    // 콘솔 입력: ID Name School Course Tel ParentName ParentTel (7개)
    Gifted g1(make_fields({"230602", "Cathy", "HyunggokMid", "Info", "010-9999-8888", "Jeny", "010-9898-8888"}));
    EXPECT_EQ(MyString("230602"), g1.getStudentId());
    EXPECT_EQ(MyString("Cathy"), g1.getStudentName());
    EXPECT_EQ(MyString("HyunggokMid"), g1.getMiddleSchoolName());
    EXPECT_EQ(MyString("Jeny"), g1.getParentName());
    EXPECT_EQ(MyString("010-9898-8888"), g1.getParentTel());

    EXPECT_EQ(MyString("[Gifted] Cathy(230602) HyunggokMid Info 010-9999-8888 Jeny(010-9898-8888)"), g1.toString());
    EXPECT_EQ(MyString("Gifted 230602 Cathy HyunggokMid Info 010-9999-8888 Jeny 010-9898-8888\n"), g1.toFileString());

    // 파일 입력: ID 별도 + 6개 필드
    Gifted g2(MyString("220107"), make_fields({"Jimin", "HaemaruEle", "MathEle", "010-4535-7544", "Diana", "010-9865-7544"}));
    EXPECT_EQ(MyString("220107"), g2.getStudentId());
    EXPECT_EQ(MyString("Jimin"), g2.getStudentName());

    // 수정: School Course Tel ParentName ParentTel (5개)
    EXPECT_EQ(7, g1.getInsertFieldCount());
    EXPECT_EQ(5, g1.getUpdateFieldCount());
    EXPECT_EQ(MyString("Input Modified Info with School Course Tel ParentName ParentTel\n"), g1.getUpdateMessage());
    g1.update(make_fields({"NewMid", "Math", "010-1212-1212", "Tom", "010-3434-3434"}));
    EXPECT_EQ(MyString("NewMid"), g1.getMiddleSchoolName());
    EXPECT_EQ(MyString("Math"), g1.getCourse());
    EXPECT_EQ(MyString("Tom"), g1.getParentName());

    EXPECT_THROW(Gifted(make_fields({"230602", "Cathy"})), std::logic_error);
    EXPECT_THROW(Gifted(MyString("230602"), make_fields({"Cathy"})), std::logic_error);
}

// =====================================================================
// 3. LifeLong 테스트
// =====================================================================

TEST(LifeLongTest, ConsoleFileConstructorsUpdateAndFormatting) {
    // 콘솔 입력: ID Name Course TuitionFee Tel (5개)
    LifeLong l1(make_fields({"Y240134", "Daniel", "Yoga", "160000", "010-9876-4545"}));
    EXPECT_EQ(MyString("Y240134"), l1.getStudentId());
    EXPECT_EQ(160000, l1.getTutionFee());
    EXPECT_EQ(MyString("[LifeLong] Daniel(Y240134) Yoga 160000 010-9876-4545"), l1.toString());
    EXPECT_EQ(MyString("LifeLong Y240134 Daniel Yoga 160000 010-9876-4545\n"), l1.toFileString());

    // 파일 입력: ID 별도 + 4개 필드
    LifeLong l2(MyString("23144"), make_fields({"Henry", "Golf", "400000", "010-1212-3434"}));
    EXPECT_EQ(400000, l2.getTutionFee());

    // 수정: Course Amount Tel (3개)
    EXPECT_EQ(5, l1.getInsertFieldCount());
    EXPECT_EQ(3, l1.getUpdateFieldCount());
    EXPECT_EQ(MyString("Input Modified Info with Course Amount Tel\n"), l1.getUpdateMessage());
    l1.update(make_fields({"Pilates", "200000", "010-5555-6666"}));
    EXPECT_EQ(MyString("Pilates"), l1.getCourse());
    EXPECT_EQ(200000, l1.getTutionFee());
    EXPECT_EQ(MyString("010-5555-6666"), l1.getStudentTel());

    EXPECT_THROW(LifeLong(make_fields({"Y240134", "Daniel"})), std::logic_error);
    EXPECT_THROW(LifeLong(MyString("Y240134"), make_fields({"Daniel"})), std::logic_error);
}

// =====================================================================
// 4. ShortTermEdu 테스트
// =====================================================================

TEST(ShortTermEduTest, ConsoleFileConstructorsIdGenerationAndUpdate) {
    // 콘솔 입력: Name Course Dept Tel (4개)
    ShortTermEdu s1(make_fields({"Jack", "Info", "CS", "010-4567-9876"}));
    ASSERT_EQ(6, s1.getStudentId().length());
    EXPECT_EQ('S', s1.getStudentId()[0]);
    const int firstNum = stoi(s1.getStudentId(), 1, 10);

    ShortTermEdu s2(make_fields({"Adam", "CAD", "MECA", "010-3738-5465"}));
    EXPECT_EQ(firstNum + 1, stoi(s2.getStudentId(), 1, 10));
    EXPECT_EQ(MyString("MECA"), s2.getDepartment());

    // 파일 입력으로 큰 번호 로드 후 자동 증가 확인
    ShortTermEdu fromFile(MyString("S00300"), make_fields({"Paul", "OS", "SW", "010-7777-8888"}));
    EXPECT_EQ(MyString("S00300"), fromFile.getStudentId());

    ShortTermEdu afterFile(make_fields({"Emma", "DB", "CE", "010-9999-0000"}));
    EXPECT_EQ(MyString("S00301"), afterFile.getStudentId());

    // 수정: Course Dept Tel (3개)
    EXPECT_EQ(4, s2.getInsertFieldCount());
    EXPECT_EQ(3, s2.getUpdateFieldCount());
    EXPECT_EQ(MyString("Input Modified Info with Course Dept Tel\n"), s2.getUpdateMessage());

    const MyString s2Id = s2.getStudentId();
    s2.update(make_fields({"CAM", "ME", "010-1111-0000"}));

    const MyString expectedPrint = MyString("[ShortTermEdu] Adam(") + s2Id + ") CAM ME 010-1111-0000";
    const MyString expectedFile = MyString("ShortTermEdu ") + s2Id + " Adam CAM ME 010-1111-0000\n";
    EXPECT_EQ(expectedPrint, s2.toString());
    EXPECT_EQ(expectedFile, s2.toFileString());

    EXPECT_THROW(ShortTermEdu(make_fields({"OnlyOne"})), std::logic_error);
}

// =====================================================================
// 5. AdStudent 다형성, 정렬 비교, 키 동등성, StudentFormatter 베이스 출력
// =====================================================================

TEST(AdStudentBaseTest, PolymorphicComparisonEqualityAndFormatter) {
    LifeLong a1(make_fields({"ID1", "Alice", "Yoga", "100000", "010-1111-1111"}));
    LifeLong a2(make_fields({"ID2", "Alice", "Golf", "200000", "010-2222-2222"}));
    LifeLong b1(make_fields({"ID3", "Bob", "Yoga", "100000", "010-3333-3333"}));

    // 정렬 비교: 이름 우선 -> 전화번호 순
    EXPECT_TRUE(a1 < a2);
    EXPECT_TRUE(a2 > a1);
    EXPECT_TRUE(a2 < b1);
    EXPECT_TRUE(a1 <= a2);
    EXPECT_TRUE(b1 >= a2);

    // 키 비교 (==, !=): 학번(ID) 또는 전화번호가 같으면 동일 학생으로 간주
    LifeLong samePhone(make_fields({"ID999", "OtherName", "Swim", "50000", "010-1111-1111"}));
    EXPECT_TRUE(a1 == samePhone);
    EXPECT_FALSE(a1 != samePhone);
    EXPECT_TRUE(a1 == MyString("ID1"));
    EXPECT_TRUE(a1 == MyString("010-1111-1111"));
    EXPECT_TRUE(a1 != MyString("010-0000-0000"));

    // setter 테스트
    b1.setStudentName(MyString("Bobby"));
    EXPECT_EQ(MyString("Bobby"), b1.getStudentName());

    // StudentFormatter 베이스 오버로드 및 operator<< 다형성 출력
    const AdStudent &baseRef = a1;
    EXPECT_EQ(MyString("[AdStudent] Alice(ID1) Yoga 010-1111-1111"), StudentFormatter::toPrintString(baseRef));
    EXPECT_EQ(MyString("AdStudent ID1 Alice Yoga 010-1111-1111\n"), StudentFormatter::toFileString(baseRef));

    std::ostringstream oss;
    oss << baseRef;
    EXPECT_EQ("[LifeLong] Alice(ID1) Yoga 100000 010-1111-1111", oss.str());
}

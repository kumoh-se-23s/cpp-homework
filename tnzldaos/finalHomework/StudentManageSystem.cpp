//
// Created by 김지환 on 11/24/26.
//

#include "StudentManageSystem.h"
#include <fstream>
#include <iostream>

#include "EmployeeEdu.h"
#include "GiftedStudent.h"
#include "LifeLongStudent.h"
#include "MyArrayList.h"
#include "MyLinkedList.h"
#include "ShortTermEdu.h"

using namespace std;

void StudentManageSystem::run(int argc, char* argv[]) {
    MyLinkedList<AdStudent> students;
    initializeProgram(argc, argv, students);

    char inputMenu;
    cout << "[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit : ";
    while (cin >> inputMenu)
    {
        switch (inputMenu)
        {
        case '1':

        case '2':

        case '3':

        case '4':

        case '5':

        case '6':

        }
    }

}

void StudentManageSystem::initializeProgram(int argc, char* argv[], MyLinkedList<AdStudent>& students)
{
    if (argc < 2)
    {
        return;
    }

    ifstream file(argv[1]);
    if (!file.is_open())
    {
        return;
    }

    string line;
    while (getline(file, line)) {
        students.sortedInsert(parse(line));
    }
}

AdStudent* StudentManageSystem::parse(string line) {
    MyArrayList<string> parts;

    int index{0};
    int prevSpaceIndex{0};
    int nextSpaceIndex = line.find(' ', prevSpaceIndex);

    while (prevSpaceIndex != nextSpaceIndex) {
        parts.append(line.substr(prevSpaceIndex, nextSpaceIndex - prevSpaceIndex));
        prevSpaceIndex = nextSpaceIndex;
        nextSpaceIndex = line.find(' ', nextSpaceIndex);
    }

    if (parts.get(0) == "Gifted") {
        return new GiftedStudent(
            parts.get(0), parts.get(1), parts.get(2), parts.get(3),
            parts.get(4), parts.get(5), parts.get(6)
        );
    } else if (parts.get(0) == "LifeLong") {
        return new LifeLongStudent(
            parts.get(0), parts.get(1), parts.get(2), parts.get(3),
            parts.get(4)
        );
    } else if (parts.get(0) == "EmployeeEdu") {
        return new EmployeeEdu(
            parts.get(0), parts.get(1), parts.get(2), parts.get(3),
            parts.get(4), parts.get(5)
        );
    } else if (parts.get(0) == "ShortTermEdu") {
        return new ShortTermEdu(
            parts.get(0), parts.get(1), parts.get(2), parts.get(3),
            parts.get(4)
        );
    } else {
        //예외처리
    }
}

void StudentManageSystem::viewAll(MyLinkedList<AdStudent>& students)
{
    for (AdStudent* student : students)
    {
        student->printInfo();
        cout << '\n';
    }
}

void StudentManageSystem::searchStudent(MyLinkedList<AdStudent>& students, const string& inputCourse)
{
    for (AdStudent* student : students)
    {
        if (student->getCourse() == inputCourse)
        {
            student->printInfo();
        }
    }
}

void StudentManageSystem::insertStudent(MyLinkedList<AdStudent>& students, AdStudent* inputStudent)
{
    students.sortedInsert(inputStudent);
}

void StudentManageSystem::modifyStudent(MyLinkedList<AdStudent>& students)
{

}

void StudentManageSystem::deleteStudent(MyLinkedList<AdStudent>& students, const string& input)
{

}

void StudentManageSystem::exitProgram(MyLinkedList<AdStudent>& students, const string& fileName)
{
}

/*
[1] View all 과정유형별 출력 양식 (한 줄에 1명씩 공백 구분 출력)

1. 영재원 재학생 (Gifted)
   양식: [Gifted] 이름(학번) 소속학교명 소속과정 본인휴대전화번호 학부모명(학부모전화번호)
   필드: 학번(key), 이름, 소속 중학교명(예시에는 초등학교명 포함), 소속 과정, 본인휴대전화번호, 학부모명, 학부모전화번호
   예시: [Gifted] Cathy(230602) SangjuMid Info 010-9999-8888 Jeny(010-9898-8888)

2. 평생교육원 재학생 (LifeLong)
   양식: [LifeLong] 이름(학번) 소속과정 납부수강료 본인휴대전화번호
   필드: 학번(key), 이름, 소속 과정, 납부 수강료, 본인휴대전화번호
   예시: [LifeLong] Daniel(Y240134) Yoga 160000 010-9876-4545

3. 재직자교육과정 등록자 (EmployeeEdu)
   양식: [EmployeeEdu] 이름(학번) 재직회사명 직급 소속과정 본인휴대전화번호
   필드: 학번(key, E00001 형태 자동 생성), 이름, 재직 회사명, 직급, 소속 과정, 본인휴대전화번호
   예시: [EmployeeEdu] Alex(E00002) ZigTop Director CMS 010-7895-6587

4. 단기특강과정 등록자 (ShortTermEdu)
   양식: [ShortTermEdu] 이름(학번) 소속과정 프로그램개설학과 본인휴대전화번호
   필드: 학번(key, S00001 형태 자동 생성), 이름, 소속 과정, 프로그램개설학과, 본인휴대전화번호
   예시: [ShortTermEdu] Adam(S00004) SuperCom CS 010-3738-5465

참고:
- 정렬: 학생명 오름차순 (동명이인은 본인 전화번호 오름차순)
- 초기 실행 시에는 "--------- AdStudent List ---------" 헤더가 출력되나, [1] View all 선택 시에는 헤더 없이 학생 목록만 출력됨
- 파일/입력 형식("과정유형 학번 이름 ...")과 달리 출력 시에는 "[과정유형] 이름(학번) ..." 형태이며, Gifted의 학부모 전화번호는 "학부모명(학부모전화번호)" 형태로 공백 없이 괄호로 묶임
*/

/*
과정유형별 입력 양식 (모든 항목은 공백으로 구분, 이름/학교명/회사명 등에는 공백 없음)

[A] 파일 입력 양식 (명령형 인자 파일 / 저장 파일)
1. 영재원 재학생 (Gifted)
   양식: Gifted 학번 이름 소속학교명 소속과정 본인휴대전화번호 학부모명 학부모전화번호
   예시: Gifted 230602 Cathy SangjuMid Info 010-9999-8888 Jeny 010-9898-8888

2. 평생교육원 재학생 (LifeLong)
   양식: LifeLong 학번 이름 소속과정 납부수강료 본인휴대전화번호
   예시: LifeLong Y240134 Daniel Yoga 160000 010-9876-4545

3. 재직자교육과정 등록자 (EmployeeEdu)
   양식: EmployeeEdu 학번 이름 재직회사명 직급 소속과정 본인휴대전화번호
   예시: EmployeeEdu E00002 Alex ZigTop Director CMS 010-7895-6587

4. 단기특강과정 등록자 (ShortTermEdu)
   양식: ShortTermEdu 학번 이름 소속과정 프로그램개설학과 본인휴대전화번호
   예시: ShortTermEdu S00004 Adam SuperCom CS 010-3738-5465

[B] [3] Insert New 입력 양식 (EmployeeEdu, ShortTermEdu는 학번 자동 생성이므로 입력에서 생략)
1. Gifted      : Gifted 학번 이름 소속학교명 소속과정 본인휴대전화번호 학부모명 학부모전화번호
                 예시) Gifted 240614 Jisu GumiMid Info 010-2345-6543 Emile 010-7845-6565
2. LifeLong    : LifeLong 학번 이름 소속과정 납부수강료 본인휴대전화번호
3. EmployeeEdu : EmployeeEdu 이름 재직회사명 직급 소속과정 본인휴대전화번호
                 예시) EmployeeEdu Roxy OneTech Senior SuperCom 010-7843-1275
4. ShortTermEdu: ShortTermEdu 이름 소속과정 프로그램개설학과 본인휴대전화번호

[C] [4] Modify 변경 정보 입력 양식 (과정 유형, 학번, 이름은 변경 불가 -> 제외하고 입력)
1. Gifted      : 소속학교명 소속과정 본인휴대전화번호 학부모명 학부모전화번호
                 프롬프트) Input Modified Info with School Course Tel ParentName ParentTel
                 예시) SangjuMid Info 010-9999-8888 Jeny 010-9898-8888
2. LifeLong    : 소속과정 납부수강료 본인휴대전화번호
                 프롬프트) Input Modified Info with Course Amount Tel
                 예시) Yoga 160000 010-1212-3434
3. EmployeeEdu : 재직회사명 직급 소속과정 본인휴대전화번호
                 프롬프트) Input Modified Info with Company Position Course Tel
                 예시) ZigTop Director CMS 010-7895-6587
4. ShortTermEdu: 소속과정 프로그램개설학과 본인휴대전화번호
                 프롬프트) Input Modified Info with Course Dept Tel
                 예시) SuperCom CS 010-3738-5465

입력 제약 참고:
- 모든 전화번호는 XXX-XXXX-XXXX 형태
- 사용자 입력 학번(Gifted, LifeLong)은 자유 형태(예: "1", "K1")이나 E와 S로 시작하지 않음
- EmployeeEdu 학번은 E00001~, ShortTermEdu 학번은 S00001~ 형태로 프로그램이 자동 생성
*/
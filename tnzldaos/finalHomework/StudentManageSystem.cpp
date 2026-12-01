//
// Created by 김지환 on 11/24/26.
//

#include "StudentManageSystem.h"
#include <fstream>

#include "EmployeeEdu.h"
#include "GiftedStudent.h"
#include "LifeLongStudent.h"
#include "MyArrayList.h"
#include "ShortTermEdu.h"
using namespace std;

void StudentManageSystem::run(int argc, char* argv[]) {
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

    }
}

AdStudent* StudentManageSystem::parse(string line) {
    MyArrayList<string>* parts = new MyArrayList<string>();

    int index{0};
    int prevSpaceIndex{0};
    int nextSpaceIndex = line.find(' ', prevSpaceIndex);
    while (nextSpaceIndex != string::npos) {
        parts->append(line.substr(prevSpaceIndex, nextSpaceIndex));
        prevSpaceIndex = nextSpaceIndex;
        nextSpaceIndex = line.find(' ', nextSpaceIndex);
    }

    if (parts->get(0) == "Gifted") {
        return new GiftedStudent(
            stoi(parts->get(0)), parts->get(1), parts->get(2), parts->get(3),
            parts->get(4), parts->get(5), parts->get(6)
        );
    } else if (parts->get(0) == "LifeLong") {
        return new LifeLongStudent(
            stoi(parts->get(0)), parts->get(1), parts->get(2), parts->get(3),
            stoi(parts->get(4))
        );
    } else if (parts->get(0) == "EmployeeEdu") {
        return new EmployeeEdu(
            stoi(parts->get(0)), parts->get(1), parts->get(2), parts->get(3),
            parts->get(4), parts->get(5)
        );
    } else if (parts->get(0) == "ShortTermEdu") {
        return new ShortTermEdu(
            stoi(parts->get(0)), parts->get(1), parts->get(2), parts->get(3),
            parts->get(4)
        );
    } else {
        //예외처리
    }
}

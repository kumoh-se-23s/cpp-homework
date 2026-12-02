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
    students.deleteNode(input);
}

void StudentManageSystem::exitProgram(MyLinkedList<AdStudent>& students, const string& fileName)
{

}
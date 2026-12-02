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
    string fileName = (argc >= 2) ? argv[1] : "";
    const string menuPrompt = "[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit : ";

    char inputMenu;
    cout << menuPrompt;
    while (cin >> inputMenu)
    {
        switch (inputMenu)
        {
        case '1':
            viewAll(students);
            break;

        case '2':
        {
            string inputCourse;

            cout << "Input Course : ";
            cin >> inputCourse;

            searchStudent(students, inputCourse);
            break;
        }

        case '3':
        {
            string inputLine;
            cout << "Input: ";
            getline(cin, inputLine);

            insertStudent(students, parse(inputLine));
            break;
        }

        case '4':
            {
                cout << "Input ID or Phone Number(XXX-XXXX-XXXX): ";
                string inputInfo;
                cin >> inputInfo;

                modifyStudent(students, inputInfo);
                break;
            }

        case '5':
        {
            string input;
            cout << "Input ID or Phone Number(XXX-XXXX-XXXX): ";
            cin >> input;
            deleteStudent(students, input);
            break;
        }

        case '6':
        {
            char saveChoice;
            cout << "W/w to save changes to " << fileName << ", C/c otherwise: ";
            cin >> saveChoice;
            if (saveChoice == 'W' || saveChoice == 'w')
            {
                exitProgram(students, fileName);
                cout << "--------- Save changes and Exit ---------\n";
            }
            else
            {
                cout << "--------- Exit without Saving ---------\n";
            }
            return;
        }
        }

        cout << menuPrompt;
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
    }
}

MyArrayList<string>* StudentManageSystem::split(string line)
{
    MyArrayList<string>* parts = new MyArrayList<string>();

    int index{0};
    int prevSpaceIndex{0};
    int nextSpaceIndex = line.find(' ', prevSpaceIndex);

    while (prevSpaceIndex != nextSpaceIndex) {
        parts->append(line.substr(prevSpaceIndex, nextSpaceIndex - prevSpaceIndex));
        prevSpaceIndex = nextSpaceIndex + 1;
        nextSpaceIndex = line.find(' ', nextSpaceIndex + 1);
    }

    parts->append(line.substr(prevSpaceIndex));

    return parts;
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

void StudentManageSystem::modifyStudent(MyLinkedList<AdStudent>& students, const string& inputStudent)
{
    AdStudent* findStudent = students.find(inputStudent);

    if (findStudent != nullptr)
    {
        cout << "Current: ";
        findStudent->printInfo();
        cout << '\n';

        string type = findStudent->getType();
        if (type == "LifeLong")
        {
            cout << "Input Modified Info with Course Amount Tel\n";
        }
        else if (type == "ShortTermEdu")
        {
            cout << "Input Modified Info with Course Dept Tel\n";
        }
        else if (type == "EmployeeEdu")
        {
            cout << "Input Modified Info with Company Position Course Tel\n";
        }
        else if (type == "Gifted")
        {
            cout << "Input Modified Info with School Course Tel ParentName ParentTel\n";
        }

        string line;
        getline(cin, line);
        MyArrayList<string>* parts = split(line);
        findStudent->modify(*(parts));
    }

    cout << "<ERROR> ID or Phone Number is invalid\n";
}

void StudentManageSystem::deleteStudent(MyLinkedList<AdStudent>& students, const string& input)
{
    students.deleteNode(input);
}

void StudentManageSystem::exitProgram(MyLinkedList<AdStudent>& students, const string& fileName)
{

}
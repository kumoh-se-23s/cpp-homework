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

void StudentManageSystem::run(int argc, char* argv[])
{
    MyLinkedList<AdStudent> students;
    initializeProgram(argc, argv, students);

    cout << "*********************************************" << endl;
    cout << "--------- AdStudent List ---------" << endl;
    viewAll(students);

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
                getline(cin >> ws, inputLine);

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
    while (getline(file, line))
    {
        students.sortedInsert(parse(line));
    }
}

AdStudent* StudentManageSystem::parse(string line)
{
    MyArrayList<string>* parts = split(line);
    AdStudent* student = nullptr;

    // 파일 형식: Gifted ID Name School Course Tel ParentName ParentTel
    if (parts->get(0) == "Gifted")
    {
        student = new GiftedStudent(
            parts->get(1), parts->get(2), parts->get(4), parts->get(5),
            parts->get(3), parts->get(6), parts->get(7)
        );
    }
    // 파일 형식: LifeLong ID Name Course Fee Tel
    else if (parts->get(0) == "LifeLong")
    {
        student = new LifeLongStudent(
            parts->get(1), parts->get(2), parts->get(3), parts->get(5),
            parts->get(4)
        );
    }
    // 파일 형식: EmployeeEdu ID Name Company Position Course Tel
    else if (parts->get(0) == "EmployeeEdu")
    {
        student = new EmployeeEdu(
            parts->get(1), parts->get(2), parts->get(5), parts->get(6),
            parts->get(3), parts->get(4)
        );
    }
    // 파일 형식: ShortTermEdu ID Name Course Dept Tel
    else if (parts->get(0) == "ShortTermEdu")
    {
        student = new ShortTermEdu(
            parts->get(1), parts->get(2), parts->get(3), parts->get(5),
            parts->get(4)
        );
    }

    delete parts;
    return student;
}

MyArrayList<string>* StudentManageSystem::split(string line)
{
    MyArrayList<string>* parts = new MyArrayList<string>();

    int prevSpaceIndex{0};
    int nextSpaceIndex = line.find(' ', prevSpaceIndex);

    while (nextSpaceIndex != string::npos)
    {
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
            cout << endl;
        }
    }
}

void StudentManageSystem::insertStudent(MyLinkedList<AdStudent>& students, AdStudent* inputStudent)
{
    if (students.find(inputStudent->getId()) == nullptr)
    {
        students.sortedInsert(inputStudent);
        cout << "<INSERT> ";
        inputStudent->printInfo();
        cout << endl;
        return;
    }

    cout << "<ERROR> The same ID already exists." << endl;
}

void StudentManageSystem::modifyStudent(MyLinkedList<AdStudent>& students, const string& inputStudent)
{
    AdStudent* findStudent = students.find(inputStudent);

    if (findStudent != nullptr)
    {
        cout << "Current: ";
        findStudent->printInfo();
        cout << '\n';

        findStudent->printModifyPrompt();

        string line;
        getline(cin >> ws, line);
        MyArrayList<string>* parts = split(line);
        findStudent->modify(*parts);

        AdStudent* modifiedStudent = findStudent->clone();

        students.deleteNode(findStudent->getPhoneNumber());

        students.sortedInsert(modifiedStudent);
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

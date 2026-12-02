//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_STUDENTMANAGESYSTEM_H
#define CPP_HOMEWORK_STUDENTMANAGESYSTEM_H
#include "AdStudent.h"
#include "MyLinkedList.h"
using namespace std;

class StudentManageSystem
{
    void viewAll(MyLinkedList<AdStudent>& students);
    void searchStudent(MyLinkedList<AdStudent>& students, const string& inputCourse);
    void insertStudent(MyLinkedList<AdStudent>& students, AdStudent* inputStudent);
    void modifyStudent(MyLinkedList<AdStudent>& students);
    void deleteStudent(MyLinkedList<AdStudent>& students, const string& input);
    void exitProgram(MyLinkedList<AdStudent>& students, const string& fileName);

public:
    StudentManageSystem() = default;
    ~StudentManageSystem() = default;

    void run(int argc, char *argv[]);
    void initializeProgram(int argc, char *argv[], MyLinkedList<AdStudent>& students);
    AdStudent* parse(string line);
};


#endif //CPP_HOMEWORK_STUDENTMANAGESYSTEM_H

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
public:
    StudentManageSystem() = default;
    ~StudentManageSystem() = default;

    void run(int argc, char *argv[]);
    void initializeProgram(int argc, char *argv[], MyLinkedList<AdStudent>& students);
    AdStudent* parse(string line);
};


#endif //CPP_HOMEWORK_STUDENTMANAGESYSTEM_H

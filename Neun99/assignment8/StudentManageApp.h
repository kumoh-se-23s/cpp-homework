#pragma once
#include <iostream>
#include <fstream>
#include "MyLinkedList.hpp"
#include "AdStudent.h"

class StudentManageApp {
public:
    void run(const char* file);
private:
    bool isRunning;
    MyLinkedList<AdStudent> list;
    const MyString GIFTED = "Gifted";
    const MyString LIFELONG = "LifeLong";
    const MyString EMPLOYEE_EDU = "EmployeeEdu";
    const MyString SHORT_TERM_EDU = "ShortTermEdu";

    void readfile(const char* file);
    void savefile(const char* file);

    static void printMenu();
    void handleInput(int input, const char* file);

    void viewAll() const;
    void search() const;
    void insert();
    void modify();
    void remove();
    void exit(const char* file);

    AdStudent* createStudentWithFile(ifstream& in);
    AdStudent* createStudentWithInput();
};
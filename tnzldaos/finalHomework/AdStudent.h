#pragma once
#include <string>
using namespace std;

class AdStudent {
    int id;
    string name;
    string course;
    string phoneNumber;

public:
    virtual ~AdStudent() = default;

    AdStudent(int id, string name, string course, string phoneNumber)
    : id(id), name(name), course(course),phoneNumber(phoneNumber) {}

    int getId() const;
    string getName() const;
    string getCourse() const;
    string getPhoneNumber() const;

    virtual void printInfo() const = 0;
};

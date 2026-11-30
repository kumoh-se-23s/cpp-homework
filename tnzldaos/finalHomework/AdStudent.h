#pragma once
#include <string>
using namespace std;

class AdStudent {
    int id;
    string name;
    string course;
    string phoneNumber;

public:
    AdStudent(int id, string name, string course, string phoneNumber)
    : id(id), name(name), course(course),phoneNumber(phoneNumber) {}

    int getId() const;
    string getName() const;
    string getCourse() const;
    string getPhoneNumber() const;

    int compareByName(const AdStudent& student) const;
    bool isSameCourse(const AdStudent& student) const;
    bool isSameId(const AdStudent& student) const;
    int compareByPhoneNumber(const AdStudent& student) const;


    virtual void printInfo() = 0;
};

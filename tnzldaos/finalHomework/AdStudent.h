#pragma once
#include <string>
using namespace std;

class AdStudent {
    string name;
    string course;
    string phoneNumber;

public:
    virtual ~AdStudent() = default;

    AdStudent(string name, string course, string phoneNumber)
    : name(name), course(course), phoneNumber(phoneNumber) {}

    virtual string getId() const = 0;
    string getName() const;
    string getCourse() const;
    string getPhoneNumber() const;

    virtual bool operator==(const string& input) const = 0;
    virtual bool operator> (const AdStudent& adStudent) const = 0;
    virtual bool operator<(const AdStudent& adStudent) const = 0;

    virtual void printInfo() const = 0;
};

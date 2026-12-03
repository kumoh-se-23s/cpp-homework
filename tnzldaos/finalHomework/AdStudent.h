#pragma once
#include <string>
#include "MyArrayList.h"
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
    void setCourse(const string& course);
    void setPhoneNumber(const string& phoneNumber);
    virtual void printModifyPrompt() const = 0;

    virtual bool operator==(const string& input) const = 0;
    virtual bool operator> (const AdStudent& adStudent) const = 0;
    virtual bool operator<(const AdStudent& adStudent) const = 0;

    virtual void modify(MyArrayList<string>& parts) = 0;
    virtual AdStudent* clone() const = 0;

    virtual void printType() const = 0;
    virtual void printInfo() const = 0;
    virtual string writeTo() const = 0;
};

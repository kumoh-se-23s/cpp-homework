#include <iostream>
#include "EmployeeEdu.h"

int EmployeeEdu::lastId = 0;

string EmployeeEdu::generateId()
{
    lastId++;
    string number = to_string(lastId);

    return "E" + string(5 - number.size(), '0') + number;
}

EmployeeEdu::EmployeeEdu(string id, string name, string course, string phoneNumber, string companyName,
                         string position) : AdStudent(name, course, phoneNumber)
{
    this->id = id;
    this->companyName = companyName;
    this->position = position;

    lastId = lastId > stoi(id.substr(1)) ? lastId : stoi(id.substr(1));
}

EmployeeEdu::EmployeeEdu(string name, string course, string phoneNumber, string companyName,
                         string position) : AdStudent(name, course, phoneNumber)
{
    this->id = this->id = generateId();
    this->companyName = companyName;
    this->position = position;
}

string EmployeeEdu::getId() const
{
    return id;
}

string EmployeeEdu::getCompanyName()
{
    return companyName;
}

string EmployeeEdu::getPosition()
{
    return position;
}

void EmployeeEdu::setCompanyName(const string& companyName)
{
    this->companyName = companyName;
}

void EmployeeEdu::setPosition(const string& position)
{
    this->position = position;
}

void EmployeeEdu::modify(MyArrayList<string>& parts)
{
    setCompanyName(parts.get(0));
    setPosition(parts.get(1));
    setCourse(parts.get(2));
    setPhoneNumber(parts.get(3));
}

EmployeeEdu* EmployeeEdu::clone() const
{
    return new EmployeeEdu(*this);
}

void EmployeeEdu::printModifyPrompt() const
{
    cout << "Input Modified Info with Company Position Course Tel\n";
}

void EmployeeEdu::printType() const
{
    cout << "[EmployeeEdu]";
}

void EmployeeEdu::printInfo() const
{
    cout << "[EmployeeEdu] " << getName() << "(" << getId() << ") "
        << companyName << " " << position << " "
        << getCourse() << " " << getPhoneNumber();
}

string EmployeeEdu::writeTo() const {
    return "EmployeeEdu " + id + " " + getName() + " " + companyName + " "
         + position + " " + getCourse() + " " + getPhoneNumber();
}

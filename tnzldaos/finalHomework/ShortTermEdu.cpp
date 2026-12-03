#include <iostream>
#include "ShortTermEdu.h"

#include "EmployeeEdu.h"

int ShortTermEdu::lastId = 0;

string ShortTermEdu::generateId()
{
    lastId++;
    string number = to_string(lastId);

    return "S" + string(5 - number.size(), '0') + number;
}

ShortTermEdu::ShortTermEdu(string id, string name, string course, string phoneNumber, string programDepartment) : AdStudent(name, course, phoneNumber) {
    this->id = id;
    this->programDepartment = programDepartment;

    lastId = lastId > stoi(id.substr(1)) ? lastId : stoi(id.substr(1));
}

ShortTermEdu::ShortTermEdu(string name, string course, string phoneNumber,string programDepartment): AdStudent(name, course, phoneNumber)
{
    this->id = generateId();
    this->programDepartment = programDepartment;
}

string ShortTermEdu::getId() const {
    return id;
}

string ShortTermEdu::getProgramDepartment() {
    return programDepartment;
}

void ShortTermEdu::setProgramDepartment(const string& programDepartment) {
    this->programDepartment = programDepartment;
}

void ShortTermEdu::modify(MyArrayList<string>& parts)
{
    setCourse(parts.get(0));
    setProgramDepartment(parts.get(1));
    setPhoneNumber(parts.get(2));
}

ShortTermEdu* ShortTermEdu::clone() const
{
    return new ShortTermEdu(*this);
}

void ShortTermEdu::printModifyPrompt() const
{
    cout << "Input Modified Info with Course Dept Tel\n";
}

void ShortTermEdu::printType() const
{
    cout << "[ShortTermEdu]";
}

void ShortTermEdu::printInfo() const
{
    cout << "[ShortTermEdu] " << getName() << "(" << getId() << ") "
         << getCourse() << " " << programDepartment << " "
         << getPhoneNumber();
}

string ShortTermEdu::writeTo() const {
    return "ShortTermEdu " + id + " " + getName() + " " + getCourse() + " "
         + programDepartment + " " + getPhoneNumber();
}

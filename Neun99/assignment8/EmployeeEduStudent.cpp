#include "EmployeeEduStudent.h"

int EmployeeEduStudent::keyValue = 0;

EmployeeEduStudent::EmployeeEduStudent(const MyString &key, const MyString &name,
                                       const MyString &companyName, const MyString &position,
                                       const MyString &course, const MyString &tel): AdStudent(name, course, tel) {
    this->key = key;
    this->position = position;
    this->companyName = companyName;
}

const MyString &EmployeeEduStudent::getKey() const {
    return key;
}

MyString EmployeeEduStudent::toStringForPrint() const {
    MyString result = "[EmployeeEdu] ";
    result += getName() + "(" + key + ") " + companyName + " " + position + " " + getCourse() + " " + getTel();
    return result;
}

MyString EmployeeEduStudent::toStringForSave() const {
    MyString result = "EmployeeEdu ";
    result += key + " " + getName() + " " + companyName + " " + position + " " + getCourse() + " " + getTel();
    return result;
}

AdStudent *EmployeeEduStudent::clone() const {
    AdStudent* newStudent = new EmployeeEduStudent(key, getName(), companyName, position, getCourse(), getTel());
    return newStudent;
}

MyString EmployeeEduStudent::getModifyMessage() const {
    return MyString("Input Modified Info with Company Position Course Tel");
}

void EmployeeEduStudent::modify(istream& in) {
    MyString newCourse, newTel;
    in >> companyName >> position >> newCourse >> newTel;
    setCourse(newCourse);
    setTel(newTel);
}

MyString EmployeeEduStudent::getNextKey() {
    MyString key = MyString(6);
    key += "E";
    key += itos(++keyValue).padding(5, '0');
    return key;
}

void EmployeeEduStudent::updateKey(const MyString &key) {
    int num = stoi(key, 1);
    if (keyValue < num)
        keyValue = num;
}

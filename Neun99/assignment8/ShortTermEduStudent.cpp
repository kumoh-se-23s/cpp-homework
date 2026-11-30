#include "ShortTermEduStudent.h"

int ShortTermEduStudent::keyValue = 0;

ShortTermEduStudent::ShortTermEduStudent(const MyString &key, const MyString &name, const MyString &course,
                                         const MyString &department, const MyString &tel) : AdStudent(name, course, tel) {
    this->key = key;
    this->department = department;
}

const MyString &ShortTermEduStudent::getKey() const {
    return key;
}

MyString ShortTermEduStudent::toStringForPrint() const {
    MyString result = "[ShortTermEdu] ";
    result += getName() + "(" + key + ") " + getCourse() + " " + department + " " + getTel();
    return result;
}

MyString ShortTermEduStudent::toStringForSave() const {
    MyString result = "ShortTermEdu ";
    result += key + " " + getName() + " " + getCourse() + " " + department + " " + getTel();
    return result;
}

AdStudent *ShortTermEduStudent::clone() const {
    AdStudent* newStudent = new ShortTermEduStudent(key, getName(), getCourse(), department, getTel());
    return newStudent;
}

MyString ShortTermEduStudent::getModifyMessage() const {
    MyString result = "Input Modified Info with Course Dept Tel";
    return result;
}

void ShortTermEduStudent::modify(istream& in) {
    MyString newCourse, newTel;
    in >> newCourse >> department >> newTel;
    setCourse(newCourse);
    setTel(newTel);
}
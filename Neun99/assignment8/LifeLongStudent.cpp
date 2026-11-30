#include "LifeLongStudent.h"

LifeLongStudent::LifeLongStudent(const MyString &key, const MyString &name,
                                 const MyString &course, int bill,
                                 const MyString &tel) : AdStudent(name, course, tel) {
    this->key = key;
    this->bill = bill;
}

const MyString &LifeLongStudent::getKey() const {
    return key;
}

MyString LifeLongStudent::toStringForPrint() const {
    MyString result = "[LifeLong] ";
    result += getName() + "(" + key + ") " + getCourse() + " " + itos(bill) + " " + getTel();
    return result;
}

MyString LifeLongStudent::toStringForSave() const {
    MyString result = "LifeLong ";
    result += key + " " + getName() + " " + getCourse() + " " + itos(bill) + " " + getTel();
    return result;
}

AdStudent *LifeLongStudent::clone() const {
    AdStudent* newStudent = new LifeLongStudent(key, getName(), getCourse(), bill, getTel());
    return newStudent;
}

MyString LifeLongStudent::getModifyMessage() const {
    MyString result = "Input Modified Info with Course Amount Tel";
    return result;
}

void LifeLongStudent::modify(istream& in) {
    MyString newCourse, newTel;
    in >> newCourse >> bill >> newTel;
    setCourse(newCourse);
    setTel(newTel);
}
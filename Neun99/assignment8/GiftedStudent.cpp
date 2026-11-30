#include "GiftedStudent.h"

GiftedStudent::GiftedStudent(const MyString &key, const MyString &name, const MyString &middleSchoolName,
                             const MyString &course, const MyString &tel,
                             const MyString &parentName, const MyString &parentTel) : AdStudent(name, course, tel) {
    this->key = key;
    this->middleSchoolName = middleSchoolName;
    this->parentName = parentName;
    this->parentTel = parentTel;
}

const MyString &GiftedStudent::getKey() const {
    return key;
}

MyString GiftedStudent::toStringForPrint() const {
    MyString result = "[Gifted] ";
    result += getName() + "(" + key + ") " + middleSchoolName + " " + getCourse() + " " + getTel() + " ";
    result += parentName + "(" + parentTel + ")";
    return result;
}

MyString GiftedStudent::toStringForSave() const {
    MyString result = "Gifted ";
    result += key + " " + getName() + " " + middleSchoolName + " " + getCourse() + " " + getTel() + " ";
    result += parentName + " " + parentTel;
    return result;
}

AdStudent *GiftedStudent::clone() const {
    AdStudent* newStudent = new GiftedStudent(key, getName(), middleSchoolName, getCourse(), getTel(), parentName, parentTel);
    return newStudent;
}

MyString GiftedStudent::getModifyMessage() const {
    MyString result = "Input Modified Info with School Course Tel ParentName ParentTel";
    return result;
}

void GiftedStudent::modify(istream& in) {
    MyString newCourse, newTel;
    in >> middleSchoolName >> newCourse >> newTel >> parentName >> parentTel;
    setCourse(newCourse);
    setTel(newTel);
}


#include "LifeLong.h"

#include "StudentFormatter.h"


LifeLong::LifeLong(const MyArrayList<MyString> &input) : AdStudent(input.at(1), input.at(2), input.at(4)) {
    this->studentId = input.at(0);
    this->tutionFee = stoi(input.at(3),0, 10);
}

const MyString& LifeLong::getStudentId() const {
    return studentId;
}

int LifeLong::getTutionFee() const {
    return tutionFee;
}

bool LifeLong::operator==(const AdStudent &other) const {
    return this->studentId == other.getStudentId() && this->getStudentTel() == other.getStudentTel();
}

bool LifeLong::operator!=(const AdStudent &other) const {
    return !(*this == other);
}

bool LifeLong::operator==(const MyString &studentKey) const {
    return (AdStudent::operator==(studentKey) || this->studentId == studentKey);
}

bool LifeLong::operator!=(const MyString &studentKey) const {
    return !(*this == studentKey);
}

MyString LifeLong::toFileString() const {
    return StudentFormatter::toFileString(*this);
}

MyString LifeLong::toString() const {
    return StudentFormatter::toPrintString(*this);
}

int LifeLong::getInsertFieldCount() {
    return LIFE_LONG_COLUMN;
}

int LifeLong::getUpdateFieldCount() {
    return LIFE_LONG_COLUMN - 2;
}

MyString LifeLong::getUpdateMessage() {
    return MyString("Input Modified Info with Course Amount Tel\n");
}

void LifeLong::update(const MyArrayList<MyString> &input) {
    this->setCourse(input.at(0));
    this->tutionFee = stoi(input.at(1),0, 10);
    this->setStudentTel(input.at(2));
}

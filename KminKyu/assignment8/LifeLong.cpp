#include "LifeLong.h"

#include "StudentFormatter.h"


LifeLong::LifeLong(const MyArrayList<MyString> &input) : AdStudent(input.at(1), input.at(2), input.at(4)) {
    if (input.getSize() != LIFE_LONG_COLUMN) {
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = input.at(0);
    this->tutionFee = stoi(input.at(3),0, 10);
}

LifeLong::LifeLong(const MyString &studentId, const MyArrayList<MyString> &input) : AdStudent(input.at(0), input.at(1), input.at(3)) {
    if (input.getSize() != LIFE_LONG_COLUMN - 1) {
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = studentId;
    this->tutionFee = stoi(input.at(2),0, 10);
}

const MyString& LifeLong::getStudentId() const {
    return studentId;
}

int LifeLong::getTutionFee() const {
    return tutionFee;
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

AdStudent *LifeLong::clone() const {
    return new LifeLong(*this);
}

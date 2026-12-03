#include "Gifted.h"

#include "StudentFormatter.h"

Gifted::Gifted(const MyArrayList<MyString> &input) : AdStudent(input.at(1), input.at(3), input.at(4)) {
    if (input.getSize() != GIFTED_COLUMN) {
        std::cout << "error";
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = input.at(0);
    this->middleSchoolName = input.at(2);
    this->parentName = input.at(5);
    this->parentTel = input.at(6);
}

Gifted::Gifted(const MyString &studentId, const MyArrayList<MyString> &input) : AdStudent(input.at(0), input.at(2), input.at(3)) {
    if (input.getSize() != GIFTED_COLUMN - 1) {
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = studentId;
    this->middleSchoolName = input.at(1);
    this->parentName = input.at(4);
    this->parentTel = input.at(5);
}

const MyString& Gifted::getStudentId() const {
    return studentId;
}

const MyString& Gifted::getMiddleSchoolName() const {
    return middleSchoolName;
}

const MyString& Gifted::getParentName() const {
    return parentName;
}

const MyString& Gifted::getParentTel() const {
    return parentTel;
}

MyString Gifted::toFileString() const {
    return StudentFormatter::toFileString(*this);
}

MyString Gifted::toString() const {
    return StudentFormatter::toPrintString(*this);
}

int Gifted::getInsertFieldCount() {
    return GIFTED_COLUMN;
}

int Gifted::getUpdateFieldCount() {
    return GIFTED_COLUMN - 2;
}

MyString Gifted::getUpdateMessage() {
    return MyString("Input Modified Info with School Course Tel ParentName ParentTel\n");
}

void Gifted::update(const MyArrayList<MyString> &input) {
    this->middleSchoolName = input.at(0);
    this->setCourse(input.at(1));
    this->setStudentTel(input.at(2));
    this->parentName = input.at(3);
    this->parentTel = input.at(4);
}

AdStudent *Gifted::clone() const {
    return new Gifted(*this);
}

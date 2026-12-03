#include<iostream>
#include "ShortTermEdu.h"

#include "StudentFormatter.h"

int ShortTermEdu::LAST_STUDENT_ID = 0;

ShortTermEdu::ShortTermEdu(const MyArrayList<MyString> &input) : AdStudent(input.at(0), input.at(1), input.at(3)) {
    if (input.getSize() != SHORT_TERM_EDU_COLUMN) {
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = "S";
    MyString stringValue = MyString::integerToString(++LAST_STUDENT_ID);

    for (int i = stringValue.length(); i < MAX_STUDENT_ID_SIZE; ++i) {
        studentId.append("0");
    }
    this->studentId.append(stringValue);
    
    this->department = input.at(2);
}

ShortTermEdu::ShortTermEdu(const MyString &studentId, const MyArrayList<MyString> &input) : AdStudent(input.at(0), input.at(1), input.at(3)) {
    if (input.getSize() != SHORT_TERM_EDU_COLUMN) {
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = studentId;
    int studentIdValue = stoi(studentId, 1, 10);
    LAST_STUDENT_ID = std::max(studentIdValue, LAST_STUDENT_ID);

    this->department = input.at(2);
}

const MyString& ShortTermEdu::getStudentId() const {
    return studentId;
}

const MyString& ShortTermEdu::getDepartment() const {
    return department;
}

MyString ShortTermEdu::toFileString() const {
    return StudentFormatter::toFileString(*this);
}

MyString ShortTermEdu::toString() const {
    return StudentFormatter::toPrintString(*this);
}

int ShortTermEdu::getInsertFieldCount() {
    return SHORT_TERM_EDU_COLUMN;
}

int ShortTermEdu::getUpdateFieldCount() {
    return SHORT_TERM_EDU_COLUMN - 1;
}

MyString ShortTermEdu::getUpdateMessage() {
    return MyString("Input Modified Info with Course Dept Tel\n");
}

void ShortTermEdu::update(const MyArrayList<MyString> &input) {
    this->setCourse(input.at(0));
    this->department = input.at(1);
    this->setStudentTel(input.at(2));
}

AdStudent *ShortTermEdu::clone() const {
    return new ShortTermEdu(*this);
}


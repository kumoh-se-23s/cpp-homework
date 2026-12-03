#include "EmployeeEdu.h"

#include "StudentFormatter.h"

int EmployeeEdu::LAST_STUDENT_ID = 0;

EmployeeEdu::EmployeeEdu(const MyArrayList<MyString> &input) : AdStudent(input.at(0), input.at(3), input.at(4)) {
    if (input.getSize() != EMPLOYEE_EDU_COLUMN) {
        std::cout << "error";
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = "E";

    MyString stringValue = MyString::integerToString(++LAST_STUDENT_ID);

    for (int i = stringValue.length(); i < MAX_STUDENT_ID_SIZE; ++i) {
        studentId.append("0");
    }

    this->studentId.append(stringValue);

    this->companyName = input.at(1);
    this->position = input.at(2);
}

EmployeeEdu::EmployeeEdu(const MyString &studentId, const MyArrayList<MyString> &input) : AdStudent(input.at(0), input.at(3), input.at(4)) {
    if (input.getSize() != EMPLOYEE_EDU_COLUMN) {
        throw std::logic_error("Many or Missing Column");
    }

    this->studentId = studentId;
    int studentIdValue = stoi(studentId, 1, 10);
    LAST_STUDENT_ID = std::max(studentIdValue, LAST_STUDENT_ID);

    this->companyName = input.at(1);
    this->position = input.at(2);
}

const MyString& EmployeeEdu::getStudentId() const {
    return studentId;
}

const MyString& EmployeeEdu::getCompanyName() const {
    return companyName;
}


const MyString& EmployeeEdu::getPosition() const {
    return position;
}

MyString EmployeeEdu::toFileString() const {
    return StudentFormatter::toFileString(*this);
}

MyString EmployeeEdu::toString() const {
    return StudentFormatter::toPrintString(*this);
}

int EmployeeEdu::getInsertFieldCount() {
    return EMPLOYEE_EDU_COLUMN;
}

int EmployeeEdu::getUpdateFieldCount() {
    return EMPLOYEE_EDU_COLUMN - 1;
}

MyString EmployeeEdu::getUpdateMessage() {
    return MyString("Input Modified Info with Company Position Course Tel\n");
}

void EmployeeEdu::update(const MyArrayList<MyString> &input) {
    this->companyName = input.at(0);
    this->position = input.at(1);
    this->setCourse(input.at(2));
    this->setStudentTel(input.at(3));
}

AdStudent *EmployeeEdu::clone() const {
    return new EmployeeEdu(*this);
}

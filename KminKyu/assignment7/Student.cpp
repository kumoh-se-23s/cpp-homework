#include <iostream>

#include "Student.h"
#include "OOldMyString.h"

int Student::getStudentId() const {
    return studentId;
}

const OOldMyString & Student::getStudentGroup() const {
    return studentGroup;
}

const OOldMyString & Student::getStudentName() const {
    return studentName;
}

bool Student::isGroupEmpty() const {
    return studentGroup == "-";
}

bool Student::operator==(const Student &otherStudent) const {
    return studentId == otherStudent.studentId;
}

bool Student::operator!=(const Student &otherStudent) const {
    return studentId != otherStudent.studentId;
}

bool Student::operator<(const Student &otherStudent) const {
    return studentId < otherStudent.studentId;
}

bool Student::operator>(const Student &otherStudent) const {
    return studentId > otherStudent.studentId;
}


bool Student::operator<=(const Student &otherStudent) const {
    return studentId <= otherStudent.studentId;
}
bool Student::operator>=(const Student &otherStudent) const {
    return studentId >= otherStudent.studentId;
}

OOldMyString Student::toString() const {
    OOldMyString result;
    result += OOldMyString::integerToString(studentId);

    result += " ";

    result += studentGroup;

    result += " ";

    result += studentName;

    return result;
}

std::ostream &operator<<(std::ostream &out, const Student &student) {
    out << student.getStudentId() << " " << student.getStudentName();
    return out;
}

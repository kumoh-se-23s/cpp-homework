#include "AdStudent.h"
#include <iostream>


AdStudent & AdStudent::operator=(AdStudent &&other) noexcept {
    if (this == &other)
        return *this;

    std::swap(studentName, other.studentName);
    std::swap(studentTel, other.studentTel);
    std::swap(course, other.course);
    return *this;
}

const MyString& AdStudent::getStudentTel() const {
    return studentTel;
}

const MyString& AdStudent::getStudentName() const {
    return studentName;
}

const MyString& AdStudent::getCourse() const {
    return course;
}

void AdStudent::setStudentTel(const MyString &tel) {
    this->studentTel = tel;
}

void AdStudent::setStudentName(const MyString &studentName) {
    this->studentName = studentName;
}

void AdStudent::setCourse(const MyString &course) {
    this->course = course;
}

int AdStudent::compareTo(const AdStudent &other) const {
    if (this->studentName > other.studentName) {
        return 1;
    } else if (this->studentName < other.studentName) {
        return -1;
    }

    if (this->studentTel > other.studentTel) {
        return 1;
    } else if (this->studentTel < other.studentTel) {
        return -1;
    }
    return 0;
}

bool AdStudent::operator<(const AdStudent& other) const {
    return compareTo(other) < 0;
}

bool AdStudent::operator==(const AdStudent &other) const {
    return this->getStudentId() == other.getStudentId() || this->studentTel == other.getStudentTel();
}

bool AdStudent::operator!=(const AdStudent &other) const {
    return !(*this == other);
}

bool AdStudent::operator>(const AdStudent &other) const {
    return compareTo(other) > 0;
}

bool AdStudent::operator<=(const AdStudent &other) const {
    return compareTo(other) <= 0;
}

bool AdStudent::operator>=(const AdStudent &other) const {
    return compareTo(other) >= 0;
}

bool AdStudent::operator==(const MyString& studentKey) const {
    return this->getStudentId() == studentKey || this->studentTel == studentKey;
}

bool AdStudent::operator!=(const MyString& studentKey) const {
    return !(*this == studentKey);
}

std::ostream &operator<<(std::ostream &out, const AdStudent &student) {
    out << student.toString();
    return out;
}
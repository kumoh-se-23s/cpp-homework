#pragma once
#include <iostream>
#include "MyString.h"

class AdStudent {
    MyString studentName;
    MyString course;
    MyString studentTel;


public:
    AdStudent(const MyString& studentName, const MyString& course, const MyString& studentTel)
        : studentName(studentName),
        course(course),
        studentTel(studentTel) {}

    AdStudent(const AdStudent &other) = default;

    AdStudent(AdStudent &&other) noexcept
        : studentName(std::move(other.studentName)),
        course(std::move(other.course)),
        studentTel(std::move(other.studentTel)) {}

    virtual ~AdStudent() = default;

    AdStudent &operator=(AdStudent &&other) noexcept;

    AdStudent &operator=(const AdStudent &other) = default;

    const MyString& getStudentTel() const;

    const MyString& getStudentName() const;

    const MyString& getCourse() const;

    void setStudentTel(const MyString& tel);

    void setStudentName(const MyString& studentName);

    void setCourse(const MyString& course);

    //AdStudent에서도 학번을 가져올 수 있도록 하는 메소드
    virtual const MyString& getStudentId() const = 0;

    //정렬용 오버로딩
    bool operator>(const AdStudent& other) const;
    bool operator<(const AdStudent& other) const;
    bool operator<=(const AdStudent& other) const;
    bool operator>=(const AdStudent& other) const;


    //student 키값 비교용 오버로딩
    bool operator==(const AdStudent& other) const;

    bool operator!=(const AdStudent& other)const;

    bool operator==(const MyString& studentKey) const;

    bool operator!=(const MyString& studentKey) const;

    //파일 출력시 사용하는 메소드
    virtual MyString toFileString() const = 0;

    //콘솔 출력시 사용하는 메소드
    virtual MyString toString() const = 0;

    //Insert 연산 시 필요한 필드의 개수를 가져오는 메소드
    virtual int getInsertFieldCount() = 0;

    //Modify 연산 시 필요한 필드의 개수를 가져오는 메소드
    virtual int getUpdateFieldCount() = 0;

    //Modify 연산 시 출력할 메시지를 가져오는 메소드
    virtual MyString getUpdateMessage() = 0;

    //Modify 연산 시 사용하는 메소드 -> 이미 split 된 MyArrayList를 통해 업데이트
    virtual void update(const MyArrayList<MyString> &input) = 0;

    //Modify 연산 시 사용하는 clone 메소드
    virtual AdStudent* clone() const = 0;


private:
    int compareTo(const AdStudent& other) const;
};

std::ostream& operator<<(std::ostream& out, const AdStudent& student);

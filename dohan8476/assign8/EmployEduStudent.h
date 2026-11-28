#pragma once
#include "AdStudent.h"

//학번이 E로 시작!!
class EmployEduStudent : public AdStudent{
    static int nextID;
    MyString studentID;
    MyString companyName;
    MyString position;

    static MyString generateID();

    public:
        EmployEduStudent();
        //file 읽을 때 사용
        EmployEduStudent(const MyString& studentID, const MyString& studentName, const MyString& companyName,
                     const MyString& position, const MyString& course, const MyString& phoneNumber);
        //insert 등 console에서 생성때 사용
        EmployEduStudent(const MyString& studentName, const MyString& companyName,
                 const MyString& position, const MyString& course, const MyString& phoneNumber);
        ~EmployEduStudent() override;

        const MyString& getID() const override;
        void modify() override;
        MyString toString() const override;
        MyString toFileFormatString() const override;
};

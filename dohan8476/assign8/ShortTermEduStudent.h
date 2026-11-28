#pragma once
#include "AdStudent.h"

//학번이 S로 시작!!
class ShortTermEduStudent : public AdStudent {
    static int nextID;
    MyString studentID;
    MyString offerDepartment;

    static MyString generateID();

    public:
        ShortTermEduStudent();
        //file 읽을 때 사용
        ShortTermEduStudent(const MyString& studentID, const MyString& studentName, const MyString& course,
                        const MyString& offerDepartment, const MyString& phoneNumber);
        //insert 등 console에서 생성때 사용
        ShortTermEduStudent(const MyString& studentName, const MyString& course,
                        const MyString& offerDepartment, const MyString& phoneNumber);

        ~ShortTermEduStudent() override;

        const MyString& getID() const override;
        void modify() override;
        MyString toString() const override;
        MyString toFileFormatString() const override;
};



#pragma once
#include "AdStudent.h"

class EmployeeEduStudent : public AdStudent {
public:
    //생성자
    EmployeeEduStudent(const MyString& key, const MyString& name, const MyString& companyName,
        const MyString& position, const MyString& course, const MyString& tel);

    //getter
    const MyString& getKey() const override;

    //기능
    MyString toStringForPrint() const override;
    MyString toStringForSave() const override;
    AdStudent* clone() const override;
    MyString getModifyMessage() const override;
    void modify(istream& in) override;

    static MyString getNextKey();
    static void updateKey(const MyString& key);
private:
    static int keyValue; //E 뒤 키값

    MyString key;
    MyString companyName;
    MyString position;
};

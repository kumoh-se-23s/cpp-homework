#pragma once
#include "AdStudent.h"

class EmployeeEduStudent : public AdStudent {
public:
    static int keyValue;

    EmployeeEduStudent(const MyString& key, const MyString& name, const MyString& companyName,
        const MyString& position, const MyString& course, const MyString& tel);

    const MyString &getKey() const override;

    MyString toStringForPrint() const override;
    MyString toStringForSave() const override;
    AdStudent *clone() const override;
    MyString getModifyMessage() const override;
    void modify(istream& in) override;
private:
    MyString key;
    MyString companyName;
    MyString position;
};

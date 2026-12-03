#pragma once
#include "AdStudent.h"

class EmployeeEdu : public AdStudent {

    MyString studentId;
    MyString companyName;
    MyString position;

    static int LAST_STUDENT_ID;

    static constexpr int MAX_STUDENT_ID_SIZE = 5;

    constexpr static int EMPLOYEE_EDU_COLUMN = 5;

public:

    EmployeeEdu(const MyArrayList<MyString>& input);

    EmployeeEdu(const MyString &studentId, const MyArrayList<MyString> &input);

    ~EmployeeEdu() override = default;

    const MyString& getStudentId() const override;

    const MyString& getCompanyName() const;

    const MyString& getPosition() const;

    MyString toFileString() const override;

    MyString toString() const override;

    int getInsertFieldCount() override;

    int getUpdateFieldCount() override;

    MyString getUpdateMessage() override;

    void update(const MyArrayList<MyString> &input) override;

    AdStudent *clone() const override;
};



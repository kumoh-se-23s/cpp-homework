#pragma once
#include "AdStudent.h"

class ShortTermEdu : public AdStudent {
    MyString studentId;
    MyString department;

    static int LAST_STUDENT_ID;

    static constexpr int MAX_STUDENT_ID_SIZE = 5;

    constexpr static int SHORT_TERM_EDU_COLUMN = 4;

public:
    ShortTermEdu(const MyArrayList<MyString>& input);

    ShortTermEdu(const MyString &studentId, const MyArrayList<MyString> &input);

    ~ShortTermEdu() override = default;

    const MyString& getStudentId() const override;

    const MyString& getDepartment() const;

    MyString toFileString() const override;

    MyString toString() const override;

    int getInsertFieldCount() override;

    int getUpdateFieldCount() override;

    MyString getUpdateMessage() override;

    void update(const MyArrayList<MyString> &input) override;

    AdStudent *clone() const override;
};





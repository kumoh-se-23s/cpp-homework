#pragma once
#include "AdStudent.h"
#include "EmployeeEdu.h"
#include "Gifted.h"
#include "LifeLong.h"
#include "MyString.h"
#include "ShortTermEdu.h"

class StudentFormatter {
public:

    //각 메소드 별 파일출력, 콘솔 출력 구현 (비지터 패턴 사용)

    static MyString toPrintString(const AdStudent& adStudent);
    static MyString toFileString(const AdStudent& adStudent);

    static MyString toPrintString(const EmployeeEdu& employeeEdu);
    static MyString toFileString(const EmployeeEdu& employeeEdu);

    static MyString toPrintString(const ShortTermEdu& shortTermEdu);
    static MyString toFileString(const ShortTermEdu& shortTermEdu);

    static MyString toPrintString(const LifeLong& lifeLong);
    static MyString toFileString(const LifeLong& lifeLong);

    static MyString toPrintString(const Gifted& gifted);
    static MyString toFileString(const Gifted& gifted);
};

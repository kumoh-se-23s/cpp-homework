#include "StudentFormatter.h"

MyString StudentFormatter::toPrintString(const AdStudent &adStudent) {
    MyString result;
    result += "[AdStudent] ";
    result += adStudent.getStudentName();
    result += "(";
    result += adStudent.getStudentId();
    result += ") ";
    result += adStudent.getCourse();
    result += " ";
    result += adStudent.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toFileString(const AdStudent &adStudent) {
    MyString result;
    result += "AdStudent ";
    result += adStudent.getStudentId();
    result += " ";
    result += adStudent.getStudentName();
    result += " ";
    result += adStudent.getCourse();
    result += " ";
    result += adStudent.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toPrintString(const EmployeeEdu &employeeEdu) {
    MyString result;
    result += "[EmployeeEdu] ";
    result += employeeEdu.getStudentName();
    result += "(";
    result += employeeEdu.getStudentId();
    result += ") ";
    result += employeeEdu.getCompanyName();
    result += " ";
    result += employeeEdu.getPosition();
    result += " ";
    result += employeeEdu.getCourse();
    result += " ";
    result += employeeEdu.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toFileString(const EmployeeEdu &employeeEdu) {
    MyString result;

    result += "EmployeeEdu ";
    result += employeeEdu.getStudentId();
    result += " ";
    result += employeeEdu.getStudentName();
    result += " ";
    result += employeeEdu.getCompanyName();
    result += " ";
    result += employeeEdu.getPosition();
    result += " ";
    result += employeeEdu.getCourse();
    result += " ";
    result += employeeEdu.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toPrintString(const ShortTermEdu &shortTermEdu) {
    MyString result;

    result += "[ShortTermEdu] ";
    result += shortTermEdu.getStudentName();
    result += "(";
    result += shortTermEdu.getStudentId();
    result += ") ";
    result += shortTermEdu.getCourse();
    result += " ";
    result += shortTermEdu.getDepartment();
    result += " ";
    result += shortTermEdu.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toFileString(const ShortTermEdu &shortTermEdu) {
    MyString result;

    result += "ShortTermEdu ";
    result += shortTermEdu.getStudentId();
    result += " ";
    result += shortTermEdu.getStudentName();
    result += " ";
    result += shortTermEdu.getCourse();
    result += " ";
    result += shortTermEdu.getDepartment();
    result += " ";
    result += shortTermEdu.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toPrintString(const LifeLong &lifeLong) {
    MyString result;

    result +=  "[LifeLong] ";
    result += lifeLong.getStudentName();
    result += "(";
    result += lifeLong.getStudentId();
    result += ") ";
    result += lifeLong.getCourse();
    result += " ";
    result += MyString::integerToString(lifeLong.getTutionFee());
    result += " ";
    result += lifeLong.getStudentTel();
    result += "\n";

    return result;

}

MyString StudentFormatter::toFileString(const LifeLong &lifeLong) {
    MyString result;

    result +=  "LifeLong ";
    result += lifeLong.getStudentId();
    result += " ";
    result += lifeLong.getStudentName();
    result += " ";
    result += lifeLong.getCourse();
    result += " ";
    result += MyString::integerToString(lifeLong.getTutionFee());
    result += " ";
    result += lifeLong.getStudentTel();
    result += "\n";

    return result;
}

MyString StudentFormatter::toPrintString(const Gifted &gifted) {
    MyString result;
    result += "[Gifted] ";
    result += gifted.getStudentName();
    result += "(";
    result += gifted.getStudentId();
    result += ") ";
    result += gifted.getMiddleSchoolName();
    result += " ";
    result += gifted.getCourse();
    result += " ";
    result += gifted.getStudentTel();
    result += " ";
    result += gifted.getParentName();
    result += "(";
    result += gifted.getParentTel();
    result += ")\n";

    return result;

}

MyString StudentFormatter::toFileString(const Gifted &gifted) {
    MyString result;

    result += "Gifted ";
    result += gifted.getStudentId();
    result += " ";
    result += gifted.getStudentName();
    result += " ";
    result += gifted.getMiddleSchoolName();
    result += " ";
    result += gifted.getCourse();
    result += " ";
    result += gifted.getStudentTel();
    result += " ";
    result += gifted.getParentName();
    result += " ";
    result += gifted.getParentTel();
    result += "\n";

    return result;
}

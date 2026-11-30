//
// Created by 김지환 on 11/24/26.
//

#include "ShortTermEdu.h"

ShortTermEdu::ShortTermEdu(int id, string name, string course, string phoneNumber, string programDepartment) : AdStudent(id, name, course, phoneNumber) {
    this->programDepartment = programDepartment;
}

string ShortTermEdu::getProgramDepartment() {
    return programDepartment;
}

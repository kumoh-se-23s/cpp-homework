//
// Created by 김지환 on 11/24/26.
//

#include "EmployeeEdu.h"

EmployeeEdu::EmployeeEdu(int id,string name,string course,string phoneNumber, string companyName, string position) : AdStudent(id,name,course,phoneNumber){
    this->companyName = companyName;
    this->position = position;
}

string EmployeeEdu::getCompanyName() {
    return companyName;
}

string EmployeeEdu::getPosition() {
    return position;
}
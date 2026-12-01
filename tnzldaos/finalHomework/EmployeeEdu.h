//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_EMPLOYEEEDU_H
#define CPP_HOMEWORK_EMPLOYEEEDU_H
#include "AdStudent.h"


class EmployeeEdu : public AdStudent {
    string companyName;
    string position;

public:
    EmployeeEdu(int id,string name,string course,string phoneNumber, string companyName, string position);

    ~EmployeeEdu() = default;

    string getCompanyName();
    string getPosition();

    void printInfo() const override;
};


#endif //CPP_HOMEWORK_EMPLOYEEEDU_H

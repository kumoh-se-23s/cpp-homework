//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_EMPLOYEEEDU_H
#define CPP_HOMEWORK_EMPLOYEEEDU_H
#include "AdStudent.h"


class EmployeeEdu : public AdStudent {
    string id;
    string companyName;
    string position;

public:
    EmployeeEdu(string id,string name,string course,string phoneNumber, string companyName, string position);

    ~EmployeeEdu() = default;

    string getId() const override;
    string getCompanyName();
    string getPosition();

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void printInfo() const override;
};


#endif //CPP_HOMEWORK_EMPLOYEEEDU_H

#ifndef CPP_HOMEWORK_EMPLOYEEEDU_H
#define CPP_HOMEWORK_EMPLOYEEEDU_H
#include "AdStudent.h"


class EmployeeEdu : public AdStudent {
    static int lastId;

    string id;
    string companyName;
    string position;

    string generateId();

public:
    EmployeeEdu(string id,string name,string course,string phoneNumber, string companyName, string position);
    EmployeeEdu(string name,string course,string phoneNumber, string companyName, string position);

    ~EmployeeEdu() = default;

    string getId() const override;
    string getCompanyName();
    string getPosition();
    void setCompanyName(const string& companyName);
    void setPosition(const string& position);

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void modify(MyArrayList<string>& parts) override;
    EmployeeEdu* clone() const override;
    void printModifyPrompt() const override;
    void printType() const override;
    void printInfo() const override;
    string writeTo() const override;
};


#endif

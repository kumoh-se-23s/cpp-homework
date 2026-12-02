//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_SHORTTERMEDU_H
#define CPP_HOMEWORK_SHORTTERMEDU_H
#include "AdStudent.h"


class ShortTermEdu : public AdStudent {
    string id;
    string programDepartment;

public:
    ShortTermEdu(string id, string name, string course, string phoneNumber,string programDepartment);

    ~ShortTermEdu() = default;

    string getId() const override;
    string getProgramDepartment();

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void printInfo() const override;
};


#endif //CPP_HOMEWORK_SHORTTERMEDU_H

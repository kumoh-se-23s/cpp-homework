//
// Created by 김지환 on 11/24/26.
//

#ifndef CPP_HOMEWORK_SHORTTERMEDU_H
#define CPP_HOMEWORK_SHORTTERMEDU_H
#include "AdStudent.h"


class ShortTermEdu : public AdStudent {
    string programDepartment;

public:
    ShortTermEdu(int id, string name, string course, string phoneNumber,string programDepartment);

    ~ShortTermEdu() = default;

    string getProgramDepartment();

    void printInfo() const override;
};


#endif //CPP_HOMEWORK_SHORTTERMEDU_H

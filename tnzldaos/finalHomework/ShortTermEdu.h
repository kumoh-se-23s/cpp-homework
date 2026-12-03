#ifndef CPP_HOMEWORK_SHORTTERMEDU_H
#define CPP_HOMEWORK_SHORTTERMEDU_H
#include "AdStudent.h"


class ShortTermEdu : public AdStudent {
    static int lastId;

    string id;
    string programDepartment;

    string generateId();

public:
    ShortTermEdu(string id, string name, string course, string phoneNumber,string programDepartment);
    ShortTermEdu(string name, string course, string phoneNumber,string programDepartment);

    ~ShortTermEdu() = default;

    string getId() const override;
    string getProgramDepartment();
    void setProgramDepartment(const string& programDepartment);

    bool operator==(const string& input) const override;
    bool operator>(const AdStudent& adStudent) const override;
    bool operator<(const AdStudent& adStudent) const override;
    void modify(MyArrayList<string>& parts) override;
    ShortTermEdu* clone() const override;
    void printModifyPrompt() const override;
    void printType() const override;
    void printInfo() const override;
    string writeTo() const override;
};


#endif

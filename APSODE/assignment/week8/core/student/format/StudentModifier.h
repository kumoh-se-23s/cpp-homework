#ifndef STUDENTMODIFIER_H
#define STUDENTMODIFIER_H
#include <istream>
#include <ostream>
#include "../AdStudent.h"

class StudentModifier final : public StudentVisitor {
    std::istream &m_input_stream;
    std::ostream &m_output_stream;
    AdStudent *m_modified;

    public:
        StudentModifier(std::istream &input_stream, std::ostream &output_stream);


        void visit(const Gifted &student) override;

        void visit(const LifeLong &student) override;

        void visit(const EmployeeEdu &student) override;

        void visit(const ShortTermEdu &student) override;


        [[nodiscard]] AdStudent* modified() const;

    private:
        void guide(const char *fields) const;
};

#endif //STUDENTMODIFIER_H

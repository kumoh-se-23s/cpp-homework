#ifndef STUDENTPRINTER_H
#define STUDENTPRINTER_H
#include <ostream>
#include "../visitor/StudentVisitor.h"

class StudentPrinter final : public StudentVisitor {
    std::ostream &m_output_stream;

    public:
        explicit StudentPrinter(std::ostream &output_stream);


        void visit(const Gifted &student) override;

        void visit(const LifeLong &student) override;

        void visit(const EmployeeEdu &student) override;

        void visit(const ShortTermEdu &student) override;
};

#endif //STUDENTPRINTER_H

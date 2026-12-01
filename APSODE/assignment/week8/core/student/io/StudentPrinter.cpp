#include "StudentPrinter.h"
#include "../format/GiftedFormat.h"
#include "../format/LifeLongFormat.h"
#include "../format/EmployeeEduFormat.h"
#include "../format/ShortTermEduFormat.h"

StudentPrinter::StudentPrinter(std::ostream &output_stream)
    : m_output_stream(output_stream) {
}

void StudentPrinter::visit(const Gifted &student) {
    GiftedFormat::display(this->m_output_stream, student);
}

void StudentPrinter::visit(const LifeLong &student) {
    LifeLongFormat::display(this->m_output_stream, student);
}

void StudentPrinter::visit(const EmployeeEdu &student) {
    EmployeeEduFormat::display(this->m_output_stream, student);
}

void StudentPrinter::visit(const ShortTermEdu &student) {
    ShortTermEduFormat::display(this->m_output_stream, student);
}

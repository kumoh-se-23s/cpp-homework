#include "StudentModifier.h"
#include "GiftedFormat.h"
#include "LifeLongFormat.h"
#include "EmployeeEduFormat.h"
#include "ShortTermEduFormat.h"

StudentModifier::StudentModifier(std::istream &input_stream, std::ostream &output_stream)
    : m_input_stream(input_stream), m_output_stream(output_stream), m_modified(nullptr) {
}

void StudentModifier::visit(const Gifted &student) {
    this->guide(GiftedFormat::MODIFY_GUIDE);
    this->m_modified = GiftedFormat::modify(student, this->m_input_stream);
}

void StudentModifier::visit(const LifeLong &student) {
    this->guide(LifeLongFormat::MODIFY_GUIDE);
    this->m_modified = LifeLongFormat::modify(student, this->m_input_stream);
}

void StudentModifier::visit(const EmployeeEdu &student) {
    this->guide(EmployeeEduFormat::MODIFY_GUIDE);
    this->m_modified = EmployeeEduFormat::modify(student, this->m_input_stream);
}

void StudentModifier::visit(const ShortTermEdu &student) {
    this->guide(ShortTermEduFormat::MODIFY_GUIDE);
    this->m_modified = ShortTermEduFormat::modify(student, this->m_input_stream);
}

AdStudent* StudentModifier::modified() const {
    return this->m_modified;
}

void StudentModifier::guide(const char *fields) const {
    this->m_output_stream << "Input Modified Info with " << fields << '\n';
}

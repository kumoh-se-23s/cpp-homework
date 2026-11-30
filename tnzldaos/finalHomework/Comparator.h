//
// Created by 김지환 on 11/29/26.
//

#ifndef CPP_HOMEWORK_COMPARATOR_H
#define CPP_HOMEWORK_COMPARATOR_H

#include <concepts>
#include "AdStudent.h"

template <typename T> requires derived_from<T, AdStudent>
class Comparator
{
public:
    Comparator() = default;
    ~Comparator() = default;

    int compareByName(const T& object1, const T& object2) const;
    int compareSameCourse(const T& object1, const T& object2) const;
    int compareSameId(const T& object1, const T& object2) const;
    int compareByPhoneNumber(const T& object1, const T& object2) const;
};

#endif //CPP_HOMEWORK_COMPARATOR_H

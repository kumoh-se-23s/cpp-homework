//
// Created by 김지환 on 12/1/26.
//

#ifndef CPP_HOMEWORK_COMPAREBYNAMETHENPHONE_H
#define CPP_HOMEWORK_COMPAREBYNAMETHENPHONE_H
#include "Comparator.h"

template <typename T> requires derived_from<T, AdStudent>
class CompareByNameThenPhone : public Comparator<T>
{
public:
    int compare(const T& object1, const T& object2) const override;
};

#include "CompareByNameThenPhone.tpp"

#endif //CPP_HOMEWORK_COMPAREBYNAMETHENPHONE_H

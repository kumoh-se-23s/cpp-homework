//
// Created by 김지환 on 11/30/26.
//

#include "Comparator.h"

template <typename T> requires derived_from<T, AdStudent>
int Comparator<T>::compareByName(const T& object1, const T& object2) const
{
    return object1.compareByName(object2);
}

template <typename T> requires derived_from<T, AdStudent>
int Comparator<T>::compareSameCourse(const T& object1, const T& object2) const
{
    return object1.isSameCourse(object2);
}

template <typename T> requires derived_from<T, AdStudent>
int Comparator<T>::compareSameId(const T& object1, const T& object2) const
{
    return object1.isSameId(object2);
}

template <typename T> requires derived_from<T, AdStudent>
int Comparator<T>::compareByPhoneNumber(const T& object1, const T& object2) const
{
    return object1.compareByPhoneNumber(object2);
}

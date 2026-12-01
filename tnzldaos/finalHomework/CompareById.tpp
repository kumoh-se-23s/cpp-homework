//
// Created by 김지환 on 12/1/26.
//

#pragma once

template <typename T> requires derived_from<T, AdStudent>
int CompareById<T>::compare(const T& object1, const T& object2) const
{
    if (object1.getId() > object2.getId())
    {
        return 1;
    }

    if (object1.getId() < object2.getId())
    {
        return -1;
    }

    return 0;
}

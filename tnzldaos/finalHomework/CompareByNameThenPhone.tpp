//
// Created by 김지환 on 12/1/26.
//

#pragma once

template <typename T> requires derived_from<T, AdStudent>
int CompareByNameThenPhone<T>::compare(const T& object1, const T& object2) const
{
    if (object1.getName() > object2.getName())
    {
        return 1;
    }

    if (object1.getName() < object2.getName())
    {
        return -1;
    }

    if (object1.getPhoneNumber() > object2.getPhoneNumber())
    {
        return 1;
    }

    if (object1.getPhoneNumber() < object2.getPhoneNumber())
    {
        return -1;
    }

    return 0;
}

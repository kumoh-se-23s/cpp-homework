//
// Created by apsode on 26. 11. 13..
//

#ifndef CPP_HOMEWORK_LIST_H
#define CPP_HOMEWORK_LIST_H
#include <functional>

template<typename E>
class List {
    public:
        virtual ~List() = default;


        virtual void add(E *element) = 0;

        virtual void add_first(E *element) = 0;

        virtual void add_last(E *element) = 0;

        virtual void insert(int index, E *element) = 0;

        virtual void insert(E *element, const std::function<int(const E &left, const E &right)> &comparator) = 0;

        virtual const E& peek(int index) const = 0;

        virtual void set(int index, E *element) = 0;

        virtual void remove(int index) = 0;

        virtual E* release(int index) = 0;

        virtual void clear() = 0;

        [[nodiscard]] virtual int size() const = 0;

        [[nodiscard]] virtual bool empty() const = 0;

        virtual bool contains(const E &object) const = 0;

        virtual int index_of(const std::function<bool(const E &element)> &predicate) const = 0;

        virtual void for_each(const std::function<void(const E &element)> &visit) const = 0;

        virtual void for_each(const std::function<void(E &element)> &visit) = 0;


        virtual const E& operator[](int index) const = 0;

        virtual E& operator[](int index) = 0;
};

#endif //CPP_HOMEWORK_LIST_H

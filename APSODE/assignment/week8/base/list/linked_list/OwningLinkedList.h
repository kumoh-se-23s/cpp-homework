#ifndef CPP_HOMEWORK_OWNINGLINKEDLIST_H
#define CPP_HOMEWORK_OWNINGLINKEDLIST_H
#include <stdexcept>

#include "../List.h"
#include "../../RequireGuard.h"
#include "./node/DoubleConnectNode.h"


template<typename E>
class OwningLinkedList final : public List<E> {
    DoubleConnectNode<E> *m_head;

    int m_size;

    public:
        OwningLinkedList();

        OwningLinkedList(const OwningLinkedList &other) = delete;

        OwningLinkedList(OwningLinkedList &&other) noexcept;

        ~OwningLinkedList() override;


        void add(E *element) override;

        void add_first(E *element) override;

        void add_last(E *element) override;

        void insert(int index, E *element) override;

        void insert(E *element, const std::function<int(const E &left, const E &right)> &comparator) override;

        const E& peek(int index) const override;

        void set(int index, E *element) override;

        void remove(int index) override;

        E* release(int index) override;

        void clear() override;

        [[nodiscard]] int size() const override;

        [[nodiscard]] bool empty() const override;

        bool contains(const E &object) const override;

        int index_of(const std::function<bool(const E &element)> &predicate) const override;

        void for_each(const std::function<void(const E &element)> &visit) const override;

        void for_each(const std::function<void(E &element)> &visit) override;


        OwningLinkedList& operator=(const OwningLinkedList &other) = delete;

        OwningLinkedList& operator=(OwningLinkedList &&other) noexcept;

        const E& operator[](int index) const override;

        E& operator[](int index) override;

    private:
        [[nodiscard]] bool owns(const E *element) const;

        void require_acquirable(const E *element) const;

        void require_valid_index(int index) const;

        DoubleConnectNode<E>* create_node(E *element);

        DoubleConnectNode<E>* node_at(int index) const;

        DoubleConnectNode<E>* unlink(int index);

        DoubleConnectNode<E>* find_insert_after(const E &element, const std::function<int(const E &left, const E &right)> &comparator) const;

        void link_first_node(DoubleConnectNode<E> *new_node);

        static void link_before(DoubleConnectNode<E> *target_node, DoubleConnectNode<E> *new_node);

        static void swap(OwningLinkedList &left_list, OwningLinkedList &right_list) noexcept;
};

#include "OwningLinkedList.tpp"

#endif //CPP_HOMEWORK_OWNINGLINKEDLIST_H

#ifndef ABSTRACTNODE_H
#define ABSTRACTNODE_H
#include <stdexcept>

#include "../../../RequireGuard.h"


template<typename T>
class AbstractNode {
    T *m_item;

    public:
        AbstractNode(const AbstractNode &other) = delete;

        AbstractNode& operator=(const AbstractNode &other) = delete;


        T& get() {
            this->require_item();
            return *this->m_item;
        }

        const T& get() const {
            this->require_item();
            return *this->m_item;
        }

        [[nodiscard]] bool holds(const T *item) const {
            return this->m_item == item;
        }

        [[nodiscard]] bool has_item() const {
            return this->m_item != nullptr;
        }

        void set(T *item) {
            require_non_null(item);
            if (this->m_item == item) {
                return;
            }

            T *old_item = this->m_item;
            this->m_item = item;
            delete old_item;
        }

        T* release() {
            T *released_item = this->m_item;
            this->m_item = nullptr;
            return released_item;
        }

    protected:
        explicit AbstractNode(T *item)
            : m_item(item) {
            require_non_null(item);
        }

        ~AbstractNode() {
            delete this->m_item;
        }

    private:
        void require_item() const {
            if (this->m_item == nullptr) {
                throw std::logic_error("node has no item: it was already released");
            }
        }
};

#endif //ABSTRACTNODE_H

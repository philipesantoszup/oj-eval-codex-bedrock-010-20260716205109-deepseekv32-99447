#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>
#include <functional>
#include <cstring>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T* data;
        node* prev;
        node* next;
        
        node() : data(nullptr), prev(nullptr), next(nullptr) {}
        node(const T& val) : data(new T(val)), prev(nullptr), next(nullptr) {}
        ~node() {
            if (data) delete data;
        }
    };

protected:
    node* head;
    node* tail;
    size_t list_size;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        list_size++;
        return cur;
    }
    
    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        list_size--;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node* current;
        const list* container;
        
        iterator(node* n, const list* c) : current(n), container(c) {}
        
        friend class list;
        friend class const_iterator;

    public:
        iterator() : current(nullptr), container(nullptr) {}
        iterator(const iterator& other) : current(other.current), container(other.container) {}
        
        /**
         * iter++
         */
        iterator operator++(int) {
            iterator temp = *this;
            if (current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return temp;
        }
        
        /**
         * ++iter
         */
        iterator & operator++() {
            if (current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return *this;
        }
        
        /**
         * iter--
         */
        iterator operator--(int) {
            iterator temp = *this;
            if (current->prev == container->head) {
                throw invalid_iterator();
            }
            current = current->prev;
            return temp;
        }
        
        /**
         * --iter
         */
        iterator & operator--() {
            if (current->prev == container->head) {
                throw invalid_iterator();
            }
            current = current->prev;
            return *this;
        }
        
        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (current == container->tail || current == container->head) {
                throw invalid_iterator();
            }
            return *(current->data);
        }
        
        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (current == container->tail || current == container->head) {
                throw invalid_iterator();
            }
            return current->data;
        }
        
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }
        
        bool operator==(const const_iterator &rhs) const;
        
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        
        bool operator!=(const const_iterator &rhs) const;
    };
    
    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        const node* current;
        const list* container;
        
        const_iterator(const node* n, const list* c) : current(n), container(c) {}
        
        friend class list;
        friend class iterator;
        
    public:
        const_iterator() : current(nullptr), container(nullptr) {}
        const_iterator(const const_iterator& other) : current(other.current), container(other.container) {}
        const_iterator(const iterator& other) : current(other.current), container(other.container) {}
        
        const_iterator operator++(int) {
            const_iterator temp = *this;
            if (current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return temp;
        }
        
        const_iterator & operator++() {
            if (current == container->tail) {
                throw invalid_iterator();
            }
            current = current->next;
            return *this;
        }
        
        const_iterator operator--(int) {
            const_iterator temp = *this;
            if (current->prev == container->head) {
                throw invalid_iterator();
            }
            current = current->prev;
            return temp;
        }
        
        const_iterator & operator--() {
            if (current->prev == container->head) {
                throw invalid_iterator();
            }
            current = current->prev;
            return *this;
        }
        
        const T & operator *() const {
            if (current == container->tail || current == container->head) {
                throw invalid_iterator();
            }
            return *(current->data);
        }
        
        const T * operator ->() const {
            if (current == container->tail || current == container->head) {
                throw invalid_iterator();
            }
            return current->data;
        }
        
        bool operator==(const iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }
        
        bool operator==(const const_iterator &rhs) const {
            return current == rhs.current && container == rhs.container;
        }
        
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() : list_size(0) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
    }
    
    list(const list &other) : list_size(0) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        
        node* current = other.head->next;
        while (current != other.tail) {
            push_back(*(current->data));
            current = current->next;
        }
    }
    
    /**
     * TODO Destructor
     */
    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }
    
    /**
     * TODO Assignment operator
     */
    list &operator=(const list &other) {
        if (this == &other) return *this;
        
        clear();
        
        node* current = other.head->next;
        while (current != other.tail) {
            push_back(*(current->data));
            current = current->next;
        }
        
        return *this;
    }
    
    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(head->next->data);
    }
    
    const T & back() const {
        if (empty()) {
            throw container_is_empty();
        }
        return *(tail->prev->data);
    }
    
    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head->next, this);
    }
    
    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }
    
    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(tail, this);
    }
    
    const_iterator cend() const {
        return const_iterator(tail, this);
    }
    
    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return list_size == 0;
    }
    
    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return list_size;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        node* current = head->next;
        while (current != tail) {
            node* next_node = current->next;
            delete current;
            current = next_node;
        }
        head->next = tail;
        tail->prev = head;
        list_size = 0;
    }
    
    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.container != this) {
            throw invalid_iterator();
        }
        
        node* new_node = new node(value);
        insert(pos.current, new_node);
        return iterator(new_node, this);
    }
    
    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (pos.container != this || pos.current == tail || pos.current == head) {
            throw invalid_iterator();
        }
        if (empty()) {
            throw container_is_empty();
        }
        
        node* next_node = pos.current->next;
        node* removed = erase(pos.current);
        delete removed;
        
        return iterator(next_node, this);
    }
    
    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        node* new_node = new node(value);
        insert(tail, new_node);
    }
    
    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (empty()) {
            throw container_is_empty();
        }
        node* removed = erase(tail->prev);
        delete removed;
    }
    
    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        node* new_node = new node(value);
        insert(head->next, new_node);
    }
    
    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (empty()) {
            throw container_is_empty();
        }
        node* removed = erase(head->next);
        delete removed;
    }
    
    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (list_size <= 1) return;
        
        // Use raw memory allocation to avoid requiring default constructor
        void* raw_memory = operator new[](list_size * sizeof(T));
        T* arr = static_cast<T*>(raw_memory);
        
        size_t idx = 0;
        node* current = head->next;
        while (current != tail) {
            new (&arr[idx++]) T(*(current->data));
            current = current->next;
        }
        
        std::function<bool(const T&, const T&)> cmp = [](const T& a, const T& b) { return a < b; };
        sjtu::sort(arr, arr + list_size, cmp);
        
        idx = 0;
        current = head->next;
        while (current != tail) {
            *(current->data) = arr[idx++];
            current = current->next;
        }
        
        // Manually call destructors and free memory
        for (size_t i = 0; i < list_size; i++) {
            arr[i].~T();
        }
        operator delete[](raw_memory);
    }
    
    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other) return;
        
        node* this_current = head->next;
        node* other_current = other.head->next;
        
        while (other_current != other.tail) {
            if (this_current == tail || *(other_current->data) < *(this_current->data)) {
                // Insert other node before this_current
                node* next_other = other_current->next;
                
                // Remove from other list
                other_current->prev->next = other_current->next;
                other_current->next->prev = other_current->prev;
                other.list_size--;
                
                // Insert into this list
                other_current->prev = this_current->prev;
                other_current->next = this_current;
                this_current->prev->next = other_current;
                this_current->prev = other_current;
                list_size++;
                
                other_current = next_other;
            } else {
                this_current = this_current->next;
            }
        }
        
        // Clean up other list
        other.head->next = other.tail;
        other.tail->prev = other.head;
        other.list_size = 0;
    }
    
    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (list_size <= 1) return;
        
        node* current = head;
        while (current != nullptr) {
            node* temp = current->next;
            current->next = current->prev;
            current->prev = temp;
            current = temp;
        }
        
        // Swap head and tail
        node* temp = head;
        head = tail;
        tail = temp;
    }
    
    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (list_size <= 1) return;
        
        node* current = head->next;
        while (current != tail && current->next != tail) {
            if (*(current->data) == *(current->next->data)) {
                node* duplicate = current->next;
                erase(duplicate);
                delete duplicate;
            } else {
                current = current->next;
            }
        }
    }
};

// Define iterator operator== for const_iterator
template<typename T>
bool list<T>::iterator::operator==(const const_iterator &rhs) const {
    return current == rhs.current && container == rhs.container;
}

template<typename T>
bool list<T>::iterator::operator!=(const const_iterator &rhs) const {
    return !(*this == rhs);
}

}

#endif //SJTU_LIST_HPP

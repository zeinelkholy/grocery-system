#pragma once

#include <cstddef>

#include "core/Node.h"

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    std::size_t count;

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~LinkedList() { clear(); }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void pushBack(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        ++count;
    }

    void pushFront(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        newNode->next = head;
        head = newNode;
        if (tail == nullptr) tail = newNode;
        ++count;
    }

    template<typename Pred>
    T* find(Pred pred) {
        for (Node<T>* cur = head; cur != nullptr; cur = cur->next) {
            if (pred(cur->data))
                return &cur->data;
        }
        return nullptr;
    }

    template<typename Pred>
    const T* find(Pred pred) const {
        for (const Node<T>* curr = head; curr != nullptr; curr = curr->next) {
            if (pred(curr->data))
                return &curr->data;
        }
        return nullptr;
    }

    template <typename Pred>
    std::size_t countIf(Pred pred) const {
        std::size_t n = 0;
        for (const Node<T>* curr = head; curr != nullptr; curr = curr->next) {
            if (pred(curr->data))
                ++n;
        }
        return n;
    }

    template <typename Pred>
    bool remove(Pred pred) {
        Node<T>* prev = nullptr;
        Node<T>* curr = head;
        while (curr != nullptr) {
            if (pred(curr->data)) {
                if (prev == nullptr)
                    head = curr->next;
                else
                    prev->next = curr->next;

                if (curr == tail) tail = prev;

                delete curr;
                --count;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    void clear() {
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* next = curr->next;
            delete curr;
            curr = next;
        }
        head = tail = nullptr;
        count = 0;
    }

    template<typename Fn>
    void forEach(Fn fn) {
        for (Node<T>* curr = head; curr != nullptr; curr = curr->next)
            fn(curr->data);
    }

    template<typename Fn>
    void forEach(Fn fn) const {
        for (const Node<T>* curr = head; curr != nullptr; curr = curr->next)
            fn(curr->data);
    }

    std::size_t size() const { return count; }
    bool empty() const { return head == nullptr; }

};

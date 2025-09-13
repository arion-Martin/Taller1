#pragma once
#include <cstddef>
#include "node.hpp"

// Lista enlazada simple hecha a mano (sin contenedores estándar)
template <typename T>
class SimpleList {
    Node<T>* head;
    std::size_t n;
public:
    SimpleList() : head(nullptr), n(0) {}
    ~SimpleList() { clear(); }

    SimpleList(const SimpleList&) = delete;
    SimpleList& operator=(const SimpleList&) = delete;

    std::size_t size() const { return n; }
    bool empty() const { return head == nullptr; }
    Node<T>* begin() const { return head; }

    void push_back(const T& value) {
        Node<T>* nd = new Node<T>(value);
        if (!head) head = nd;
        else {
            Node<T>* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = nd;
        }
        ++n;
    }

    // Elimina el primer elemento que cumpla predicado; retorna true si eliminó.
    template <typename Pred>
    bool remove_if(Pred p) {
        Node<T>* cur = head;
        Node<T>* prev = nullptr;
        while (cur) {
            if (p(cur->data)) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                delete cur;
                --n;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    // Elimina todos los elementos que cumplan el predicado. Devuelve cuántos eliminó.
    template <typename Pred>
    int remove_all(Pred p) {
        int count = 0;
        Node<T>* cur = head;
        Node<T>* prev = nullptr;
        while (cur) {
            if (p(cur->data)) {
                Node<T>* victim = cur;
                if (prev) prev->next = cur->next;
                else head = cur->next;
                cur = cur->next;
                delete victim;
                ++count; --n;
            }
            else {
                prev = cur;
                cur = cur->next;
            }
        }
        return count;
    }

    void clear() {
        Node<T>* cur = head;
        while (cur) {
            Node<T>* nx = cur->next;
            delete cur;
            cur = nx;
        }
        head = nullptr; n = 0;
    }

    // Búsquedas custom mediante predicado. Devuelve puntero a dato (no propietario) o nullptr.
    template <typename Pred>
    T* find_if(Pred p) {
        Node<T>* cur = head;
        while (cur) {
            if (p(cur->data)) return &cur->data;
            cur = cur->next;
        }
        return nullptr;
    }
};

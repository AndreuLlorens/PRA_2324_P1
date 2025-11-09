#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

template <typename T>
class ListLinked : public List<T> {

private:
    Node<T>* first;
    int n;

    // helper: devuelve puntero al nodo en posición pos (0..n-1)
    Node<T>* node_at(int pos) const {
        if (pos < 0 || pos >= n) return nullptr;
        Node<T>* cur = first;
        for (int i = 0; i < pos; ++i) cur = cur->next;
        return cur;
    }

public:
    ListLinked() : first(nullptr), n(0) {}

    ~ListLinked() override {
        // liberar todos los nodos
        while (first != nullptr) {
            Node<T>* aux = first->next;
            delete first;
            first = aux;
        }
        n = 0;
    }

    void insert(int pos, T e) override {
        if (pos < 0 || pos > n) throw std::out_of_range("insert: pos fuera de rango");
        if (pos == 0) {
            first = new Node<T>(e, first);
        } else {
            Node<T>* prev = node_at(pos - 1);
            prev->next = new Node<T>(e, prev->next);
        }
        ++n;
    }

    void append(T e) { insert(n, e); }
    void prepend(T e) { insert(0, e); }

    T remove(int pos) override {
        if (pos < 0 || pos >= n) throw std::out_of_range("remove: pos fuera de rango");
        T val;
        if (pos == 0) {
            Node<T>* victim = first;
            val = victim->data;
            first = first->next;
            delete victim;
        } else {
            Node<T>* prev = node_at(pos - 1);
            Node<T>* victim = prev->next;
            val = victim->data;
            prev->next = victim->next;
            delete victim;
        }
        --n;
        return val;
    }

    T get(int pos) override {
        if (pos < 0 || pos >= n) throw std::out_of_range("get: pos fuera de rango");
        return node_at(pos)->data;
    }

    T operator[](int pos) {
        return get(pos);
    }

    int search(T e) override {
        Node<T>* cur = first;
        int idx = 0;
        while (cur != nullptr) {
            if (cur->data == e) return idx;
            cur = cur->next;
            ++idx;
        }
        return -1;
    }

    bool empty() override { return n == 0; }

    int size() override { return n; }

    friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list) {
        out << "[";
        Node<T>* cur = list.first;
        bool firstItem = true;
        while (cur != nullptr) {
            if (!firstItem) out << ", ";
            out << cur->data;
            firstItem = false;
            cur = cur->next;
        }
        out << "]";
        return out;
    }
};

#endif // LISTLINKED_H

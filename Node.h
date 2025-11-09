#ifndef NODE_H
#define NODE_H

#include <ostream>

template <typename T>
class Node {
public:
    // Atributos públicos
    T data;
    Node<T>* next;

    // Constructor
    Node(T data, Node<T>* next = nullptr) : data(data), next(next) {}

    // operator<< friend definido inline para este tipo concreto
    friend std::ostream& operator<<(std::ostream &out, const Node<T> &node) {
        out << node.data;
        return out;
    }
};

#endif // NODE_H

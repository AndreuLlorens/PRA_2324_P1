#ifndef LIST_H
#define LIST_H

// Interfaz genérica List<T>
// Declaración de la clase abstracta pura que define la API mínima
// para una lista de elementos de tipo T.

template <typename T>
class List {
public:
    virtual ~List() = default;

    // Inserta el elemento e en la posición pos.
    // Debe lanzar std::out_of_range si pos no está en [0, size()].
    virtual void insert(int pos, T e) = 0;

    // Inserta el elemento e al final (implementado reusando insert()).
    void append(T e) { insert(size(), e); }

    // Inserta el elemento e al principio (implementado reusando insert()).
    void prepend(T e) { insert(0, e); }

    // Elimina y devuelve el elemento en la posición pos.
    // Debe lanzar std::out_of_range si pos no está en [0, size()-1].
    virtual T remove(int pos) = 0;

    // Devuelve el elemento en la posición pos.
    // Debe lanzar std::out_of_range si pos no está en [0, size()-1].
    virtual T get(int pos) = 0;

    // Devuelve la posición de la primera ocurrencia de e, o -1 si no está.
    virtual int search(T e) = 0;

    // Indica si la lista está vacía.
    virtual bool empty() = 0;

    // Número de elementos en la lista.
    virtual int size() = 0;
};

#endif // LIST_H
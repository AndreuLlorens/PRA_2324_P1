
#include <iostream>
#include <stdexcept>
#include <ostream>
#include "List.h"

template<typename T>
class ListArray : public List<T> {
private:
    T* arr;
    int max;
    int n;
    static const int MINSIZE = 2;

    // redimensiona el buffer a new_size (al menos MINSIZE)
    void resize(int new_size) {
        if (new_size < MINSIZE) new_size = MINSIZE;
        if (new_size == max) return;
        T* new_arr = new T[new_size];
        int tocopy = (n < new_size) ? n : new_size;
        for (int j = 0; j < tocopy; ++j) new_arr[j] = arr[j];
        delete[] arr;
        arr = new_arr;
        max = new_size;
        if (n > max) n = max;
    }

public:
    ListArray() : arr(new T[MINSIZE]), max(MINSIZE), n(0) {}

    ~ListArray() override { delete[] arr; }

    // Inserta en pos (0..n)
    void insert(int pos, T e) override {
        if (pos < 0 || pos > n) throw std::out_of_range("insert: pos fuera de rango");
        if (n == max) resize(max * 2);
        for (int i = n; i > pos; --i) arr[i] = arr[i - 1];
        arr[pos] = e;
        ++n;
    }

    // Elimina y devuelve elemento en pos (0..n-1)
    T remove(int pos) override {
        if (pos < 0 || pos >= n) throw std::out_of_range("remove: pos fuera de rango");
        T val = arr[pos];
        for (int i = pos; i < n - 1; ++i) arr[i] = arr[i + 1];
        --n;
        // reducir capacidad si está poco usado
        if (n > 0 && n <= max / 4 && max / 2 >= MINSIZE) resize(max / 2);
        return val;
    }

    // Devuelve (copia) el elemento en pos
    T get(int pos) override {
        if (pos < 0 || pos >= n) throw std::out_of_range("get: pos fuera de rango");
        return arr[pos];
    }

    // operator[] que devuelve copia (según enunciado)
    T operator[](int pos) {
        return get(pos);
    }

    int search(T e) override {
        for (int i = 0; i < n; ++i) if (arr[i] == e) return i;
        return -1;
    }

    bool empty() override { return n == 0; }

    int size() override { return n; }

    friend std::ostream& operator<<(std::ostream &out, const ListArray<T> &list) {
        out << "[";
        for (int i = 0; i < list.n; ++i) {
            out << list.arr[i];
            if (i + 1 < list.n) out << ", ";
        }
        out << "]";
        return out;
    }
};

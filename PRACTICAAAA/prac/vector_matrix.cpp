#include <iostream>
#include <initializer_list>

/*
 *Дополнение класса Vector и класс Matrix
1) Перегружены +, -, *(скалярное произведение)
 */
template <typename T>
class Vector {
public:

    Vector() noexcept : n(0), ptr(nullptr) {}

    explicit Vector(std::size_t count, const T& value = T()) : n(count), ptr(new T[n]) {
        for (auto& el : ptr) {
            el = value;
        }
    }

    Vector(const Vector& other) : n(other.n), ptr(new T[n]) {
        for (auto i = 0uz; i < n; ++i) {
            ptr[i] = other.ptr[i];
        }
    }

    Vector(std::initializer_list<T> init) : n(init.size()), ptr(new T[n]) {
        for (auto i = 0uz; const auto& el : init) {
            ptr[i++] = el;
        }
    }

    ~Vector() noexcept {
        clear();
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            clear();
            n = other.n;
            ptr = new T[n];
            for (auto i = 0uz; i < n; ++i) {
                ptr[i] = other.ptr[i];
            }
        }
        return *this;
    }

    void clear() noexcept {
        delete [] ptr;
        n = 0;
    }

    T& operator[](std::size_t i) {
        if (i >= n) {
            throw std::out_of_range("Index out of range\n");
        }
        return ptr[i];
    }

    const T& operator[](std::size_t i) const {
        if (i >= n) {
            throw std::out_of_range("Index out of range\n");
        }
        return ptr[i];
    }

    T* begin() const noexcept {
        return ptr;
    }

    T* end() const noexcept {
        return ptr + n;
    }

    template <typename U>
    friend Vector<U> operator*(const Vector<U>& v, const U& value) {
        Vector<U> tmp(v);
        for (auto& el : tmp) {
            el *= value;
        }
        return tmp;
    }

    template <typename U>
    friend Vector<U> operator*(const U& value, const Vector<U>& v) {
        Vector<U> tmp(v);
        for (auto& el : tmp) {
            el *= value;
        }
        return tmp;
    }

    template <typename U>
    friend U operator*(const Vector<U>& v1, const Vector<U>& v2) {
        if (v1.n > v2.n || v2.n > v1.n) {
            throw std::out_of_range("Vectors don't match\n");
        }
        U result = 0;
        for (auto i = 0uz; i < v1.n; ++i) {
            result += v1[i] * v2[i];
        }
        return result;
    }

    template <typename U>
    friend Vector<U> operator+(const U& value, const Vector<U>& v) {
        Vector<U> tmp(v);
        for (auto& el : tmp) {
            el += value;
        }
        return tmp;
    }

    template <typename U>
    friend Vector<U> operator+(const Vector<U>& v, const U& value) {
        Vector<U> tmp(v);
        for (auto& el : tmp) {
            el += value;
        }
        return tmp;
    }

   template <typename U>
   friend Vector<U> operator-(const U& value, const Vector<U>& v) {
        Vector<U> tmp(v);
        for (auto& el : tmp) {
            el -= value;
        }
        return tmp;
    }

   template <typename U>
   friend Vector<U> operator-(const Vector<U>& v, const U& value) {
       Vector<U> tmp(v);
       for (auto& el : tmp) {
           el -= value;
       }
       return tmp;
    }

   template <typename U>
   friend std::ostream& operator<<(std::ostream& out, const Vector<U>& v) {
       for (const auto& el : v) {
           out << el << " ";
       }
       return out;
   }

private:
    std::size_t n;
    T *ptr;
};



// template <typename T>
// class Matrix {
// public:
//     Matrix() noexcept : vec_amount(0), vec_size(0), rows() {}
//
//     Matrix(const Matrix& other) : vec_amount(other.vec_amount), vec_size(other.vec_size), rows(other.rows) {
//         auto i = 0uz;
//         for (auto &el : rows) {
//             other.rows[i] = el;
//             ++i;
//         }
//     }
//
//     Matrix(std::initializer_list<Vector<T>> init)  {
//         vec_amount = init.size();
//         vec_size = init.begin() -> size();
//         rows = Vector<Vector<T>>(init);
//     }
//
//     Matrix& operator=(const Matrix& other) {
//         if (this != &other) {
//             vec_amount = other.vec_amount;
//             vec_size = other.vec_size;
//             rows = other.rows;
//         }
//         return *this;
//     }
//
//
//
//     template <typename U>
//     friend std::ostream &operator <<(std::ostream &out, const Matrix<U> &m) {
//         for (const auto &el : m.rows) {
//             out << el << std::endl;
//         }
//         return out;
//     }
//
//
//
//
//
//
//
// private:
//     std::size_t vec_amount;
//     std::size_t vec_size;
//     Vector<Vector<T>> rows;
// };

int main() {
    //Matrix<int> m = {{1, 2, 3}, {1, 2, 3}};
    //std::cout << m << std::endl;
    Vector<int> v1 = {1, 2, 3};
    Vector<int> v2 = {1, 2, 3};
    int result = v1 * v2;

    // try {
    //     std::cout << v3 << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << e.what() << std::endl;
    // }

    std::cout << result << std::endl;
    return 0;
}
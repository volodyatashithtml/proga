//Если имя - название типа данных, ПИШЕМ С БОЛЬШОЙ БУКВЫ
//Если два слова, три то с большой буквы - типы данных
//если функция или переменная - маленькая буква и разделение нижним подчеркиванием
//const - caps
#include <iostream>
#include <initializer_list>

template <typename T>
class Vector{
public:

    Vector() noexcept: n(0), ptr(nullptr) {}

    explicit Vector(std::size_t count, const T& value = T()) : n(count), ptr(new T[count]){
        for(auto &el : ptr){
            el = value;
        }
    }

    Vector(const Vector &other) : n(other.n), ptr(new T[other.n]) {
        for(auto i = 0uz; i < n; ++i){
            ptr[i] = other.ptr[i];
        }
    }


    Vector(std::initializer_list<T> init) : n(init.size()), ptr(new T[n]){
        //auto i = 0uz;
        // for (auto it = init.begin(); it != init.end(); ++it, ++i) {
        //     ptr[i++] = *it;
        // }

        for (auto i = 0uz; const auto& el : init){
            ptr[i++] = el;
        }
    }


    ~Vector() noexcept {
        delete [] ptr;
    }
    Vector &operator=(const Vector& other) {
        if (this != &other) {
            clear();
            n = other.n;
            ptr = new T[n];
            for(auto i = 0uz; i < n; ++i){
                ptr[i] = other.ptr[i];
            }
        }      
    }

    void clear() noexcept {
        delete [] ptr;
        n = 0;
    }

    T& operator[](std::size_t i){
        if(i >= n){
            throw std::out_of_range("Index out of range\n");
        }
        return ptr[i];
    }



    const T& operator[](std::size_t i) const{
        if(i >= n){
            throw std::out_of_range("Index out of range\n");
        }
        return ptr[i];
    }

    ~Vector() noexcept {
        delete [] ptr;
    }

    T* begin() const noexcept {
        return ptr;
    }

    T* end() const noexcept {
        return ptr + n;
    }


    template <typename U>
    friend Vector<U>operator*(const Vector<U> &v, const U& value){
        Vector<U> tmp(v);
        for (auto &el : tmp) {
            el *= value;
        }
        return tmp;
    }

    template <typename U>
    friend Vector<U>operator*(const U& value, const Vector<U> &v){
        Vector<U> tmp(v);
        for (auto &el : tmp) {
            el *= value;
        }
        return tmp;
    }



    template <typename U>
    friend std::ostream& operator<<(std::ostream &out, const Vector<U>& v) {
        for(const auto& el : v) {
            out << el << " ";
        }
        return out;
    }



private:
    std::size_t n; 
    T *ptr; // или хранить начало и конец
};

/*


Арифметика и длина вектора на нас
ДЗ дописать

У вектора нету изначальной информации веткор строка или столбец




*/
int main() {
    Vector <int> v = {1, 2, 3};

    try{
        std::cout << v[3] << std::endl;
    } catch (const std::exception& e){
        std::cout << "caugth" << std::endl;
        std::cout << e.what();
    
    
    }
    
    return 0;
}
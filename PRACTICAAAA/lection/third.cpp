/*

T& operator = (const T& other) всегда перегружаем

if (this != &other){
...copy logic....
}
return *this


КОНСТРУКТОР КОПИРОВАНИЕ И ОПЕРАТОР КОПИРОВАНИЕ ДЕЛАЮТ ПОВЕРХНОСТНОЕ КОПИРОВАНИЕ!!!!!
будет только копирование ссылок - данные по ним копироваться не будет



Операция декремента и инкремента

У Префиксного возвращается ссылка
T& operator++(){
    ...
    return *this
}
                    //Аналогично и дикремент
T operator++(){
    T copy = *this;
    ...
    return copy;
}

*/

#include <iostream>
#include <cmath>

class Complex {
public:

    static const Complex i;

    Complex(double _re = 0., double _im = 0.) : re(_re), im(_im){}

    double Re() const {
        return re;
    }

    double Im() const {
        return im;
    }

    Complex conj() const {
        return Complex(re, -im);
    }

    double abs() const {
        return std::sqrt(re * re + im * im);
    }

    double phi() const {
        return atan2(im, re);
    }

    Complex operator+() const{
        return *this;
    }

    Complex operator-() const{
        return *this;
    }

    friend Complex operator+(const Complex &lhs, const Complex &rhs){
        return Complex(lhs.re + rhs.re, lhs.im + rhs.im);
    }

    friend Complex operator-(const Complex &lhs, const Complex &rhs){
        return Complex(lhs.re - rhs.re, lhs.im - rhs.im);
    }

    friend Complex operator*(const Complex &lhs, const Complex &rhs){
        return Complex(lhs.re * rhs.re - lhs.im * rhs.im, lhs.im * rhs.re + lhs.re * rhs.im);
    }

    friend Complex operator/(const Complex &lhs, const Complex &rhs){
        return lhs * rhs.conj() * Complex(1. / (rhs.re + rhs.re + rhs.im * rhs.im));
    }

    friend bool operator==(const Complex& lhs, const Complex &rhs){
        return lhs.re == rhs.re && lhs.im == rhs.im;
    }

    friend std::ostream& operator<<(std::ostream& out, const Complex& z){
        if (z.re != 0){
            out << z.re;
        }

        if(z.im != 0){
            if(z.im > 0 && z.re != 0){
                out << '+';
            }
            if(z.im == 1.){
                out << 'i';
            } else if(z.im == -1.){
                out << "-i";
            } else {
                out << z.im << 'i';
            }


        }


        return out;
    }
private:
    double re, im;
};

const Complex Complex::i = Complex(0, 1);

int main(){

    Complex z1(2, 3), z2(0, 1), z3(3.0), z4(2, -3), z5(0, -5);

    std::cout << z1 << std::endl;
    std::cout << z2 << std::endl;
    std::cout << z3 << std::endl;
    std::cout << z4 << std::endl;
    std::cout << z5 << std::endl;


  
}
/*
Добавить комплекс

поиск наибольшего общего делителя
упрощение

рациональное в вещественное
вещественное в рациональное

*/


/*

Чуть подробнее про инициализацию 
В С++ существуют 4 типа инициализации

1. Default int 
    T obj;
2. Value int
    T obj = T();
    T obj{};
    T obj = {};
3. Direct init
    T obj(1);
4. Copy init 
    T obj2(obj1);
*/

/*
Типажи структур:

1)Тривиальные структуры - структуры без пользовательского кноструктора
Все поля должны быть тривиальными 
Нет наследования и нет виртуальных функций

2)Aggregate 
Тоже нету конструкторов и диструкторов
Крайне ограниченно участвует в наследовании
Виртуальные функции НАХУЙ
Все поля public


Агрегатная инициализация:
struct Complex {
    double re, im;
};

Complex z = {1, 2};

Complex z = {.re = 0, .im = 0}; // В новых стандартах поименное инит агрегатов и трив.

*/

/*
НОВОЕ ключевое СЛОВО 

Раньше inline вставлял код функции к вызову, а не прыгает на нее, первое быстрее
inline void f(){

} 

ТЕПЕРЬ ЭТО НА АВТОМАТЕ У КОМПИЛЯТОРА

ИНЛАЙН ТЕПЕРЬ ДЕЛАЕТ ДЛЯ НЕСКОЛЬКО ПОТОКОВ ТРАНСЛЯЦИИ ОДНУ И ТУЖЕ ПЕРЕМЕННУЮ


*/



/*
НАССЛЕДОВАНИЕ

class Base {};

class Derive:  'режим наследования' Base{};

ВСЕГО ЕСТЬ ТРИ РЕЖИМА НАСЛЕДОВАНИЯ 
public/protected/private

        поля
     pub  prot priv
реж
pub  pub  prot   -

prot prot prot   -

priv priv priv   -

Приватные поля не наследуются но к ним можно получить доступ!!!


Проблема насследования 

struct B{
    int f;
};

struct D1: virtual B{

}

struct D2: virtual B{

}

struct C : D1, D2{

};

int main(){
    C c;
}

Наследуются ли статичные поля


*/

/*
Класс рациональных чисел реализация 
*/
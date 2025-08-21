#include <iostream>

/*
Если мы сами перегружаем функцию, версии родителя не перегружаются
надо использовать using


*/
// class Base {
// public:

//     Base () {}
//     Base(int) {}
//     void f(int){
//         std::cout << "Base f\n";
//     }

// };


// class Derived : public Base {
// public:
//     using Base::Base;
//     void f(){
//         std::cout << "Derived f\n";
//     }
// };

// int main(){
//     Derived d;
//     d.f();
// }

/*
Конструкторы не наследуются!!!
Удобно обращаться к родительським конструкторам если дочерние
классы не используют больше полей

*/

// class Base {
// public:

//     using T = int;

// };


// class Derived : public Base {
// public:
//     using Base::T;

// };

// int main(){
//     Derived d;
//     Derived::T x;
// }
/*наследование синонимов*/

/*
1. Аккуратнее с перегрузкой и наследованием
2. Дочерний будет все принимать, 
если в родителях есть одинаковые перегрузки будет ошибка

*/

/*
НАСЛЕДОВАНИЕ И ПОЛИМОРФИЗМ РАЗБОР

НОВЫЙ ОПЕРАТОР typeid(x) - узнаем тип объекта в скобках
Возвращает std::type_info //нужна библиотека <typeinfo>

ЗАЧЕМ ЭТА НАДА?
1) Можно сравнить по тайп айди

.name - метод возвращающий в строке это все дело

*/
#include <iostream>


// int main(){
//     std::cout << typeid('c').name() << std::endl;
// }


// class Base {
// public:
//     virtual void f(){
//         std::cout << "Base\n";
//     }

// };


// class Derived1 : public Base {
// public:
//     void f() override{
//         std::cout << "Derived\n";
//     }

// };

// class Derived2 : public Base {
// public:
//     void f() override{
//         std::cout << "Derived\n";
//     }

// };


// int main(){
//     Base b;
//     Derived1 d;

//     Base *mixptr = &d; //указатель на базовый класс

//     mixptr -> f();



// }

/*
В таких приколах насследования и витруальных функций
создается компилятором таблица vtable с адрессами функций
Base vtable
    &Base::f
    &Base::g
Derived vtable
    &Derived::f
    &Base::g


Иерархия полиморфна если в ней есть виртуальные функции

Потом создается указатель vptr
Он ссылается на vtable

Виртуальность нужна для указателей
Указатель на базовый класс может ссылаться на дохера родственников - полиморфизм
Что это дает?

У нас есть семейство 2д фигур 
У нас есть функция - фигура не  известна ей - она нацелена на площадь
Внутри себя она выступает в роли диспетчера - а сработает благодаря виртуальной таблице

Но под игидой больших данных
У нас в С++ и С строгая типизация

Короче указатель на маму может привестись к указателю на любого детеныша 
Как сделать апкаст


Derived1 *d1ptr = 
    dynamic_cast<Derived1>(mixptr); //Очень удобно отслеживать if


Как сделаем typeid(mixptr) информация будет доступна только в RTTI(run time type indef...)

*/


// class Base {
// public:
//     virtual void f(){
//         std::cout << "Base\n";
//     }

// };


// class Derived1 : public Base {
// public:
//     void f() override{
//         std::cout << "Derived1\n";
//     }

// };

// class Derived2 : public Base {
// public:
//     void f() override{
//         std::cout << "Derived2\n";
//     }

// };

// void f(Base *b){

//     if(auto ptr = dynamic_cast<Derived1*>(b); ptr){
//         ///
//     }

//     if(auto ptr = dynamic_cast<Derived2*>(b); ptr){
//         ///
//     }


//     // dynamic_cast<Derived2*>(b)->f(); //так будет сегмент фолд
// }

// int main(){
//     Derived1 d1;
//     Derived2 d2;

//     f(&d1);
//     // f(d2);
// }

/*

Понятие о чисто виртуальной функции

*/

//CРЕДСТВО ДЛЯ КОНТРАЦЕПЦИИ 


class Base {
public:
    virtual void f() = 0;
    //ВСЕ НАСЛЕДНИКИ ДОЛЖНЫ ПЕРЕГРУЗИТЬ ЧИСТО ВИРТ ФУНКЦИЮ

};


class Derived1 : public Base {
public:
    void f() override final{  //final - CРЕДСТВО ДЛЯ КОНТРАЦЕПЦИИ 
        std::cout << "Derived1\n";
    }

};

class Derived2 : public Base {
public:

};


int main(){

    //Base d; НЕЛЬЗЯ ЯВНО СОЗДАВАТЬ ОБЪЕКТ АБСТРАКТНОГО КЛАССА
    Base *d; //а так можно
    //Base *b = new Derived2; ТАК НЕЛЬЗЯ МЫ НЕ ПЕРЕГРУЗИЛИ


}

/*
Класс абстрактный - если у него есть хоть одна виртуальная функция

Интерфейс - представление о том, что мы МОЖЕМ делать, но не КАК

*/

/*

У нас несколько 2д фигур, они представители класса фигуры

У круга центр радиус

Пишем функцию принимающая фигуру и точку, вывод - пренадлежит ли точка фигуре

*/
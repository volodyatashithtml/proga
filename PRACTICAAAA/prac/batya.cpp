#include <iostream>

struct B{
    B(){
        std::cout << "Base constructor\n";
    }

    ~B(){
        std::cout << "Base ddestr\n";
    }
};


struct D : B{
    D() : B(){
        std::cout << "Derive constructor\n";
    }

    ~D(){
        std::cout << "Derive destr\n";
    }
};


int main(){
    D d;
}
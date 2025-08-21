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
//a=b=c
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
        } else {
            out << 0;
        }
        return out;
    }

    friend std::istream& operator>>(std::istream &in, Complex& z){
        return in >> z.re >> z.im;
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

    Complex z;
    std::cin >> z;
    std::cout << z << std::endl;


  
}
#include <iostream>
#include <cmath>

/*
!реализация рациональных чисел!

список реализованного:
1) перегруз +, -, /, *, =, ==, >, <, >=, <=, +=, -=, *=, /= для рациональных
2) упрощение числа реализованное через friend функцию и метод
3) value init + copy init
4) преобразование вещественного в рациональное и наоборот
5) ввод и вывод

*/
class Rational{
public:
    Rational(int numer = 0, int denom = 1): numerator(numer), denominator(denom){}

    Rational(Rational &other): numerator(other.numerator), denominator(other.denominator){}

    //Меняет значение
    Rational simplify_metod(){
        int min = std::min(numerator, denominator);
        for(int i = min; i > 1; --i){
            if(numerator % i == 0 && denominator % i == 0){
                numerator /= i;
                denominator /= i;
                break;
            }
        } 
        return *this;
    }

    //Возвращает копию
    friend Rational simplify(const Rational &num){
        int min = std::min(num.numerator, num.denominator);
        Rational copy(num.numerator, num.denominator);     
        return copy.simplify_metod();
    }
    //Зачем? чтобы менять упрощать const числа


    double rational_to_vesh(){
        return (double)numerator / (double)denominator;
    }

    static Rational vesh_to_rational(double v_value, int toch = 1000){
        int sign = v_value < 0 ? -1 : 1;
        v_value = std::abs(v_value);
        
        int whole = static_cast<int>(v_value);
        double mantisa = v_value - whole;
        
        int numer = static_cast<int>(round(mantisa * toch)) + whole * toch;

        Rational result(sign*numer, toch);
        return result.simplify_metod();

    }

    Rational &operator=(Rational rhs){
        this -> numerator = rhs.numerator;
        this -> denominator = rhs.denominator;
        return *this;
    }
    //Ссылка для того, чтобы можно было изменить, цепочка присваиваний

    friend Rational operator+(const Rational &lhs, const Rational &rhs){
        if(lhs.denominator != rhs.denominator){
            return Rational(lhs.numerator * rhs.denominator + rhs.numerator * lhs.denominator,
                            lhs.denominator * rhs.denominator);
        } else {
            return Rational(lhs.numerator + rhs.numerator, lhs.denominator);
        }
    }




    friend Rational operator-(const Rational &lhs, const Rational &rhs){
        if(lhs.denominator != rhs.denominator){
            return Rational(lhs.numerator * rhs.denominator - rhs.numerator * lhs.denominator,
                            lhs.denominator * rhs.denominator);
        } else {
            return Rational(lhs.numerator - rhs.numerator, lhs.denominator);
        }
    }

    friend Rational operator*(const Rational &lhs, const Rational &rhs){
        return Rational(lhs.numerator * rhs.numerator, lhs.denominator * rhs.denominator);
    }

    friend Rational operator/(const Rational &lhs, const Rational &rhs){
        return Rational(lhs.numerator * rhs.denominator, lhs.denominator * rhs.numerator);
    }

    Rational &operator+=(Rational &rhs){
        return *this = *this + rhs;
    } 

    Rational &operator-=(Rational &rhs){
        return *this = *this - rhs;
    } 

    Rational &operator*=(Rational &rhs){
        return *this = *this * rhs;
    }

    Rational &operator/=(Rational &rhs){
        return *this = *this / rhs;
    }

    friend bool operator<(const Rational& lhs, const Rational &rhs){
        return lhs.numerator * rhs.denominator < rhs.numerator * lhs.denominator;
    }

    friend bool operator>(const Rational& lhs, const Rational &rhs){
        return lhs.numerator * rhs.denominator > rhs.numerator * lhs.denominator;
    }

    friend bool operator>=(const Rational& lhs, const Rational &rhs){
        return !(lhs < rhs);
    }

    friend bool operator<=(const Rational& lhs, const Rational &rhs){
        return !(lhs > rhs);
    }

    friend bool operator==(const Rational& lhs, const Rational &rhs){
        auto l = simplify(lhs), r = simplify(rhs);
        return l.numerator == r.numerator && l.denominator == r.denominator;
    }

    friend std::istream& operator>>(std::istream& in, Rational& q){
        return in >> q.numerator >> q.denominator;
    }

    friend std::ostream& operator<<(std::ostream& out, const Rational& q){
        if(q.denominator != 0){ 
            if (q.numerator == 0){
                out << '0' << std::endl;
            } else{
                out << q.numerator << '/' << q.denominator << std::endl;
            }

        } else {
            out << "Math Error" << std::endl;
        }
        return out;
    }


private:
    int numerator, denominator;

};

int main(){
    Rational q1(1, 4), q2(2, 3), q3(32, 128);

    std::cout << q1;
    // std::cout << q3;
    // std::cout << q3 / q2;
    // std::cout << q3.simplify_metod();

    double vesh1 = q1.rational_to_vesh();

    std::cout << vesh1 << std::endl;

    q1 = Rational::vesh_to_rational(vesh1);

    q1 += q2;
    q2 /= q3;

    std::cout << q1;
    std::cout << q2;


    //q1 = q2 = q3;
    std::cout << q1;

}
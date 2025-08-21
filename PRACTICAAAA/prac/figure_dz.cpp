#include <cmath>
#include <iostream>
/*
Проверка нахождения точки в треугольнике, параллелограме, трапеции

Дополнительно сделал свой класс Vector и перегрузил '*' для них
(я только потом вспомнил про <vector>, но было поздно(( )

Алгоритм проверки в треугольнике:
(A, B, C) - координаты вершин треугольника
O - точка
1) Составляем векторы OA, OB, OC, AB, BC, CA
2) Cчитаем произведения:
    OA * AB
    OB * BC
    OC * CA
3) Если знаки всех произведений равны - то точка лежит
   Если какое то произведение равно ноль и у ост. произведний знаки равны - 
   точка лежит на одной из сторон

Алгоритмы проверки нахождения точки в парарллелограме и трапеции одинаковы в моей реализации:ADJ_ESTERROR
1) Делим фигуру на 2 треугольника
2) Проверяем лежит ли точка в одном из треугольников

*/

struct Point {
  double x, y;
};

//Векторное произведение нужно для проверки точки в треугольнике
class Vector{
public:
    Vector(double _vecx = 0, double _vecy = 0): vecx(_vecx), vecy(_vecy) {}

    friend double operator*(const Vector &v1, const Vector &v2) {
        return v1.vecx * v2.vecy - v2.vecx * v1.vecy;
    }

    Vector coord_to_vec(Point a, Point b){
        Vector new_vec;
        new_vec.vecx = b.x - a.x;
        new_vec.vecy = b.y - a.y;
        return new_vec;
    }

private:
    double vecx, vecy;

};


class Figure {
public:
  virtual bool contains(Point) const = 0;
};

class Circle : public Figure {
public:

  Circle(Point c, double r) : center(c), radius(r) {}

  bool contains(Point p) const override {
    return ((p.x - center.x) * (p.x - center.x) + (p.y - center.y) * (p.y - center.y)) <= (radius * radius);
  }
private:
  Point center;
  double radius;
};

class Square : public Figure {
public:
  Square(Point bl, double p, double s) : bot_left(bl), phi(p), side(s) {}

  bool contains(Point p) const override {
    Point new_point;
    new_point.x = ((p.x-bot_left.x)*cos(phi)-(p.y-bot_left.y)*sin(phi));
    new_point.y = ((p.y-bot_left.y)*cos(phi)+(p.x-bot_left.x)*sin(phi));

    return (new_point.x >= bot_left.x && new_point.x <= bot_left.x + side && new_point.y >= bot_left.y && new_point.y <= bot_left.y + side);  
  }
private:
  Point bot_left;
  double phi;
  double side;
};


class Triangle : public Figure {
public:
    Triangle (Point v1 ,Point v2 ,Point v3) : vertex1(v1), vertex2(v2), vertex3(v3){}
    bool contains(Point p) const override{
        Vector OA, OB, OC, AB, BC, CA;
        OA = OA.coord_to_vec(p, vertex1);
        OB = OB.coord_to_vec(p, vertex2);
        OC = OC.coord_to_vec(p, vertex3);
        AB = AB.coord_to_vec(vertex1, vertex2);
        BC = BC.coord_to_vec(vertex2, vertex3);
        CA = CA.coord_to_vec(vertex3, vertex1);

        double vec_mul1 = OA * AB;
        double vec_mul2 = OB * BC;
        double vec_mul3 = OC * CA;

        return ((vec_mul1 <= 0 && vec_mul2 <= 0 && vec_mul3 <= 0) || 
        (vec_mul1 >= 0 && vec_mul2 >= 0 && vec_mul3 >= 0));
    }
  
private:
    Point vertex1, vertex2, vertex3;
};


class Parallelogram : public Figure {
public:
    Parallelogram (Point _A ,Point _B ,Point _C, Point _D) : A(_A), B(_B), C(_C), D(_D){}

    bool contains(Point p) const override{
        Triangle t1 = {A, B, C};
        Triangle t2 = {A, D, C};

        return t1.contains(p) || t2.contains(p);

    }
private:
    Point A, B, C, D;
};

class Trapezoid : public Figure {
public:

    Trapezoid (Point _A ,Point _B ,Point _C, Point _D) : A(_A), B(_B), C(_C), D(_D){}

    bool contains(Point p) const override{
        Triangle t1 = {A, B, C};
        Triangle t2 = {A, D, C};

        return t1.contains(p) || t2.contains(p);

    }
private:
    Point A, B, C, D;
};


bool contains(Figure *f, Point p) {
  return f->contains(p);
}




int main() {
  Triangle t({2, 2}, {4, 8}, {8, 2});
  Parallelogram p({1, 1}, {2, 4}, {6, 4}, {5, 1});
  Trapezoid tr({2, 1}, {3, 4}, {6, 4}, {8, 1});

  Figure *f1 = &t;
  Figure *f2 = &p;
  Figure *f3 = &tr;

  std::cout << "Triangle\n";
  std::cout << contains(f1, {5, 5}) << std::endl;
  std::cout << contains(f1, {5, 1}) << std::endl;
  std::cout << "Parallelogram\n";
  std::cout << contains(f2, {3, 3}) << std::endl;
  std::cout << contains(f2, {4, 2}) << std::endl;
  std::cout << contains(f2, {5, 5}) << std::endl;
  std::cout << "Trapezoid\n";
  std::cout << contains(f3, {4, 3}) << std::endl;
  std::cout << contains(f3, {6, 2}) << std::endl;
  std::cout << contains(f3, {6, 6}) << std::endl;

}
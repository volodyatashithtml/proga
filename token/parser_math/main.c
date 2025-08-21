#include "exp.h"

double my_f(double* args) {
    return 2 * args[0];
}

int main() {
    const char input[] = "x^5";
    ASTNode *root = create_expression(input);
    //ASTNode *simp = simplify(root);
    //ASTNode *simp2 = derivative(simp, "x");
    ASTNode *der = derivative(root, "x");
    //ASTNode *simp_der = simplify(der);
    // ASTNode *proizvod = derivative(root, "x");
    // free_tree(root);
    // //print(root);
    // putchar('\n');
    // print(proizvod);
    // free_tree(proizvod);



    // variable vars[] = {{"x", 3.0}};
    // function funcs[] = {{"f", 1, my_f}};
    // printf("result - %g\n", eval(root, vars, 1, funcs, 1));


    print(der); // Выведет: x*1 → x
    putchar('\n');
    //print(simp_der);
    
}

/*

ДЗ Производное
банальное упрощение
*/
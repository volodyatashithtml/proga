#include "parser.h"
#include "lexer.h"

#include <math.h>
#include <string.h>

// VARS

typedef struct {
    const char *name;
    double value;
} variable;

const variable constants[] = {
    {"e", 2.7182}, {"pi", 3.1415}
};

double check_var(const char *name, variable *vars, size_t size) {
    for (size_t i = 0; i < sizeof(constants) / sizeof(variable); ++i) {
        if (strcmp(name, constants[i].name) == 0) {
            return constants[i].value;
        }
    }

    for (size_t i = 0; i < size; ++i) {
        if (strcmp(name, vars[i].name) == 0) {
            return vars[i].value;
        }
    }

    fprintf(stderr, "Unknown var\n");
    exit(1);
}

// FUNCS

typedef struct {
    const char *name;
    size_t count;
    double (*f)(double*);
} function;

double my_sin(double *args) {
    return sin(args[0]);
}

double my_cos(double *args) {
    return cos(args[0]);
}

double my_log(double *args) {
    return log(args[0]);
}

double my_pow(double *args) {
    return pow(args[0], args[1]);
}

double my_abs(double *args) {
    return fabs(args[0]);
}

const function builtin_funcs[] = {
    {"sin", 1, my_sin},
    {"cos", 1, my_cos},
    {"log", 1, my_log},
    {"pow", 2, my_pow},
    {"abs", 1, my_abs},
};

double check_function(const char *name, size_t count, double *args, function *funcs, size_t size) {
    for (size_t i = 0; i < sizeof(builtin_funcs) / sizeof(function); ++i) {
        if (strcmp(name, builtin_funcs[i].name) == 0) {
            if (builtin_funcs[i].count != count) {
                fprintf(stderr, "Invalid number of arguments\n");
                exit(1);
            }
            return builtin_funcs[i].f(args);
        }
    }

    for (size_t i = 0; i < size; ++i) {
        if (strcmp(name, funcs[i].name) == 0) {
            if (funcs[i].count != count) {
                fprintf(stderr, "Invalid number of arguments\n");
                exit(1);
            }
            return funcs[i].f(args);
        }
    }

    fprintf(stderr, "Unknown function\n");
    exit(1);
}

//

void print(ASTNode *root) {
    switch (root->type) {
        case NODE_BINARY:
            print(root->binary.left);
            printf("%s", root->binary.op);
            print(root->binary.right);
            break;
        case NODE_UNARY:
            printf("%s", root->unary.op);
            print(root->unary.operand);
            break;
        case NODE_NUMBER:
            printf("%g", root->number); break;
        case NODE_VAR:
            printf("%s", root->var); break;
        case NODE_GROUP:
            printf("("); print(root->group); printf(")"); break;
        case NODE_FUNC:
            printf("%s(", root->func.name);
            for (size_t i = 0; i < root->func.count; ++i) {
                print(root->func.args[i]);
                if (i < root->func.count - 1) {
                    printf(", ");
                }
            }
            printf(")");
            break; 
    }
}


double eval(ASTNode *root, variable *vars, size_t varsize, function *funcs, size_t funcsize) {
    switch (root->type) {
        case NODE_BINARY:
            double left = eval(root->binary.left, vars, varsize, funcs, funcsize);
            double right = eval(root->binary.right, vars, varsize, funcs, funcsize);
            switch (root->binary.type) {
                case OP_SUM:
                    return left + right;
                case OP_SUB:
                    return left - right;
                case OP_MUL:
                    return left * right;
                case OP_DIV:
                    return left / right;
                case OP_POW:
                    return pow(left, right);
            }
        case NODE_UNARY:
            double operand = eval(root->unary.operand, vars, varsize, funcs, funcsize);
            if (root->unary.type == OP_NEG) {
                return -operand;
            }
            return operand;
        case NODE_NUMBER:
            return root->number;
        case NODE_VAR:
            return check_var(root->var, vars, varsize);
        case NODE_GROUP:
            return eval(root->group, vars, varsize, funcs, funcsize);
        case NODE_FUNC:
            double args[root->func.count];
            for (size_t i = 0; i < root->func.count; ++i) {
                args[i] = eval(root->func.args[i], vars, varsize, funcs, funcsize);
            }
            return check_function(root->func.name, root->func.count, args, funcs, funcsize);
    }
}


ASTNode *create_expression(const char *input) {
    Token *tokens = tokenize(input);
    return parse(tokens);
}

// Основная функция дифференцирования
ASTNode *derivative(ASTNode *root, const char *var) {
    if (!root) return NULL;

    switch (root->type) {
        case NODE_NUMBER:
            return create_number("0");

        case NODE_VAR:
            return strcmp(root->var, var) == 0 ? 
                create_number("1") : 
                create_number("0");

        case NODE_BINARY: {
            ASTNode *left = root->binary.left;
            ASTNode *right = root->binary.right;
            ASTNode *dleft = derivative(left, var);
            ASTNode *dright = derivative(right, var);

            switch (root->binary.type) {
                case OP_SUM:
                case OP_SUB:
                    return create_binary(root->binary.type, root->binary.op, dleft, dright);

                case OP_MUL: {
                    ASTNode *term1 = create_binary(OP_MUL, "*", dleft, copy_node(right));
                    ASTNode *term2 = create_binary(OP_MUL, "*", copy_node(left), dright);
                    return create_binary(OP_SUM, "+", term1, term2);
                }

                case OP_DIV: {
                    ASTNode *num = create_binary(OP_SUB, "-",
                        create_binary(OP_MUL, "*", dleft, copy_node(right)),
                        create_binary(OP_MUL, "*", copy_node(left), dright));
                    ASTNode *den = create_binary(OP_POW, "^", copy_node(right), create_number("2"));
                    return create_binary(OP_DIV, "/", num, den);
                }

                case OP_POW: {
                    ASTNode *base = copy_node(left);
                    ASTNode *exponent = copy_node(right);
                    
                    // d(u^v)/dx = v*u^(v-1)*du + u^v*ln(u)*dv
                    ASTNode *term1 = create_binary(OP_MUL, "*", exponent,
                        create_binary(OP_MUL, "*",
                            create_binary(OP_POW, "^", base, 
                                create_binary(OP_SUB, "-", exponent, create_number("1"))),
                            derivative(left, var)));
                    
                    // return create_binary(OP_SUM, "+", term1, term1);
                    return create_unary(OP_SUM, "+", term1);
                }
            }
            break;
        }

        case NODE_UNARY: {
            ASTNode *doperand = derivative(root->unary.operand, var);
            return (root->unary.type == OP_NEG) ? 
                create_unary(OP_NEG, "-", doperand) : 
                doperand;
        }

        case NODE_FUNC: {
            if (root->func.count != 1) {
                fprintf(stderr, "Unsupported function arity\n");
                exit(1);
            }

            ASTNode *arg = root->func.args[0];
            ASTNode *darg = derivative(arg, var);
            const char *name = root->func.name;

            if (strcmp(name, "sin") == 0) {
                return create_binary(OP_MUL, "*",
                    create_func("cos", 1, (ASTNode*[]){copy_node(arg)}), darg);
            } 
            else if (strcmp(name, "cos") == 0) {
                return create_binary(OP_MUL, "*",
                    create_unary(OP_NEG, "-", create_func("sin", 1, (ASTNode*[]){copy_node(arg)})),darg);
            }
            else if (strcmp(name, "exp") == 0) {
                return create_binary(OP_MUL, "*", copy_node(root), darg);
            }
            else if (strcmp(name, "log") == 0) {
                return create_binary(OP_DIV, "/", darg, copy_node(arg));
            }
            
            else {
                fprintf(stderr, "Unsupported function: %s\n", name);
                exit(1);
            }
            break;
        }

        case NODE_GROUP:
            return derivative(root->group, var);

        default:
            fprintf(stderr, "Unsupported node type\n");
            exit(1);
    }
    return NULL; // Добавлено для предотвращения предупреждений компилятора
}

// Вспомогательные функции
int is_zero(ASTNode *node) {
    return node->type == NODE_NUMBER && node->number == 0.0;
}

int is_one(ASTNode *node) {
    return node->type == NODE_NUMBER && node->number == 1.0;
}

void free_tree(ASTNode *node) {
    if (!node) return;
    switch (node->type) {
        case NODE_BINARY:
            free_tree(node->binary.left);
            free_tree(node->binary.right);
            break;
        case NODE_UNARY:
            free_tree(node->unary.operand);
            break;
        case NODE_FUNC:
            for (size_t i = 0; i < node->func.count; ++i) {
                free_tree(node->func.args[i]);
            }
            free(node->func.args);
            break;
        case NODE_GROUP:
            free_tree(node->group);
            break;
        default: break;
    }
    free(node);
}



// Функция упрощения AST (дополнение к ast.h)
ASTNode *simplify(ASTNode *node) {
    if (!node) return NULL;

    // Рекурсивное упрощение дочерних узлов
    switch (node->type) {
        case NODE_BINARY: {
            node->binary.left = simplify(node->binary.left);
            node->binary.right = simplify(node->binary.right);
            
            // Численные упрощения
            if (node->binary.left->type == NODE_NUMBER && node->binary.right->type == NODE_NUMBER) {
                double a = node->binary.left->number;
                double b = node->binary.right->number;
                double res;
                switch (node->binary.type) {
                    case OP_SUM: res = a + b; break;
                    case OP_SUB: res = a - b; break;
                    case OP_MUL: res = a * b; break;
                    case OP_DIV: res = a / b; break;
                    case OP_POW: res = pow(a, b); break;
                    default: return node;
                }
                ASTNode *num = create_number("0");
                num->number = res;
                free_tree(node);
                return num;
            }

            // Алгебраические правила
            switch (node->binary.type) {
                case OP_SUM:
                    if (is_zero(node->binary.left)) {
                        free_tree(node->binary.left);
                        ASTNode *right = node->binary.right;
                        free(node);
                        return right;
                    }
                    if (is_zero(node->binary.right)) {
                        free_tree(node->binary.right);
                        ASTNode *left = node->binary.left;
                        free(node);
                        return left;
                    }
                    break;

                case OP_MUL: {
                    int left_zero = is_zero(node->binary.left);
                    int right_zero = is_zero(node->binary.right);
                    
                    if (left_zero || right_zero) {
                        free_tree(node);
                        return create_number("0");
                    }
                    if (is_one(node->binary.left)) {
                        free_tree(node->binary.left);
                        ASTNode *right = node->binary.right;
                        free(node);
                        return right;
                    }
                    if (is_one(node->binary.right)) {
                        free_tree(node->binary.right);
                        ASTNode *left = node->binary.left;
                        free(node);
                        return left;
                    }
                    break;
                }

                case OP_POW:
                    if (is_one(node->binary.right)) {
                        free_tree(node->binary.right);
                        ASTNode *base = node->binary.left;
                        free(node);
                        return base;
                    }
                    if (is_zero(node->binary.right)) {
                        free_tree(node);
                        return create_number("1");
                    }
                    break;
            }
            break;
        }

        case NODE_UNARY:
            node->unary.operand = simplify(node->unary.operand);
            if (node->unary.type == OP_NEG && node->unary.operand->type == NODE_NUMBER) {
                double val = -node->unary.operand->number;
                free_tree(node);
                ASTNode *num = create_number("0");
                num->number = val;
                return num;
            }
            break;

        case NODE_FUNC:
            for (size_t i = 0; i < node->func.count; ++i)
                node->func.args[i] = simplify(node->func.args[i]);
            break;

        case NODE_GROUP: {
            ASTNode *inner = simplify(node->group);
            free(node);
            return inner; // Убираем ненужные скобки
        }

        default: break;
    }

    return node;
}


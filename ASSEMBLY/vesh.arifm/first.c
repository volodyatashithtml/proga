/*

1 бит под знак, потом экспонента и число маттиссы 

(-1)^s mant * 2^exp


float
1 знак
8 экпонента
23 мантисса

double 
1 
11 
52




SSE(streaming SIMD extensions) - расширение для работы с векторными данными, 
SIMD - Single Instruction Multiple Data
(крутой float), еще появились AVX(векторные операции)


для float нужны регистры с индексом 
xmm 16 байт
ymm 32 байта
zmm 64 байта
________________________________


mov не пододйдет для векторных регистров, нужно использовать специальные командs

movs[s/d]  xmm1/mem[32/64] xmm/mem[32/64] //move scalar [single/double]

add s[s/d]          addp[s/d]
sub                 andp[s/d]
mul                 orp[s/d]
div                 xorps[s/d] 
                    notp[s/d]  



mov[a/u]p[s/d] // а или у проверка на выравивание по 16 байт, p-vector, s/d scalar or double


sqrts[s/d]
mins[s/d]
maxs[s/d]

movdq[a/u]


ДЗ
1)Получить знак числа
2)с помощью формулы тейлора вычислить алгоритм до точности 0.001


______________________________________
Сравнения

comis[s/d]    ZF
ucomis[s/d]   CF
              PF
























































*/
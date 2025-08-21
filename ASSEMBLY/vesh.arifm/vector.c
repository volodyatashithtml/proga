/*

SSE   операциии 

addss

AVX - веткорная
vaddss (отличие буквой v)

addss может работать с  xmm регистрами



для вектор регистров подключается поддержка ymm регистров
ДЗ:  Узнать поддерживает ли мой ноут AVX512

Все SSE инструкцию используют два операнта dst, src (dst * src -> dst)



Многие AVX инструкции используют 3 операнта dst, src1, src2 (dst * src1 -> src2)


например vmovss dst, src1, src2(нахуя это нужно?)(src1 нужен для переноса большей части данных в регистры, а не для вычислений)
____________________________________________________________________________________________________

                AVX
        float          int
    vec      scalar
     |  
vmov[a/u]p[s/d] ymm, ymm/m256
vadd[a/u]p[s/d] dst, src1, src2
vsqrtp[s/d] dst, src


avx - float - scalar
|
vmovs[s/d] 
vadds[s/d]
vsqrts[s/d]




// a/u - выравнивание по 16 байт

vpermil 
vshuf
vunpck
vblend
vbroadcast
vectractf128
vinstertf128





*/

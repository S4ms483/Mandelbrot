# Множество Мандельброта

## Цель работы

Отрисовка множества Мандельброта с тремя уровнями оптимизации и оценки их эффективности.

## Определение

Множество Мандельброта — множество точек **z<sub>0</sub>** на комплексной плоскости, для которых рекуррентное соотношение **z<sub>n+1</sub> = z<sub>n</sub><sup>2</sup> + z<sub>0</sub>** задаёт ограниченную последовательность. Таким образом, все эти точки не выходят за пределы како-то ограниченной области на комплексной плоскости.

На изображении цвет каждой точки зависит от итерации, на которой элемент последовательности вылетает за пределы характерной окружности, с радиусом которой сравнивается расстояние от точки до начала отсчёта.


## Уровни Оптимизации

### Базовая версия

За одну итерацию цилка считалось значение только одной точки. Она считалась "не вылетевшей", пока лежала в пределах доверительной окружности. Количество расчетов для одной точки было ограничено сверху.

Код базовой версии:

```c
for (int iy = 0; iy < scrnHeight; iy++) {
              
        float x0 = (            *x_start - 300.f) * dx;
        float y0 = ((float)iy + *y_start - 300.f) * dy;

        for (int ix = 0; ix < scrnWidth; ix++, x0 += dx) {
            float x = x0,
                  y = y0;

            int N = 0;

            for (; N < nMax; N++) {
                float x2 = x * x,
                      y2 = y * y,
                      xy = x * y;

                float r2 = x2 + y2;

                if (r2 > r2Max) break;

                x = x2 - y2 + x0;
                y = xy + xy + y0;

            }

            sf::Color color;
            if (N < nMax) {
                double i = (((float)N / (float)nMax)) * 255.f;
                color = sf::Color(i*2, i/1.5, i*2, 255);
            }

            else { color = sf::Color(); }
            
            (*src)[ix + iy * scrnWidth].position = {ix, iy};
            (*src)[ix + iy * scrnWidth].color = color;
        }
    }
```

### Версия с массивами

В этой версии за одну итерацию цикла обрабатывается массив из 16 элементов, что позволяет компилятору при наличии флага оптимизации `-O2` или `-O3` заменить работу с массивами на работу с 128- и 256-битными регистрами.

Код:

```c
void PrintSetLoopUnroll (float* x_start, float* y_start, sf::VertexArray* src) {
    float xc = ((float)scrnWidth  + *x_start - 300.f) / 2;
    float yc = ((float)scrnHeight + *y_start - 300.f) / 2;

    for (int iy = 0; iy < scrnHeight; iy++) {    
        float x0 = (            *x_start - 300.f) * dx;
        float y0 = ((float)iy + *y_start - 300.f) * dy;
        
        for (int ix = 0; ix < scrnWidth; x0 += dx*nElements) {
            float X0[nElements] = {}; for (int i = 0; i < nElements; i++) {X0[i] = x0;}
            float Dx[nElements] = {}; for (int i = 0; i < nElements; i++) {Dx[i] = dx*i;}
            for (int i = 0; i < nElements; i++) {X0[i] = X0[i] + Dx[i];}
            float Y0[nElements] = {}; for (int i = 0; i < nElements; i++) {Y0[i] = y0;}
            
            float X[nElements] = {}; for (int i = 0; i < nElements; i++) {X[i] = X0[i];}
            float Y[nElements] = {}; for (int i = 0; i < nElements; i++) {Y[i] = Y0[i];}
            int N[nElements] = {0};

            for (int n = 0; n < nMax; n++) {
                float X2[nElements] = {}; for (int i = 0; i < nElements; i++) {X2[i] = X[i] * X[i];}
                float Y2[nElements] = {}; for (int i = 0; i < nElements; i++) {Y2[i] = Y[i] * Y[i];}
                float XY[nElements] = {}; for (int i = 0; i < nElements; i++) {XY[i] = X[i] * Y[i];}

                float R2[nElements] = {}; for (int i = 0; i < nElements; i++) {R2[i] = X2[i] + Y2[i];}

                int cmp[nElements] = {};
                for (int i = 0; i < nElements; i++) {cmp[i] = (R2[i] <= r2Max); N[i] += cmp[i];}

                int mask = 0;
                for (int i = 0; i < nElements; i++) mask |= (cmp[i] << i);
                if (!mask) break;

                for (int i = 0; i < nElements; i++) X[i] = X2[i] - Y2[i] + X0[i];
                for (int i = 0; i < nElements; i++) Y[i] = XY[i] + XY[i] + Y0[i];
            }

            for (int i = 0; i < nElements; i++, ix++) {
                sf::Color color;
                if (N[i] < nMax) {
                    double I = (((float)N[i] / (float)nMax)) * 255.f;
                    color = sf::Color(I*2, I/1.5, I*2, 255);
                }

                else { color = sf::Color(); }

                (*src)[ix + iy * scrnWidth].position = {ix, iy};
                (*src)[ix + iy * scrnWidth].color = color;
            }
        }
    }
}   
```


### Версия с SIMD инструкциями
Обычные инструкции были заменены на инструкции `intrinsic` (в моем случае 512-битные), которые позволяют работать с векторами из 16 чисел за один цикл. 

Код: 

```c
void PrintSetVector (float* x_start, float* y_start, sf::VertexArray* src) {
    float xc = ((float)scrnWidth  + *x_start - 300.f) / 2;
    float yc = ((float)scrnHeight + *y_start - 300.f) / 2;

    int* nArray = (int*)calloc(nElements, sizeof(int));
    float* cmpArray = (float*)calloc(nElements, sizeof(__m128));

    __m512 R2Max = _mm512_set1_ps(r2Max);

    for (int iy = 0; iy < scrnHeight; iy++) {
        float x0 = (            *x_start - 300.f) * dx;
        float y0 = ((float)iy + *y_start - 300.f) * dy;

        for (int ix = 0; ix < scrnWidth; x0 += dx*nElements) {
            __m512 X0 = _mm512_set1_ps(x0);
            __m512 DX = _mm512_set1_ps(dx);

            DX = _mm512_mul_ps(DX, multiply);
            X0 = _mm512_add_ps(DX, X0);
 
            __m512 Y0 = _mm512_set1_ps(y0);

            __m512 X = X0;
            __m512 Y = Y0;

            __m512i N = _mm512_setzero_si512 ();

            for (int n = 0; n < nMax; n++) {
                __m512 X2 = _mm512_mul_ps(X, X);
                __m512 Y2 = _mm512_mul_ps(Y, Y);
                __m512 XY = _mm512_mul_ps(X, Y);

                __m512 R2 = _mm512_add_ps(X2, Y2);  
                
                __mmask16 Cmp_mask = _mm512_cmple_ps_mask(R2, R2Max);
                __m512i Cmp = _mm512_maskz_set1_epi32(Cmp_mask, 1);
                
                int mask = _mm512_mask2int(Cmp_mask);

                if (!mask) break;

                N = _mm512_add_epi32(N, Cmp);

                X = _mm512_add_ps(X2, X0);
                X = _mm512_sub_ps(X, Y2);

                Y = _mm512_add_ps(XY, XY);
                Y = _mm512_add_ps(Y, Y0);
            }

            _mm512_storeu_si512((__m512i*)nArray, N);
            for (int i = 0; i < nElements; i++, ix++) {
                sf::Color color;
                if (nArray[i] < nMax) {
                    double I = (((float)nArray[i] / (float)nMax)) * 255.f;
                    color = sf::Color(I*2, I/1.5, I*2, 255);
                }

                else { color = sf::Color(); }

                (*src)[ix + iy * scrnWidth].position = {ix, iy};
                (*src)[ix + iy * scrnWidth].color = color;
            }
        }
    }
}
```


##### Параметры тестирования

Тестировать будем с флагом компиляции -O3 и -O0, чтобы выяснить, как влияет оптимизация кода как самим программистом, так и компилятором на скорость вычислений. 
В качестве единицы производительности будем считать количество циклов, необходимых для вычисления 800 * 600 = 480000 пикселей.
Замер производительности будем производить с помощью intrinsic инструкции `_rdtsc()`, которая возвращает значение счетчика TSC (количество тактов с момента последнего сброса процессора). Она будет вызываться до и после вычислений, а в текстовый файл сразу после этого будет записываться разность этих двух чисел. 
Построим графики по полученным числам и оценим по ним результаты. 


<table>
    <thead>
        <tr>
            <th align="center" >Реализация</th>
            <th align="center">Задержка, потраченная на обработку одного кадра, в тактах *10<sup>7</sup> в зависимости от номера итерации</th>
        </tr>
    </thead>
    <tbody>
        <tr>
            <td align="center">Базовая реализация</td>
            <td align="center">
            <img src="data/1.png" alt="Фото">
            </td>
        </tr>
        <tr>
            <td align="center">Реализация на массивах</td>
            <td align="center">
            <img src="data/2.png" alt="Фото">
            </td>
        </tr>
        <tr>
            <td align="center">Реализация с использованием SIMD</td>
            <td align="center">
            <img src="data/3.png" alt="Фото">
            </td>
        </tr>
    </tbody>
</table>


#### Анализ

Первое, что бросается в глаза на графиках - отличие реализации на массивах от двух других, а именно отличие по времени задержки при разных флагах компиляции: при флаге -O3 программа занимает более чем в два раза дольше времени. 
Рассмотрим фрагменты ассемблерного кода, генерируемого в этих двух случаях на примере строчки 

```c
float X2[nElements] = {}; for (int i = 0; i < nElements; i++) {X2[i] = X[i] * X[i];}
```

С флагом -O2 ее аналог на ассемблере выглядит следующим образом:
![O2](readme_images/array-O2.png)

В то время как с флагом -O3:
![O3](readme_images/array-O3.png)

В первом фрагменте единственная примененная компилятором оптимизация - замена массивов на 128-битные регистры, в то время как на втором помимо этого развернут цикл. Эти отлчия встречаются много раз и, скорее всего, из-за частых обращений в память, программа стала медленнее. 
Это является хорошим примером сути уровня -O3 - применяются дополнительные оптимизации, но не гарантируется улучшение производительности. 

### Вывод

#### При использовании флага компиляции -O2

Использование SIMD и массивов при вычислении множества Мандельброта дало более чем трехкратный прирост производительности по сравнению с первым варинатом. Реализация на массивах лишь немного уступала реализации на SIMD по скорости.

#### При использовании флага компиляции -O3

Вариант с использованием SIMD показал такие же результаты, однако из-за дополнительной оптимизации компилятора вариант с массивами стал ей значительно уступать и почти сравнялся по времени с "наивной" реализацией из-за частых обращений в память, это является примером неэффективности некоторых оптимизаций.
#include "visual.h"

#include <stdio.h>
#include <SFML/Graphics.hpp>
#include <immintrin.h>
#include <x86intrin.h>


void PrintSet(float* x_start, float* y_start, sf::VertexArray* src) {
    float xc = ((float)scrnWidth  + *x_start - 300.f) / 2;
    float yc = ((float)scrnHeight + *y_start - 300.f) / 2;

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
}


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
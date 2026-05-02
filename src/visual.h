#include <stdio.h>
#include <SFML/Graphics.hpp>
#include <immintrin.h>

const int scrnWidth = 800;
const int scrnHeight = 600;
const float dx = 0.01f;
const float dy = 0.01f;
const int r2Max = 127*127;
const int nMax = 256;

const int nElements = 16;
const int frequency = 2000000000;

const __m512 multiply = _mm512_set_ps(15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0);
const __m512 zeros = _mm512_set1_ps(0);
const __m512 minus = _mm512_set1_ps(-1);
const __m512 one = _mm512_set1_ps(1);

void PrintSet(float* x_start, float* y_start, sf::VertexArray* src);
void PrintSetLoopUnroll (float* x_start, float* y_start, sf::VertexArray* src);
void PrintSetVector (float* x_start, float* y_start, sf::VertexArray* src);
#include <stdio.h>
#include <SFML/Graphics.hpp>

void WriteMeasuredTime(char* output_file, void (*print_func)(float* x_start, 
                                                            float* y_start, 
                                                            sf::VertexArray* src));
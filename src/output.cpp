#include <stdio.h>
#include <assert.h>
#include <SFML/Graphics.hpp>

#include "visual.h"

void WriteMeasuredTime(char* output_file, void (*print_func)(float* x_start, 
                                                            float* y_start, 
                                                            sf::VertexArray* src)) {

    sf::RenderWindow window(sf::VideoMode({scrnWidth, scrnHeight}), "My window");
    sf::VertexArray src(sf::PrimitiveType::Points, scrnWidth * scrnHeight);

    float x_start = 0;
    float y_start = 0;

    FILE* fptr = fopen(output_file, "w");
    assert(fptr != NULL);
    int n = 0;

    unsigned long long start_time;
    unsigned long long  end_time;

    sf::Event event;
    while (window.isOpen()) {
        while (window.pollEvent(event)) {
            if ((event.type == sf::Event::Closed)) {
                window.close();
            }

            switch (event.type)
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) { x_start -= 15; }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) { x_start += 15; }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) { y_start += 15; }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) { y_start -= 15; }
        }
            
        start_time = __rdtsc();
        print_func(&x_start, &y_start, &src);
        end_time = __rdtsc();
        // if (n < 5) break;

        fprintf(fptr, "%0.0lld\n", (end_time - start_time));
        n++;
        if (n == 100) window.close();

        window.clear();
        window.draw(src);
        window.display();
    }

    fclose(fptr);
}
mkdir -p obj src 
g++ -c src/output.cpp -o obj/output.o -O3 -march=native -DNDEBUG
g++ -c src/visual.cpp -o obj/visual.o -O3 -march=native -DNDEBUG
g++ -c src/main.cpp -o obj/main.o -O3 -march=native -DNDEBUG
g++ -I/usr/include obj/main.o obj/visual.o obj/output.o -lsfml-graphics -lsfml-system -lsfml-window -o nya 
taskset -c 3 ./nya
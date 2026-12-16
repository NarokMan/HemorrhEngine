main:
	g++ main.cpp Window.o -o editor `pkg-config --cflags --libs sdl3` -lSDL3_image -lSDL3_ttf -lSDL3_mixer -lm
window:
	g++ -c Window.cpp
clean:
	rm *.o
	rm editor
all:
	g++ -c Window.cpp
	g++ main.cpp Window.o -o editor `pkg-config --cflags --libs sdl3` -lSDL3_image -lSDL3_ttf -lSDL3_mixer -lm

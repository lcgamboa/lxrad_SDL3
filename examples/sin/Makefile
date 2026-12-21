CC = g++
FLAGS = -Wall -O2 `lxrad_SDL3-config --cxxflags`

OBJS = psin.o sin1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -osin `lxrad_SDL3-config --libs` ../../../lunasvg/build/liblunasvg.a

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./sin

install:

clean:
	rm -f sin *.o core

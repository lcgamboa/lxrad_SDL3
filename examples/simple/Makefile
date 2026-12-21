CC = g++
FLAGS = -Wall -O0 -ggdb `lxrad_SDL3-config --cxxflags`

OBJS = psimple.o simple1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -osimple `lxrad_SDL3-config --libs` 

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./simple

install:

clean:
	rm -f simple *.o core

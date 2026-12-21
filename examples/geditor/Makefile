CC = g++
FLAGS = -Wall -O2 `lxrad_SDL3-config --cxxflags`

OBJS = pgeditor.o geditor1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -ogeditor `lxrad_SDL3-config --libs`

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./geditor

install:

clean:
	rm -f geditor *.o core

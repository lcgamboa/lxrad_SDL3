CC = g++
FLAGS = -Wall -ggdb `lxrad_SDL3-config --cxxflags` 

OBJS = pmotor.o motor1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -omotor `lxrad_SDL3-config --libs`

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./motor

install:

clean:
	rm -f motor *.o core

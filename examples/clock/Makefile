CC = g++
FLAGS = -Wall -O2 `lxrad_SDL3-config --cxxflags`

OBJS = pclock.o clock1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -oclock `lxrad_SDL3-config --libs`

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./clock

install:

clean:
	rm -f clock *.o core

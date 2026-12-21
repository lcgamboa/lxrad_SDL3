CC = g++
FLAGS = -Wall -O2 `lxrad_SDL3-config --cxxflags`

OBJS = peditor.o editor1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -oeditor `lxrad_SDL3-config --libs`

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./editor

install:

clean:
	rm -f editor *.o core

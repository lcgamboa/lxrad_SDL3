CC = g++
FLAGS = -Wall -O2 `lxrad_SDL3-config --cxxflags`

OBJS = pLCDfont.o LCDfont1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -oLCDfont `lxrad_SDL3-config --libs`

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./LCDfont

install:

clean:
	rm -f LCDfont *.o core

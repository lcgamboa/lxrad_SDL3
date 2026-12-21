CC = g++
FLAGS = -Wall -O2 `lxrad_SDL3-config --cxxflags`

OBJS = pimageview.o imageview1.o  


all: $(OBJS)
	$(CC) $(FLAGS) $(OBJS) -oimageview `lxrad_SDL3-config --libs` ../../../lunasvg/build/liblunasvg.a

%.o: %.cpp
	$(CC) -c $(FLAGS) $< 

run: all
	./imageview

install:

clean:
	rm -f imageview *.o core

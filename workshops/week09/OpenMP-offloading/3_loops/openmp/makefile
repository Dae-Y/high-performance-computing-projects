.RECIPEPREFIX := >

CC=cc
CFLAGS=-O3 -fopenmp
LIBS=
TARGET=laplace

all: $(TARGET)

laplace.o: laplace.c
>$(CC) $(CFLAGS) -c -o $@ $<

laplace: laplace.o
>$(CC) $(CFLAGS) $(LIBS) -o $@ $^

clean:
>rm -f $(TARGET) *.o

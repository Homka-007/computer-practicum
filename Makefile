GCC = gcc
AR = ar

.PHONY: all clean lab1 lab2 lab3

all: lab1 lab2 lab3

# lab1
lab1: lab1/task1.exe lab1/prog2_lib.exe lab1/prog3_lib.exe

lab1/task1.exe: lab1/task1.c
	$(GCC) -o $@ lab1/task1.c

lab1/io_arr.o: lab1/io_arr.c
	$(GCC) -c -o $@ lab1/io_arr.c

lab1/task2.o: lab1/task2.c
	$(GCC) -c -o $@ lab1/task2.c

lab1/task3.o: lab1/task3.c
	$(GCC) -c -o $@ lab1/task3.c

lab1/prog2.o: lab1/prog2.c
	$(GCC) -c -o $@ lab1/prog2.c

lab1/prog3.o: lab1/prog3.c
	$(GCC) -c -o $@ lab1/prog3.c

lab1/libarray.a: lab1/io_arr.o lab1/task2.o lab1/task3.o
	$(AR) crs $@ lab1/io_arr.o lab1/task2.o lab1/task3.o

lab1/prog2_lib.exe: lab1/prog2.o lab1/libarray.a
	$(GCC) -o $@ lab1/prog2.o -Llab1 -larray

lab1/prog3_lib.exe: lab1/prog3.o lab1/libarray.a
	$(GCC) -o $@ lab1/prog3.o -Llab1 -larray

# lab2
lab2: lab2/prog1.exe lab2/prog2.exe lab2/prog3.exe

lab2/prog1.exe: lab2/prog1.c
	$(GCC) -g -o $@ lab2/prog1.c

lab2/str_io.o: lab2/str_io.c
	$(GCC) -g -c -o $@ lab2/str_io.c

lab2/prog2.o: lab2/prog2.c
	$(GCC) -g -c -o $@ lab2/prog2.c

lab2/prog2.exe: lab2/prog2.o lab2/str_io.o
	$(GCC) -g -o $@ lab2/prog2.o lab2/str_io.o

lab2/libstrio.a: lab2/str_io.o
	$(AR) crs $@ lab2/str_io.o

lab2/prog3.o: lab2/prog3.c
	$(GCC) -g -c -o $@ lab2/prog3.c

lab2/prog3.exe: lab2/prog3.o lab2/libstrio.a
	$(GCC) -g -o $@ lab2/prog3.o -Llab2 -lstrio

# lab3
lab3: lab3/libarr.dll lab3/libmatr.dll lab3/main.exe

lab3/libarr.dll: lab3/arr_task.c
	$(GCC) -shared -o $@ lab3/arr_task.c

lab3/libmatr.dll: lab3/matr_task.c
	$(GCC) -shared -o $@ lab3/matr_task.c

lab3/main.exe: lab3/main.c
	$(GCC) -o $@ lab3/main.c

# clean
clean:
	del lab1\*.o lab1\*.exe lab1\*.a lab2\*.o lab2\*.exe lab2\*.a lab3\*.dll lab3\*.exe
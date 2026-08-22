OBJ := $(patsubst %.c,%.o,$(wildcard *.c))

addressbook.exe: $(OBJ)
	gcc -o $@ $^

clean:
	rm -f *.o *.exe
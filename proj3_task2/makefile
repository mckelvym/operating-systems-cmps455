CC=g++
CPPFLAGS=-Wall -Werror
CFLAGS=-I/usr/include -L/usr/lib
LDFLAGS=
BINDIR=~/bin
PROGS=file_protection
SOURCES=$(wildcard *.C)
OBJECTS=$(SOURCES:.C=.o)

file_protection : ${OBJECTS}
	${CC} ${CPPFLAGS} -o $@ ${OBJECTS} ${CFLAGS} ${LDFLAGS}

all: ${PROGS}
	make install -s
clean:
	rm -f ${PROGS} *.o *~
install:
	cp ${PROGS} ${BINDIR}

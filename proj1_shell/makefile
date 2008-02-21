CC=cc
CFLAGS=-I/usr/include -L/usr/lib
LDFLAGS=
BINDIR=~/bin
PROGS=simple_sh

SOURCES=*.c
OBJECTS=$(SOURCES:.c=.o)

default: all

simple_sh : ${OBJECTS}
	${CC} -o $@ ${OBJECTS} ${CFLAGS} ${LDFLAGS}


all: ${PROGS}
	make install
clean:
	rm -f ${PROGS} *.o *~
install:
	cp ${PROGS} ${BINDIR}
	chmod 755 ${BINDIR}/${PROGS}

CC=cc
CFLAGS=-I/usr/include -L/usr/lib
LDFLAGS=
BINDIR=$(HOME)/bin
PROGS=simple_sh

SOURCES=simple_sh.c
OBJECTS=$(SOURCES:.c=.o)

default: all

simple_sh : ${OBJECTS}
	${CC} -o $@ ${OBJECTS} ${CFLAGS} ${LDFLAGS}


all: ${PROGS}
	make install
clean:
	rm -f ${PROGS} *.o *~
install:
	mkdir -p ${BINDIR}
	cp ${PROGS} ${BINDIR}
	chmod 755 ${BINDIR}/${PROGS}

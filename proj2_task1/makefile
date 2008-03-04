# Copyright (C) 2008 Mark McKelvy

# Makefile for .java sources. Will compile to .class files, create a
# .jar file, and create an executable script that will search for .jar
# file first then main executable .class file next. Only
# editing/additions that needs to be made to this file are
# (optionally) included jar files, such as images, specified in the
# JARFILES variable.


CC=javac
CFLAGS=-g
JAVA=/usr/bin/java
JAR=/usr/bin/jar
JARFLAGS=cmf
JARMANIFEST=manifest.mf
CHMOD=chmod 755
SOURCES = $(wildcard *.java)
CLASSES = $(SOURCES:.java=.class)
JARFILES =
BINS = $(shell grep -r "public static void main" $(SOURCES) | awk 'BEGIN{FS=".java";ORS=" "}{print $$1}')
JARS = $(BINS:=.jar)

default: classes jar exec
all:	classes-all jar exec

classes: $(CLASSES)

.SUFFIXES: .java .class
.java.class:
	@echo Compiling $<; \
	$(CC) $(CFLAGS) $*.java


classes-all:
	@for source in $(SOURCES); do \
		echo Compiling $$source ; \
		$(CC) $(CFLAGS) $$source ; \
	done


jar:	
	@for class in $(CLASSES); do \
		if [ ! -f $$class ] ; then \
			echo One or more *.class files missing, updating... ; \
			make ; \
			exit ; \
		fi ; \
	done ; \
	for jfile in $(JARFILES); do \
		if [ ! -f $$jfile ] ; then \
			echo One or more jar file dependency files missing. ; \
			exit ; \
		fi ; \
	done ; \
	for exec in $(BINS); do \
		echo "Main-Class: $$exec" > $(JARMANIFEST) ; \
		$(JAR) $(JARFLAGS) $(JARMANIFEST) $${exec}.jar $(CLASSES) ; \
		$(RM) $(JARMANIFEST) ; \
		echo "Created: $${exec}.jar" ; \
	done

exec:
	@for exec in $(BINS); do \
		echo "#!/bin/bash\n\n\
		if [ -f $${exec}.jar ] ; then\n\
			echo java -jar $${exec}.jar $$*\n\
			java -jar $${exec}.jar \$$*\n\
		else\n\
			if [ -f $${exec}.class ] ; then\n\
				echo java $${exec} $$*\n\
				java $${exec} \$$*\n\
			else\n\
				echo $${exec}.class not found.\n\
			fi\n\
		fi" > $$exec ; \
		$(CHMOD) $$exec ; \
		echo "Execute: $$exec" ; \
	done

clean:	
	$(RM) $(CLASSES) $(BINS) $(JARS) *~




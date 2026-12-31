all: obj/ build/ obj/gl.c.o obj/window.c.o obj/text.c.o obj/main.c.o build/aim 
OSMODE := l

obj/: 
ifeq (${OSMODE}, l)
	mkdir -p obj
else
	mkdir obj
endif

build/: 
ifeq (${OSMODE}, l)
	mkdir -p build
else
	mkdir build
endif

obj/gl.c.o: glad/src/gl.c 
ifeq (${OSMODE}, l)
	${CC} glad/src/gl.c -c -o obj/gl.c.o -Iinclude -Iglad/include
else
	${CC} glad/src/gl.c -c -o obj/gl.c.o -Iinclude -Iglad/include
endif


obj/window.c.o: src/window.c 
ifeq (${OSMODE}, l)
	${CC} src/window.c -c -o obj/window.c.o -Iinclude -Iglad/include
else
	${CC} src/window.c -c -o obj/window.c.o -Iinclude -Iglad/include
endif


obj/text.c.o: src/text.c 
ifeq (${OSMODE}, l)
	${CC} src/text.c -c -o obj/text.c.o -Iinclude -Iglad/include
else
	${CC} src/text.c -c -o obj/text.c.o -Iinclude -Iglad/include
endif


obj/main.c.o: src/main.c 
ifeq (${OSMODE}, l)
	${CC} src/main.c -c -o obj/main.c.o -Iinclude -Iglad/include
else
	${CC} src/main.c -c -o obj/main.c.o -Iinclude -Iglad/include
endif


build/aim: obj/gl.c.o obj/window.c.o obj/text.c.o obj/main.c.o 
ifeq (${OSMODE}, l)
	${CC} obj/gl.c.o obj/window.c.o obj/text.c.o obj/main.c.o -o build/aim -lSDL3
else
	${CC} obj/gl.c.o obj/window.c.o obj/text.c.o obj/main.c.o -o build/aim -lSDL3
endif


clean:
	rm -r obj
	rm -r build
.PHONY: clean


gencommands:
	mkdir emmgtemp
ifeq (${OSMODE}, l)
	clang glad/src/gl.c  -Iinclude -Iglad/include -MJ emmgtemp/0.json -fsyntax-only
else
	clang glad/src/gl.c  -Iinclude -Iglad/include -MJ emmgtemp/0.json -fsyntax-only
endif
ifeq (${OSMODE}, l)
	clang src/window.c  -Iinclude -Iglad/include -MJ emmgtemp/1.json -fsyntax-only
else
	clang src/window.c  -Iinclude -Iglad/include -MJ emmgtemp/1.json -fsyntax-only
endif
ifeq (${OSMODE}, l)
	clang src/text.c  -Iinclude -Iglad/include -MJ emmgtemp/2.json -fsyntax-only
else
	clang src/text.c  -Iinclude -Iglad/include -MJ emmgtemp/2.json -fsyntax-only
endif
ifeq (${OSMODE}, l)
	clang src/main.c  -Iinclude -Iglad/include -MJ emmgtemp/3.json -fsyntax-only
else
	clang src/main.c  -Iinclude -Iglad/include -MJ emmgtemp/3.json -fsyntax-only
endif
# not cross platform here sad i think
	echo [ > emmgtemp/[
	echo ] > emmgtemp/]
	cat emmgtemp/[ emmgtemp/*.json emmgtemp/] > compile_commands.json
	rm -r emmgtemp

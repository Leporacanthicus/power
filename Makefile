CXX = clang++

DEBUG ?= -g -O0

CXXFLAGS  = -Wall -Werror -Wextra -std=c++17 
CXXFLAGS += ${DEBUG}

all: power

.cpp.o:
	${CXX} ${CXXFLAGS} ${CXX_EXTRA} -c -o $@ $<

power.o: power.cpp ratio.h csvparse.h

power: power.o csvparse.o
	${CXX} -O0 -Wall -Wextra -std=c++20 -o $@ $+ -lpthread

.PHONY: clean
clean:
	-rm power
	-rm power.o csvparse.o

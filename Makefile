
CXX := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -g
CPPFLAGS := -Irsc -MMD -MP

SRCS := $(wildcard src/*.cpp)
OBJS := $(SRCS:src/%.cpp=build/%.o)
LIB_OBJS := $(filter-out build/main.o,$(OBJS))

TESTS := $(patsubst tests/%.cpp,build/%,$(wildcard tests/test_*.cpp))

.PHONY: all run test clean
all: build/calc
build/calc: $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@
build/%.o: src/%.cpp
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@
build/test_%: tests/test_%.cpp $(LIB_OBJS)
	@mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LIB_OBJS) -o $@
run: build/calc
	./build/calc
test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done
clean:
	rm -rf build
-include $(wildcard build/*.d)
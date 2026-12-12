CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -DDVL_PROFILING_ENABLED=0

TARGET := dvl-tests
TEST_SOURCES := main.cpp $(wildcard math/*.cpp) $(wildcard anim/*.cpp) $(wildcard physics/*.cpp)
DVL_SOURCES := ../src/math/mat.cpp ../src/math/math.cpp ../src/math/quat.cpp ../src/math/vec.cpp ../src/anim/anim.cpp ../src/physics/intersection.cpp

.PHONY: all run clean

all: $(TARGET)

HEADERS := $(shell find ../include -name '*.h')

$(TARGET): $(HEADERS) $(TEST_SOURCES) $(DVL_SOURCES) unit_test.h Makefile
	$(CXX) $(CXXFLAGS) -I../include $(TEST_SOURCES) $(DVL_SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

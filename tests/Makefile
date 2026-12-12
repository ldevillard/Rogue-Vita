CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -Werror -DDVL_PROFILING_ENABLED=0

TARGET := engine-tests
TEST_SOURCES := $(shell find . -type f -name '*.cpp')
ENGINE_SOURCES := $(shell find ../src/engine -type f -name '*.cpp')
DVL_SOURCES := $(shell find ../dvl/src -type f -name '*.cpp' ! -path '*/vita/*' ! -path '*/vitagl/*')
LIBS := -lglfw -lGLEW

ifeq ($(shell uname -s),Darwin)
BREW_PREFIX := $(shell brew --prefix)
CXXFLAGS += -I$(BREW_PREFIX)/include -DGL_SILENCE_DEPRECATION
LIBS += -L$(BREW_PREFIX)/lib -framework OpenGL
else
LIBS += -lGL -ldl -pthread
endif

.PHONY: all run clean

all: $(TARGET)

HEADERS := $(shell find ../include ../dvl/include ../dvl/src -name '*.h')

$(TARGET): $(HEADERS) $(TEST_SOURCES) $(ENGINE_SOURCES) $(DVL_SOURCES) ../dvl/tests/unit_test.h Makefile
	$(CXX) $(CXXFLAGS) -I../include -I../dvl/include -I../dvl/tests $(TEST_SOURCES) $(ENGINE_SOURCES) $(DVL_SOURCES) $(LIBS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

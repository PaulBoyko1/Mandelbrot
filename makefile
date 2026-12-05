CXX ?= g++
PKG_CONFIG ?= pkg-config
TARGET ?= mandelbrot

SFML_MODULES = sfml-graphics sfml-window sfml-system
SFML_CFLAGS ?= $(shell $(PKG_CONFIG) --cflags $(SFML_MODULES))
SFML_LIBS ?= $(shell $(PKG_CONFIG) --libs $(SFML_MODULES))

SRC = main.cpp ComplexPlane.cpp
OBJ = $(SRC:.cpp=.o)

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^ $(SFML_LIBS) $(LDLIBS)

%.o: %.cpp ComplexPlane.h
	$(CXX) $(CPPFLAGS) $(SFML_CFLAGS) $(CXXFLAGS) -std=c++17 -c $< -o $@

clean:
	$(RM) $(OBJ) $(TARGET) $(TARGET).exe

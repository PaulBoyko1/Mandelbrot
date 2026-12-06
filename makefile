CXX ?= g++
PKG_CONFIG ?= pkg-config
TARGET ?= mandelbrot
TEST_TARGET = fractal-math-test
RENDER_TEST = fractal-render-test

SFML_MODULES = sfml-graphics sfml-window sfml-system
SFML_CFLAGS ?= $(shell $(PKG_CONFIG) --cflags $(SFML_MODULES))
SFML_LIBS ?= $(shell $(PKG_CONFIG) --libs $(SFML_MODULES))

SRC = main.cpp ComplexPlane.cpp
OBJ = $(SRC:.cpp=.o)

.PHONY: all check check-render clean
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(LDFLAGS) -o $@ $^ $(SFML_LIBS) $(LDLIBS)

%.o: %.cpp ComplexPlane.h FractalMath.h
	$(CXX) $(CPPFLAGS) $(SFML_CFLAGS) $(CXXFLAGS) -std=c++17 -c $< -o $@

check: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): tests/fractal_math.cpp FractalMath.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++17 $(LDFLAGS) -o $@ $< $(LDLIBS)

check-render: $(RENDER_TEST)
	./$(RENDER_TEST)

$(RENDER_TEST): tests/render_smoke.cpp ComplexPlane.o
	$(CXX) $(CPPFLAGS) $(SFML_CFLAGS) $(CXXFLAGS) -std=c++17 $(LDFLAGS) -o $@ $^ $(SFML_LIBS) $(LDLIBS)

clean:
	$(RM) $(OBJ) $(TARGET) $(TARGET).exe $(TEST_TARGET) $(TEST_TARGET).exe $(RENDER_TEST) $(RENDER_TEST).exe

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
SDLFLAGS = $(shell /opt/homebrew/bin/sdl2-config --cflags --libs) -L/opt/homebrew/lib -lSDL2_ttf
TARGET = pixel_mech_battle
SRCS = src/main.cpp src/Mech.cpp
OBJS = $(SRCS:.cpp=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(SDLFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(shell /opt/homebrew/bin/sdl2-config --cflags) -I/opt/homebrew/include -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

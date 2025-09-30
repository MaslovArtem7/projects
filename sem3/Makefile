CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET_APP = fraction_app
SRC_DIR = .

all: $(TARGET_APP)

$(TARGET_APP): fraction.cpp main.cpp fraction.h
	$(CXX) $(CXXFLAGS) -o $(TARGET_APP) fraction.cpp main.cpp

run: $(TARGET_APP)
	./$(TARGET_APP)

clean:
	rm -f $(TARGET_APP)

.PHONY: all run clean
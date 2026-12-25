CXX = g++
CXXFLAGS = -Wall -Wextra
SRC = main.cpp telemetry/telemetry.cpp aeb_engine/aeb_engine.cpp event_logger/event_logger.cpp
TARGET = aeb_sim

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe
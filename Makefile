CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SERVER_SRCS = main.cpp Server.cpp Communicator.cpp HashProcessor.cpp Vector.cpp Logger.cpp
TEST_SRCS = testi.cpp Vector.cpp HashProcessor.cpp Logger.cpp Communicator.cpp

SERVER_LIBS = -lboost_program_options -lcryptopp
TEST_LIBS = -lUnitTest++ -lcryptopp

TARGET = server
TEST_TARGET = testi

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SERVER_SRCS)
	$(CXX) $(CXXFLAGS) $(SERVER_SRCS) $(SERVER_LIBS) -o $(TARGET)

$(TEST_TARGET): $(TEST_SRCS)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) $(TEST_LIBS) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f server testi *.o *.log



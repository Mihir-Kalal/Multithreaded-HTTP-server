CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall -Wextra -pthread

SRCS = src/main.cpp src/server.cpp src/thread_pool.cpp src/http_parser.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = server

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

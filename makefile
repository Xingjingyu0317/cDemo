CXX = g++
CXXFLAGS = -Wall -std=c++11

TARGET = delivery_program
TEST_TARGET = test_program

SOURCES = delivery_rider.cpp moped_rider.cpp bicycle_rider.cpp
OBJECTS = $(SOURCES:.cpp=.o)

MAIN_SOURCE = main.cpp
MAIN_OBJECT = $(MAIN_SOURCE:.cpp=.o)

TEST_SOURCE = test_main.cpp
TEST_OBJECT = $(TEST_SOURCE:.cpp=.o)

.PHONY: all check clean

# 默认目标:编译主程序
all: $(TARGET)

# 链接主程序
# $@ 表示目标文件名
# $^ 表示所有依赖文件
$(TARGET): $(MAIN_OBJECT) $(OBJECTS)
	$(CXX) $^ -o $@

# 编译测试程序
$(TEST_TARGET): $(TEST_OBJECT) $(OBJECTS)
	$(CXX) $^ -o $@

# 运行测试
check: $(TEST_TARGET)
	./$(TEST_TARGET)

# 模式规则:编译.cpp文件为.o文件
# $< 表示第一个依赖文件
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 清理编译生成的文件
clean:
	rm -f $(OBJECTS) $(MAIN_OBJECT) $(TEST_OBJECT)
	rm -f $(TARGET) $(TEST_TARGET)
	rm -f *.dat

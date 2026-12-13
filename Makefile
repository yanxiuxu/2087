# 产物名必须是 code（小写）—— 评测机在仓库根目录找这个名字
# 源文件放仓库根，文件名跟仓库同名（如 1234.cpp）
# 用法：make / make run / make clean

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
LDFLAGS  ?=

TARGET   ?= code

# 根目录的 .cpp 全收，多文件也编；万一放进了子目录再兜底找一层
SOURCES := $(wildcard *.cpp)
ifeq ($(strip $(SOURCES)),)
  SOURCES := $(shell find . -maxdepth 2 -name '*.cpp' -not -path './.*' 2>/dev/null)
endif
ifeq ($(strip $(SOURCES)),)
  $(error 仓库里没有 .cpp 源文件)
endif

OBJS := $(SOURCES:.cpp=.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET) < in.txt

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)

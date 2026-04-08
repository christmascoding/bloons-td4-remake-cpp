# ============================================================
#  Bloons TD – Project Makefile  (run from project root)
# ============================================================

TARGET  = bin/bloons
TEST_TARGET = bin/tests
SRC_DIR = src
TEST_DIR = tests
OBJ_DIR = obj
TEST_OBJ_DIR = obj/tests

# Discover every .cpp under src/
SRCS := $(shell find $(SRC_DIR) -name "*.cpp" -type f)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# Test sources and objects
TEST_SRCS := $(shell find $(TEST_DIR) -name "*.cpp" -type f 2>/dev/null)
GAME_SRCS := $(filter-out $(SRC_DIR)/main.cpp,$(SRCS))
GAME_OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(TEST_OBJ_DIR)/game/%.o,$(GAME_SRCS))
TEST_OBJS := $(patsubst $(TEST_DIR)/%.cpp,$(TEST_OBJ_DIR)/%.o,$(TEST_SRCS))
TEST_DEPS := $(TEST_OBJS:.o=.d) $(GAME_OBJS:.o=.d)

# Include directories – one per subfolder's include/ dir
INCLUDE_DIRS = \
    $(SRC_DIR)/gamemanagement/include \
    $(SRC_DIR)/bloons/include \
    $(SRC_DIR)/towers/include \
    $(SRC_DIR)/projectiles/include

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g -MMD -MP \
           $(addprefix -I,$(INCLUDE_DIRS)) -I/usr/local/include -I/usr/include/freetype2 \
           -Ithird_party
ifeq ($(OS),Windows_NT)
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system -lpthread -luuid -lole32 -lcomdlg32
else
LDFLAGS  = -L/usr/local/lib -lsfml-graphics-s -lsfml-window-s -lsfml-system-s \
           -lpthread -ludev -lfreetype -lX11 -lXrandr -lXcursor -lXinerama -lXi -lXext \
           -lharfbuzz -lGL -lGLU
endif

# ---- targets ------------------------------------------------

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS) $(TEST_DEPS)

.PHONY: test
test: $(TEST_TARGET)
	@echo "Running tests..."
	./$(TEST_TARGET)

$(TEST_TARGET): $(GAME_OBJS) $(TEST_OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(GAME_OBJS) $(TEST_OBJS) -o $@ $(LDFLAGS) -lgtest -lgtest_main -lpthread
	@echo "Test build complete: $(TEST_TARGET)"

$(TEST_OBJ_DIR)/game/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TEST_OBJ_DIR)/%.o: $(TEST_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(TARGET) $(TEST_TARGET)

run: all
	./$(TARGET)

.PHONY: all test clean run
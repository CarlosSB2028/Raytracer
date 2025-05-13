##
## EPITECH PROJECT, 2025
## B-OOP-400 Arcade
## File description:
## Makefile
##

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LDFLAGS = -ldl -pthread -lconfig++ -lsfml-graphics -lsfml-window -lsfml-system
INCLUDE = -I./include -I./src

SHARED_CXXFLAGS = $(CXXFLAGS) -fPIC

NAME = raytracer

SRC_DIR = src
BUILD_DIR = build
LIB_DIR = lib

RAY_SRCS = $(SRC_DIR)/main.cpp \
	       $(SRC_DIR)/Parser.cpp \
	       $(SRC_DIR)/Camera.cpp \
		   $(SRC_DIR)/Math.cpp \
		   $(SRC_DIR)/Libdl.cpp \
		   $(SRC_DIR)/Screen.cpp \
		   $(SRC_DIR)/Sphere.cpp \
		   $(SRC_DIR)/Plane.cpp \
		   $(SRC_DIR)/Cylinder.cpp \
		   $(SRC_DIR)/LimitedCylinder.cpp \
		   $(SRC_DIR)/PrimitiveGroup.cpp \
		   $(SRC_DIR)/Matrix4x4.cpp \
		   $(SRC_DIR)/FlatColorMaterial.cpp \
		   $(SRC_DIR)/MirrorMaterial.cpp \
		   $(SRC_DIR)/AmbientLight.cpp \
		   $(SRC_DIR)/PointLight.cpp \
		   $(SRC_DIR)/DirectionalLight.cpp \
		   $(SRC_DIR)/Scene.cpp \
		   $(SRC_DIR)/SceneBuilder.cpp \


RAY_OBJS = $(RAY_SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

all: core

core: $(NAME)

$(NAME): $(RAY_OBJS)
	@mkdir -p $(dir $@)
	- $(CXX) $(CXXFLAGS) $(RAY_OBJS) -o $(NAME) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	- $(CXX) $(CXXFLAGS) $(INCLUDE) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)
	rm -f $(LIB_DIR)/*.so

re: fclean all

.PHONY: all core clean fclean re

##tests_run: $(TEST_NAME)
##	-./$(TEST_NAME)
##	@echo "Generating coverage data with gcov..."
##	@echo "Coverage files generated:"
##	@find . -name "*.gcno" | sort
##	gcov -b -r -p *.gcno
##	@echo "Coverage files (.gcov) generated in current directory"
##
##coverage_report: tests_run
##	@echo "Generating HTML coverage report with lcov..."
##	@mkdir -p coverage
##	-lcov --capture --directory . --output-file coverage/coverage.info --ignore-errors inconsistent
##	-lcov --remove coverage/coverage.info '/usr/include/*' '/usr/lib/*' --output-file coverage/filtered_coverage.info --ignore-errors inconsistent
##	-genhtml coverage/filtered_coverage.info --output-directory coverage/html
##	@echo "HTML coverage generated"

##
## EPITECH PROJECT, 2025
## B-OOP-400 Raytracer
## File description:
## Makefile
##

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LDFLAGS = -ldl -pthread -lconfig++ -rdynamic -lsfml-graphics -lsfml-window -lsfml-system
INCLUDE = -I./includes -I./src
SHARED_CXXFLAGS = $(CXXFLAGS) -fPIC -shared
NAME = raytracer
SRC_DIR = src
BUILD_DIR = build
BASE_DIR = base
PLUGIN_DIR = plugins
FACTORY_DIR = factories
EXCEPTIONS_DIR = Exceptions
LIGHTS_DIR = lights
PRIMITIVES_DIR = primitives
MATERIALS_DIR = materials
MATH_DIR = math
SCENE_DIR = scene
PLUGIN_BUILD_DIR = $(BUILD_DIR)/plugins

RAY_SRCS = $(SRC_DIR)/main.cpp \
	       $(SRC_DIR)/$(BASE_DIR)/Parser.cpp \
	       $(SRC_DIR)/$(BASE_DIR)/Camera.cpp \
		   $(SRC_DIR)/$(MATH_DIR)/Math.cpp \
		   $(SRC_DIR)/$(BASE_DIR)/Libdl.cpp \
		   $(SRC_DIR)/$(BASE_DIR)/Screen.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Sphere.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Plane.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Cylinder.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/LimitedCylinder.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Cone.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/PrimitiveGroup.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Triangle.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Mesh.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/Fractal.cpp \
		   $(SRC_DIR)/$(PRIMITIVES_DIR)/MandelBulb.cpp \
		   $(SRC_DIR)/$(MATH_DIR)/Matrix4x4.cpp \
		   $(SRC_DIR)/$(BASE_DIR)/FlatColorMaterial.cpp \
		   $(SRC_DIR)/$(MATERIALS_DIR)/MirrorMaterial.cpp \
		   $(SRC_DIR)/$(MATERIALS_DIR)/TransparentMaterial.cpp \
		   $(SRC_DIR)/$(MATERIALS_DIR)/ChessboardMaterial.cpp \
		   $(SRC_DIR)/$(MATERIALS_DIR)/RefractiveMaterial.cpp \
		   $(SRC_DIR)/$(MATERIALS_DIR)/PerlinNoiseMaterial.cpp \
		   $(SRC_DIR)/$(MATERIALS_DIR)/TextureMaterial.cpp \
		   $(SRC_DIR)/$(LIGHTS_DIR)/AmbientLight.cpp \
		   $(SRC_DIR)/$(LIGHTS_DIR)/PointLight.cpp \
		   $(SRC_DIR)/$(LIGHTS_DIR)/DirectionalLight.cpp \
		   $(SRC_DIR)/$(SCENE_DIR)/Scene.cpp \
		   $(SRC_DIR)/$(SCENE_DIR)/SceneBuilder.cpp \
		   $(SRC_DIR)/$(FACTORY_DIR)/PluginManager.cpp \
		   $(SRC_DIR)/$(FACTORY_DIR)/PrimitiveFactory.cpp \
		   $(SRC_DIR)/$(FACTORY_DIR)/LightFactory.cpp \
		   $(SRC_DIR)/$(EXCEPTIONS_DIR)/RayTracerException.cpp \
		   $(SRC_DIR)/loaders/OBJloader.cpp \

RAY_OBJS = $(RAY_SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

PLUGIN_SRCS = $(SRC_DIR)/$(PLUGIN_DIR)/SpherePlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/PlanePlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/CylinderPlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/ConePlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/AmbientLightPlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/DirectionalLightPlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/PointLightPlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/MeshPlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/TrianglePlugin.cpp \
			  $(SRC_DIR)/$(PLUGIN_DIR)/FractalPlugin.cpp \

PLUGIN_TARGETS = $(PLUGIN_DIR)/raytracer_sphere.so \
				 $(PLUGIN_DIR)/raytracer_plane.so \
				 $(PLUGIN_DIR)/raytracer_cylinder.so \
				 $(PLUGIN_DIR)/raytracer_cone.so \
				 $(PLUGIN_DIR)/raytracer_ambient_light.so \
				 $(PLUGIN_DIR)/raytracer_directional_light.so \
				 $(PLUGIN_DIR)/raytracer_point_light.so \
				 $(PLUGIN_DIR)/raytracer_mesh.so \
				 $(PLUGIN_DIR)/raytracer_triangle.so \
				 $(PLUGIN_DIR)/raytracer_fractal.so

all: core plugins

core: $(NAME)

plugins: $(PLUGIN_TARGETS)

$(NAME): $(RAY_OBJS)
	mkdir -p $(dir $@)
	- $(CXX) $(CXXFLAGS) $(RAY_OBJS) -o $(NAME) $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	mkdir -p $(dir $@)
	- $(CXX) $(CXXFLAGS) $(INCLUDE) -c $< -o $@

$(PLUGIN_BUILD_DIR)/%.o: $(SRC_DIR)/plugins/%.cpp
	mkdir -p $(dir $@)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) -c $< -o $@

$(PLUGIN_DIR)/raytracer_sphere.so: $(SRC_DIR)/plugins/SpherePlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_plane.so: $(SRC_DIR)/plugins/PlanePlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_cylinder.so: $(SRC_DIR)/plugins/CylinderPlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_cone.so: $(SRC_DIR)/plugins/ConePlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_mesh.so: $(SRC_DIR)/plugins/MeshPlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_triangle.so: $(SRC_DIR)/plugins/TrianglePlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_fractal.so: $(SRC_DIR)/plugins/FractalPlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_ambient_light.so: $(SRC_DIR)/plugins/AmbientLightPlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_directional_light.so: $(SRC_DIR)/plugins/DirectionalLightPlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

$(PLUGIN_DIR)/raytracer_point_light.so: $(SRC_DIR)/plugins/PointLightPlugin.cpp
	mkdir -p $(PLUGIN_DIR)
	- $(CXX) $(SHARED_CXXFLAGS) $(INCLUDE) $< -o $@

clean:
	rm -rf $(BUILD_DIR)

fclean: clean
	rm -f $(NAME)
	rm -rf $(PLUGIN_DIR)

re: fclean all

.PHONY: all core plugins clean fclean re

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

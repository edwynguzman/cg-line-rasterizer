# Compiladores a utilizar
CC  := gcc
CXX := g++

# Nombre del ejecutable final y carpeta de salida
TARGET    := line_rasterizer
BUILD_DIR := build
BIN       := $(BUILD_DIR)/$(TARGET)

# Modo de compilación: release (por defecto, como pide el enunciado) o debug
# Para compilar en debug usa: make BUILD=debug
BUILD ?= release

ifeq ($(BUILD),debug)
	OPT_FLAGS := -g -O0
else
	OPT_FLAGS := -O2 -DNDEBUG
endif

# Carpetas de encabezados (headers) del proyecto
INCLUDES := -Isrc -Iinclude -Iinclude/imgui

# Banderas de compilación para C y C++
# -m64 asegura compilación a 64 bits
# -MMD -MP genera archivos .d para recompilar solo lo que cambie
CFLAGS   := -m64 $(OPT_FLAGS) $(INCLUDES) -MMD -MP
CXXFLAGS := -m64 -std=c++17 $(OPT_FLAGS) $(INCLUDES) -include cstdio -MMD -MP

# Librerías del sistema necesarias para enlazar OpenGL y GLFW en Linux
LDFLAGS := -lglfw -lGL -ldl -lpthread

# Archivos fuente del proyecto (los mismos definidos en Proyecto1.vcxproj)
C_SRCS := \
	src/glad.c

CXX_SRCS := \
	src/main.cpp \
	src/PixelRender.cpp \
	include/imgui/imgui.cpp \
	include/imgui/imgui_demo.cpp \
	include/imgui/imgui_draw.cpp \
	include/imgui/imgui_tables.cpp \
	include/imgui/imgui_widgets.cpp \
	include/imgui/backends/imgui_impl_glfw.cpp \
	include/imgui/backends/imgui_impl_opengl3.cpp

# Rutas de los archivos objeto (.o) y dependencias (.d) dentro de build/
C_OBJS   := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SRCS))
CXX_OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(CXX_SRCS))
OBJS     := $(C_OBJS) $(CXX_OBJS)
DEPS     := $(OBJS:.o=.d)

# Regla principal: compila el ejecutable
.PHONY: all run clean
all: $(BIN)

# Enlaza todos los archivos objeto para crear el ejecutable final
$(BIN): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# Compila archivos .c (como glad.c)
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Compila archivos .cpp (proyecto e ImGui)
$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compila (si hay cambios) y ejecuta el programa
run: $(BIN)
	./$(BIN)

# Elimina los archivos compilados y el ejecutable
clean:
	rm -rf $(BUILD_DIR)

# Incluye dependencias automáticas de headers si ya existen
-include $(DEPS)

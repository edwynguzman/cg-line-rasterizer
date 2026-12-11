# Tarea 1 - Rasterización de líneas

Proyecto de la asignatura **Introducción a la Computación Gráfica**, Escuela de Computación, Facultad de Ciencias, Universidad Central de Venezuela. Implementa el despliegue interactivo de líneas 2D en C++ utilizando OpenGL, GLAD, GLFW y Dear ImGui sobre la clase base `CPixelRender`.

El objetivo principal es implementar y comparar el algoritmo de **Bresenham** con aritmética entera y 4 casos de pendiente frente al algoritmo de **aritmética real** `y := y + m`, junto con dibujo interactivo mediante el mouse, selector de color, historial de líneas, generación masiva de líneas aleatorias y medición de *frames per second*, FPS.

> [!NOTE]
> El enunciado completo y el material de referencia se encuentran en `docs/statement.pdf` y `docs/classes/`.

## Estructura del proyecto

```text
cg-line-rasterizer/
├── docs/                       # Enunciado y material teórico de clases
│   ├── classes/                # Presentaciones de introducción y despliegue de líneas
│   └── statement.pdf           # Enunciado oficial de la tarea 1
├── include/                    # Encabezados y fuentes de terceros: glad, glfw, glm, imgui, assimp y stb
├── lib/                        # Biblioteca glfw3.lib precompilada para Windows
├── src/                        # Código fuente principal
│   ├── PixelRender.cpp         # Implementación base de la ventana, textura y bucle de renderizado
│   ├── PixelRender.h           # Definición de la clase base CPixelRender y struct RGBA
│   ├── glad.c                  # Cargador de funciones de OpenGL
│   └── main.cpp                # Clase CMyTest y punto de entrada del programa
├── Makefile                    # Configuración de compilación para Linux y WSL
├── line_rasterizer.sln         # Solución de Visual Studio para Windows
├── line_rasterizer.vcxproj     # Configuración del proyecto en Visual Studio
└── README.md                   # Documentación del proyecto
```

## Ejecución en Linux o WSL con Ubuntu

### Requisitos

- Compilador `g++`, `gcc` y `make`
- Encabezados y biblioteca de desarrollo de GLFW y OpenGL:

```bash
sudo apt update && sudo apt install -y build-essential libglfw3-dev
```

> [!TIP]
> El `Makefile` ya pasa `-include cstdio` a `g++` y enlaza con la versión de sistema de GLFW mediante `-lglfw -lGL -ldl -lpthread`, por lo que no necesitas modificar ningún archivo en `src/` para compilar en Linux.

### Compilar y ejecutar

```bash
# Compilar en modo release a 64 bits, opción por defecto
make -j4

# Compilar y ejecutar el binario build/line_rasterizer
make run

# Compilar en modo debug
make BUILD=debug

# Limpiar archivos compilados
make clean
```

## Ejecución en Windows con Visual Studio Community

### Requisitos

- **Visual Studio Community** 2022 o 2026 con la carga de trabajo **Desarrollo para el escritorio con C++**.
- Si utilizas **Visual Studio 2026**, instala también en el **Visual Studio Installer**, pestaña *Componentes individuales*, el conjunto de herramientas **Herramientas de compilación de MSVC v143 - VS 2022 C++ x64/x86** versión `v14.44-17.14`.

### Compilar y ejecutar

1. Abre `line_rasterizer.sln` en Visual Studio Community.
2. En la barra superior, selecciona la configuración **Release** y la plataforma **x64**.
3. Compila y ejecuta con el **Depurador local de Windows** usando `F5` o `Ctrl + F5`.

> [!IMPORTANT]
> Ejecuta siempre las pruebas de rendimiento en modo **Release** a **64 bits**, plataforma `x64`, tal como exige el enunciado, para obtener mediciones reales de FPS al comparar Bresenham contra aritmética real. En Visual Studio, las rutas de `include/` y `glfw3.lib` solo están configuradas para `x64`.

## Entrega

De acuerdo con `docs/statement.pdf`, solo se debe entregar el archivo modificado `src/main.cpp`, o también `src/PixelRender.h` y `src/PixelRender.cpp` en caso de haberlos modificado, junto con las conclusiones de rendimiento en el correo.

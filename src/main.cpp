#include "PixelRender.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>

// Representa una línea guardada con sus dos puntos extremos y su color
struct Line
{
    int x0, y0;
    int x1, y1;
    RGBA color;
};

class CMyTest : public CPixelRender
{
public:
    CMyTest() {};
    ~CMyTest() {};

    // Convierte coordenadas de ventana con y=0 arriba al buffer con y=0 abajo
    void toCanvasCoords(double xpos, double ypos, int& outX, int& outY)
    {
        outX = (int)xpos;
        // Invierte el eje vertical para coincidir con el origen de setPixel
        outY = height - 1 - (int)ypos;
    }

    // Dibuja una línea entera usando Bresenham para los 4 casos de pendiente
    void drawLine(int x0, int y0, int x1, int y1, const RGBA& color)
    {
        // Distancias absolutas en cada eje para decidir qué eje avanza más rápido
        int dx = std::abs(x1 - x0);
        int dy = std::abs(y1 - y0);

        // Pendiente suave: |m| <= 1, avanza siempre de izquierda a derecha en x
        if (dx >= dy)
        {
            // Garantiza que x0 sea el extremo izquierdo para recorrer siempre con x++
            if (x0 > x1)
            {
                std::swap(x0, x1);
                std::swap(y0, y1);
            }

            // Determina si y sube o baja según el signo de la pendiente
            int stepY = (y0 <= y1) ? 1 : -1;

            // Cambiamos multiplicaciones por sumas
            int twoDy = dy + dy;
            int diff = dx - dy;

            // Parámetro de decisión con la convención de la lámina: d = 2 * f(x+1, y+0.5)
            int d = dx - twoDy;
            int incStraight = -twoDy;
            int incDiag = diff + diff;
            int y = y0;

            for (int x = x0; x <= x1; ++x)
            {
                setPixel(x, y, color);

                // Si d > 0 el punto medio está arriba de la recta, se elige el píxel recto
                if (d > 0)
                {
                    d += incStraight;
                }
                // Si d <= 0 el punto medio está abajo o en la recta, se elige el diagonal
                else
                {
                    y += stepY;
                    d += incDiag;
                }
            }
        }
        // Pendiente empinada: |m| > 1, avanza siempre de abajo hacia arriba en y
        else
        {
            // Garantiza que y0 sea el extremo inferior para recorrer siempre con y++
            if (y0 > y1)
            {
                std::swap(x0, x1);
                std::swap(y0, y1);
            }

            // Determina si x avanza a la derecha o a la izquierda según la pendiente
            int stepX = (x0 <= x1) ? 1 : -1;

            // Cambiamos multiplicaciones por sumas
            int twoDx = dx + dx;
            int diff = dy - dx;

            // Parámetro de decisión con la misma convención intercambiando dx y dy
            int d = dy - twoDx;
            int incStraight = -twoDx;
            int incDiag = diff + diff;
            int x = x0;

            for (int y = y0; y <= y1; ++y)
            {
                setPixel(x, y, color);

                // Si d > 0 se mantiene x igual y solo avanza y
                if (d > 0)
                {
                    d += incStraight;
                }
                // Si d <= 0 se mueve x en diagonal según stepX
                else
                {
                    x += stepX;
                    d += incDiag;
                }
            }
        }
    }

    // Dibuja una línea usando aritmética real (y := y + m) para los 4 casos de pendiente
    void drawLineReal(int x0, int y0, int x1, int y1, const RGBA& color)
    {
        // Si ambos extremos coinciden, pinta un solo píxel y evita dividir por cero
        if (x0 == x1 && y0 == y1)
        {
            setPixel(x0, y0, color);
            return;
        }

        int dx = std::abs(x1 - x0);
        int dy = std::abs(y1 - y0);

        // Pendiente suave: |m| <= 1, avanza en x usando y := y + m
        if (dx >= dy)
        {
            if (x0 > x1)
            {
                std::swap(x0, x1);
                std::swap(y0, y1);
            }

            // Calcula la pendiente real con signo para subir o bajar en y
            float m = (float)(y1 - y0) / (float)(x1 - x0);
            float y = (float)y0;

            for (int x = x0; x <= x1; ++x)
            {
                // Redondea el valor real al píxel entero más cercano
                setPixel(x, (int)std::round(y), color);
                y += m;
            }
        }
        // Pendiente empinada: |m| > 1, avanza en y usando x := x + 1/m
        else
        {
            if (y0 > y1)
            {
                std::swap(x0, x1);
                std::swap(y0, y1);
            }

            // Calcula el inverso de la pendiente real para evitar división por cero vertical
            float invM = (float)(x1 - x0) / (float)(y1 - y0);
            float x = (float)x0;

            for (int y = y0; y <= y1; ++y)
            {
                // Redondea el valor real al píxel entero más cercano
                setPixel((int)std::round(x), y, color);
                x += invM;
            }
        }
    }

    void update()
    {
        // Limpia el lienzo en cada frame antes de redibujar
        std::fill(m_buffer.begin(), m_buffer.end(), RGBA{ 0, 0, 0, 0 });

        // Dibuja todas las líneas guardadas usando el algoritmo seleccionado
        for (size_t i = 0; i < m_lines.size(); ++i)
        {
            if (m_useRealArithmetic)
            {
                drawLineReal(m_lines[i].x0, m_lines[i].y0, m_lines[i].x1, m_lines[i].y1, m_lines[i].color);
            }
            else
            {
                drawLine(m_lines[i].x0, m_lines[i].y0, m_lines[i].x1, m_lines[i].y1, m_lines[i].color);
            }
        }

        // Dibuja la línea en progreso solo mientras el botón izquierdo sigue presionado
        if (mouseButtonsDown[GLFW_MOUSE_BUTTON_LEFT] && m_x0 >= 0 && m_y0 >= 0 && m_x1 >= 0 && m_y1 >= 0)
        {
            if (m_useRealArithmetic)
            {
                drawLineReal(m_x0, m_y0, m_x1, m_y1, current_color);
            }
            else
            {
                drawLine(m_x0, m_y0, m_x1, m_y1, current_color);
            }
        }
    }

    // Sobrecarga la interfaz de ImGui para permitir cambiar el color actual de la línea
    void drawInterface() override
    {
        double currentTime = glfwGetTime();
        double deltaTime = currentTime - lastTime;

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowSize(ImVec2(320, 190), ImGuiCond_Once);
        ImGui::Begin("Control Panel");

        // Selector RGBA de ImGui en rango 0.0 a 1.0, convertido a bytes 0 a 255
        if (ImGui::ColorEdit4("Color", picker_color))
        {
            current_color.r = (unsigned char)(picker_color[0] * 255.0f);
            current_color.g = (unsigned char)(picker_color[1] * 255.0f);
            current_color.b = (unsigned char)(picker_color[2] * 255.0f);
            current_color.a = (unsigned char)(picker_color[3] * 255.0f);
        }

        // Botón para agregar 1000 líneas con extremos y colores aleatorios
        if (ImGui::Button("Add 1000 random lines"))
        {
            for (int i = 0; i < 1000; ++i)
            {
                Line randomLine;
                // Limita las coordenadas al tamaño actual de la ventana
                randomLine.x0 = rand() % width;
                randomLine.y0 = rand() % height;
                randomLine.x1 = rand() % width;
                randomLine.y1 = rand() % height;
                // Genera un color RGB aleatorio con opacidad completa
                randomLine.color = {
                    (unsigned char)(rand() % 256),
                    (unsigned char)(rand() % 256),
                    (unsigned char)(rand() % 256),
                    255
                };
                // Agrega la línea generada a la lista para dibujarla en update
                m_lines.push_back(randomLine);
            }
        }

        // Checkbox para alternar entre Bresenham y el algoritmo de aritmética real
        ImGui::Checkbox("Use real arithmetic (y := y + m)", &m_useRealArithmetic);

        // Muestra el total de líneas dibujadas leyendo el tamaño del vector
        ImGui::Text("Lines: %d", (int)m_lines.size());

        // Botón para eliminar todas las líneas y reiniciar el contador a cero
        if (ImGui::Button("Clear lines"))
        {
            m_lines.clear();
            m_x0 = -1;
            m_y0 = -1;
            m_x1 = -1;
            m_y1 = -1;
        }

        ImGui::End();
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Cuenta cada frame dibujado para calcular los FPS cada segundo
        m_frameCount++;

        // Actualiza el título de la ventana con la tasa de frames per second
        if (deltaTime >= 1.0)
        {
            double fps = m_frameCount / deltaTime;
            char title[256];
            snprintf(title, sizeof(title), "CPixelRender - FPS: %.1lf", fps);
            glfwSetWindowTitle(m_window, title);
            m_frameCount = 0;
            lastTime = currentTime;
        }
    }

    void onKey(int key, int scancode, int action, int mods) 
    {
        if (action == GLFW_PRESS)
        {
            std::cout << "Key " << key << " pressed\n";
            if (key == GLFW_KEY_ESCAPE)
                glfwSetWindowShouldClose(m_window, GLFW_TRUE);
        }
        else if (action == GLFW_RELEASE)
            std::cout << "Key " << key << " released\n";
    }

    void onMouseButton(int button, int action, int mods) 
    {
        // Solo procesa el botón izquierdo del mouse
        if (button != GLFW_MOUSE_BUTTON_LEFT) return;

        double xpos, ypos;
        glfwGetCursorPos(m_window, &xpos, &ypos);

        if (action == GLFW_PRESS)
        {
            // Evita iniciar una línea si el clic fue sobre el panel de ImGui
            if (ImGui::GetIO().WantCaptureMouse) return;

            // Activa el arrastre y fija ambos extremos en el punto del clic
            mouseButtonsDown[button] = true;
            toCanvasCoords(xpos, ypos, m_x0, m_y0);
            m_x1 = m_x0;
            m_y1 = m_y0;
        }
        else if (action == GLFW_RELEASE)
        {
            // Ignora el release si el clic no había iniciado sobre el lienzo
            if (!mouseButtonsDown[button]) return;

            // Termina el arrastre y deja fijo el extremo final en esta posición
            mouseButtonsDown[button] = false;
            toCanvasCoords(xpos, ypos, m_x1, m_y1);

            // Guarda la línea terminada con sus extremos y su color en el vector
            m_lines.push_back(Line{ m_x0, m_y0, m_x1, m_y1, current_color });
        }
    }

    void onCursorPos(double xpos, double ypos) 
    {
        // Mueve solo el extremo final mientras el botón izquierdo sigue presionado
        if (mouseButtonsDown[GLFW_MOUSE_BUTTON_LEFT])
        {
            toCanvasCoords(xpos, ypos, m_x1, m_y1);
        }
    }

private:
    // Extremos de la línea actual, inicializados fuera de la ventana
    int m_x0 = -1;
    int m_y0 = -1;
    int m_x1 = -1;
    int m_y1 = -1;

    // Color actual para la línea nueva y su representación normalizada para ImGui
    RGBA current_color = { 255, 255, 255, 255 };
    float picker_color[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

    // Almacena todas las líneas confirmadas por el usuario
    std::vector<Line> m_lines;

    // Cuenta los frames renderizados dentro del intervalo de un segundo
    int m_frameCount = 0;

    // Selecciona aritmética real (true) o Bresenham entero (false)
    bool m_useRealArithmetic = false;
};

int main() {
    CMyTest test;
    if (!test.setup()) {
        fprintf(stderr, "Failed to setup CPixelRender\n");
        return -1;
    }

    test.mainLoop();

    return 0;
}

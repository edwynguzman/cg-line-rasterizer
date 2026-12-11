#include "PixelRender.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>

class CMyTest : public CPixelRender
{
public:
    CMyTest() {};
    ~CMyTest() {};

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

            // Parámetro de decisión con la convención de la lámina: d = 2 * f(x+1, y+0.5)
            int d = dx - 2 * dy;
            int incStraight = -2 * dy;
            int incDiag = 2 * (dx - dy);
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

            // Parámetro de decisión con la misma convención intercambiando dx y dy
            int d = dy - 2 * dx;
            int incStraight = -2 * dx;
            int incDiag = 2 * (dy - dx);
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

    void update()
    {
        std::fill(m_buffer.begin(), m_buffer.end(), RGBA{ 0,0,0,0 });
        pixelsModifiedThisSecond += m_nPixels;
        // tu código actual para modificar pixels...
        for (int i = 0; i < m_nPixels; ++i)
        {
            int x = rand() % width;
            int y = rand() % height;
            RGBA color = { (unsigned char)(rand() % 256), (unsigned char)(rand() % 256), (unsigned char)(rand() % 256), 255 };
            setPixel(x, y, color);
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
        if (button >= 0 && button < 3) 
        {
            double xpos, ypos;
            glfwGetCursorPos(m_window, &xpos, &ypos);
            if (action == GLFW_PRESS)
            {
                mouseButtonsDown[button] = true;
                // Obtener posición actual del cursor
                std::cout << "Mouse button " << button << " pressed at position (" << xpos << ", " << ypos << ")\n";
            }
            else if (action == GLFW_RELEASE)
            {

                mouseButtonsDown[button] = false;
                std::cout << "Mouse button " << button << " released at position (" << xpos << ", " << ypos << ")\n";
            }
        }
    }

    void onCursorPos(double xpos, double ypos) 
    {
        if (mouseButtonsDown[0] || mouseButtonsDown[1] || mouseButtonsDown[2]) 
        {
            std::cout << "Mouse move at (" << xpos << ", " << ypos << ")\n";
        }
    }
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

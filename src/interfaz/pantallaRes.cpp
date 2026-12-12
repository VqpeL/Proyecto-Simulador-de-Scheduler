#include "interfaz.h"
#include "raygui.h"
#include <cstdio>
#include <algorithm>

void Interfaz::dibujarResultados()
{
    const float sw = (float)GetScreenWidth();
    const float sh = (float)GetScreenHeight();
    const float sx = sw / 1100.0f;
    const float sy = sh / 720.0f;
    const float s = std::min(sx, sy);
    auto X = [&](float v) { return (int)(v * sx); };
    auto Y = [&](float v) { return (int)(v * sy); };
    auto F = [&](float v) { return std::max(11, (int)(v * s)); };

    ClearBackground(Color{12, 16, 18, 255});
    DrawRectangle(0, 0, (int)sw, Y(85), Color{18, 25, 27, 255});
    DrawRectangle(0, Y(82), (int)sw, Y(3), Color{40, 190, 110, 255});
    DrawText("SIMULADOR DE SISTEMAS OPERATIVOS", X(40), Y(25), F(27), RAYWHITE);
    DrawText("RESULTADOS DE LA SIMULACION", X(40), Y(120), F(24),
             Color{70, 220, 140, 255});

    if (!simulador)
    {
        DrawText("No hay resultados disponibles.", X(40), Y(170), F(18), LIGHTGRAY);
        return;
    }

    char texto[128];
    const char* algoritmo = simulador->getAlgoritmo() == AlgoritmoMemoria::FirstFit
        ? "First Fit" : (simulador->getAlgoritmo() == AlgoritmoMemoria::BuddySystem
        ? "Buddy System" : "Worst Fit");

    DrawRectangleRounded(Rectangle{(float)X(40), (float)Y(175),
                                   (float)X(1020), (float)Y(350)},
                         0.04f, 8, Color{20, 28, 30, 255});
    DrawRectangleRoundedLinesEx(Rectangle{(float)X(40), (float)Y(175),
                                          (float)X(1020), (float)Y(350)},
                                0.04f, 8, 1, Color{48, 75, 66, 255});

    snprintf(texto, sizeof(texto), "Algoritmo utilizado: %s", algoritmo);
    DrawText(texto, X(75), Y(210), F(20), RAYWHITE);
    snprintf(texto, sizeof(texto), "Memoria configurada: %d MB", simulador->getMemoriaMB());
    DrawText(texto, X(75), Y(260), F(20), RAYWHITE);
    snprintf(texto, sizeof(texto), "Quantum del sistema: %d", simulador->getCuantoSistema());
    DrawText(texto, X(75), Y(310), F(20), RAYWHITE);
    snprintf(texto, sizeof(texto), "Ciclos ejecutados: %d", simulador->getCiclo());
    DrawText(texto, X(560), Y(210), F(20), RAYWHITE);
    snprintf(texto, sizeof(texto), "Procesos generados: %d", simulador->getProcesosGenerados());
    DrawText(texto, X(560), Y(260), F(20), RAYWHITE);
    snprintf(texto, sizeof(texto), "Procesos atendidos: %d", simulador->getProcesosAdmitidos());
    DrawText(texto, X(560), Y(310), F(20), RAYWHITE);
    snprintf(texto, sizeof(texto), "Procesos completados: %d", simulador->getProcesosTerminados());
    DrawText(texto, X(75), Y(380), F(20), Color{91, 245, 125, 255});

    if (GuiButton(Rectangle{(float)X(740), (float)Y(650),
                            (float)X(245), (float)Y(42)}, "CERRAR"))
        pantallaActual = Pantalla::Configuracion;
}

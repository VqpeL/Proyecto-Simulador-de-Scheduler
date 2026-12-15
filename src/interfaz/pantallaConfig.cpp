#include "interfaz.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include <exception>
#include <cstdlib>
#include <cctype>
#include <climits>
#include <cstdio>
#include <algorithm>

static bool convertirEntero(const char* texto, int& resultado)
{
    if (texto == nullptr || texto[0] == '\0') return false;
    for (int i = 0; texto[i] != '\0'; ++i)
        if (!std::isdigit(static_cast<unsigned char>(texto[i]))) return false;

    char* fin = nullptr;
    long valor = std::strtol(texto, &fin, 10);
    if (*fin != '\0' || valor <= 0 || valor > INT_MAX) return false;
    resultado = (int)valor;
    return true;
}

void Interfaz::dibujarConfiguracion()
{
    const float sw = (float)GetScreenWidth();
    const float sh = (float)GetScreenHeight();
    const float sx = sw / 1100.0f;
    const float sy = sh / 720.0f;
    const float escala = std::min(sx, sy);
    auto X = [&](float v) { return v * sx; };
    auto Y = [&](float v) { return v * sy; };
    auto F = [&](float v) { return std::max(12, (int)(v * escala * 1.22f)); };
    auto R = [&](Rectangle r) {
        return Rectangle{X(r.x), Y(r.y), X(r.width), Y(r.height)};
    };

    int memoriaMB = memoria == 0 ? 1 : (memoria == 1 ? 4 : 8);
    int memoriaKB = memoriaMB * 1024;
    int tamanoActual = 0;
    if (convertirEntero(tamanoMaximoTexto, tamanoActual) && tamanoActual > memoriaKB)
        std::snprintf(tamanoMaximoTexto, sizeof(tamanoMaximoTexto), "%d", memoriaKB);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mouse = GetMousePosition();
        editQuantum = editTamano = editQuantumMaximo = false;
        if (CheckCollisionPointRec(mouse, R(areaQuantum))) editQuantum = true;
        else if (CheckCollisionPointRec(mouse, R(areaTamano))) editTamano = true;
        else if (CheckCollisionPointRec(mouse, R(areaQuantumMaximo))) editQuantumMaximo = true;
    }

    GuiSetStyle(DEFAULT, TEXT_SIZE, F(18));

    ClearBackground(Color{12, 16, 18, 255});
    DrawRectangle(0, 0, (int)sw, (int)Y(85), Color{18, 25, 27, 255});
    DrawRectangle(0, (int)Y(82), (int)sw, (int)Y(3), Color{40, 190, 110, 255});

    DrawText("SIMULADOR DE SISTEMAS OPERATIVOS", (int)X(40), (int)Y(25), F(30), RAYWHITE);
    DrawText("CONFIGURACION DE LA SIMULACION", (int)X(40), (int)Y(120), F(23),
             Color{70, 220, 140, 255});
    DrawText("Define los parametros antes de comenzar.", (int)X(40), (int)Y(151),
             F(18), GRAY);

    DrawRectangleRounded(R({40, 195, 1020, 420}), 0.04f, 8, Color{20, 28, 30, 255});
    DrawRectangleRoundedLinesEx(R({40, 195, 1020, 420}), 0.04f, 8, 1,
                                Color{48, 75, 66, 255});
    DrawText("Parametros del sistema", (int)X(75), (int)Y(225), F(24), RAYWHITE);

    DrawText("Memoria principal", (int)X(75), (int)Y(280), F(20), LIGHTGRAY);
    DrawText("Algoritmo de asignacion", (int)X(590), (int)Y(280), F(20), LIGHTGRAY);
    DrawText("Quantum del sistema", (int)X(75), (int)Y(385), F(20), LIGHTGRAY);
    DrawText("Tamano maximo de proceso (KB)", (int)X(590), (int)Y(385), F(20), LIGHTGRAY);
    DrawText("Quantum maximo de proceso", (int)X(75), (int)Y(490), F(20), LIGHTGRAY);

    GuiTextBox(R(areaQuantum), quantumSistemaTexto, sizeof(quantumSistemaTexto), editQuantum);
    GuiTextBox(R(areaTamano), tamanoMaximoTexto, sizeof(tamanoMaximoTexto), editTamano);
    GuiTextBox(R(areaQuantumMaximo), quantumMaximoTexto, sizeof(quantumMaximoTexto),
               editQuantumMaximo);

    DrawText("Memoria total en MB. Tamano de proceso en KB.",
             (int)X(590), (int)Y(530), F(15), GRAY);

    if (GuiButton(R({740, 650, 245, 42}), "INICIAR SIMULACION"))
    {
        int quantumSistema, tamanoMaximo, quantumMaximo;
        bool q1 = convertirEntero(quantumSistemaTexto, quantumSistema);
        bool q2 = convertirEntero(tamanoMaximoTexto, tamanoMaximo);
        bool q3 = convertirEntero(quantumMaximoTexto, quantumMaximo);

        if (!q1 || !q2 || !q3)
        {
            mensaje = "Completa todos los campos con numeros validos.";
            configuracionCreada = false;
        }
        else if (tamanoMaximo < 32 || tamanoMaximo > memoriaKB)
        {
            mensaje = "El tamano debe estar entre 32 KB y la memoria disponible.";
            configuracionCreada = false;
        }
        else
        {
            try
            {
                AlgoritmoMemoria seleccionado =
                    algoritmo == 0 ? AlgoritmoMemoria::FirstFit :
                    (algoritmo == 1 ? AlgoritmoMemoria::BuddySystem :
                                     AlgoritmoMemoria::WorstFit);

                simulador = std::make_unique<Simulador>(
                    memoriaMB, quantumSistema, tamanoMaximo, quantumMaximo, seleccionado);

                mensaje = "Configuracion creada correctamente.";
                configuracionCreada = true;
                simulacionPausada = false;
                nivelVelocidad = 0;
                tiempoAcumulado = 0.0f;
                scrollRegistro = 0.0f;
                scrollCola = 0.0f;
                registroMovidoManualmente = false;
                cantidadEventosAnterior = 0;
                pantallaActual = Pantalla::Ejecucion;
            }
            catch (const std::exception& e)
            {
                mensaje = e.what();
                configuracionCreada = false;
            }
        }
        editQuantum = editTamano = editQuantumMaximo = false;
    }

    if (!mensaje.empty())
    {
        Color color = configuracionCreada ? Color{70, 220, 140, 255} :
                                           Color{240, 100, 100, 255};
        DrawText(mensaje.c_str(), (int)X(75), (int)Y(655), F(17), color);
    }

    if (GuiDropdownBox(R(areaMemoria), opcionesMemoria, &memoria, editMemoria))
        editMemoria = !editMemoria;
    if (GuiDropdownBox(R(areaAlgoritmo), opcionesAlgoritmo, &algoritmo, editAlgoritmo))
        editAlgoritmo = !editAlgoritmo;
}

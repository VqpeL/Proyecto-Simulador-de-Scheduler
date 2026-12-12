
#include "interfaz.h"

void Interfaz::ejecutar()
{
    while (!WindowShouldClose())
    {
        BeginDrawing();

        switch (pantallaActual)
        {
            case Pantalla::Configuracion:
                dibujarConfiguracion();
                break;

            case Pantalla::Ejecucion:
                dibujarEjecucion();
                break;

            case Pantalla::Resultados:
                dibujarResultados();
                break;
        }

        // Atajo de salida discreto y alineado al borde inferior.
        const int fsSalida = 15;
        const int xSalida = GetScreenWidth() - 112;
        const int ySalida = GetScreenHeight() - 34;
        DrawRectangleRounded(
            Rectangle{(float)xSalida, (float)ySalida, 42.0f, 24.0f},
            0.25f, 6, Color{15, 54, 39, 255});
        DrawRectangleRoundedLinesEx(
            Rectangle{(float)xSalida, (float)ySalida, 42.0f, 24.0f},
            0.25f, 6, 1.0f, Color{66, 130, 91, 255});
        DrawText("ESC", xSalida + 7, ySalida + 5, fsSalida,
                 Color{205, 235, 214, 255});
        DrawText("Salir", xSalida + 50, ySalida + 5, fsSalida,
                 Color{155, 185, 166, 255});

        EndDrawing();
    }
}

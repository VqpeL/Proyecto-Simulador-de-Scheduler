
#include "interfaz.h"
#include <cstdio>

// ==========================================
// DIBUJAR BLOQUE DE MEMORIA
// ==========================================

void dibujarBloqueMemoria(
    Rectangle area,
    int inicio,
    int tamano,
    int idProceso,
    bool libre
)
{
    Color colorBloque = libre
        ? Color{45, 65, 53, 255}
        : Color{38, 123, 74, 255};

    DrawRectangleRec(area, colorBloque);

    DrawRectangleLinesEx(
        area,
        1,
        Color{70, 100, 80, 255}
    );

    char texto[64];

    if (libre)
    {
        snprintf(
            texto,
            sizeof(texto),
            "LIBRE"
        );
    }
    else
    {
        snprintf(
            texto,
            sizeof(texto),
            "P%d",
            idProceso
        );
    }

    // Mostrar identificador solamente si hay espacio.
    if (area.width >= 45 && area.height >= 25)
    {
        int anchoTexto = MeasureText(texto, 14);

        DrawText(
            texto,
            area.x + (area.width - anchoTexto) / 2,
            area.y + 5,
            14,
            RAYWHITE
        );
    }

    // Mostrar tamaño del bloque.
    if (area.width >= 65 && area.height >= 45)
    {
        snprintf(
            texto,
            sizeof(texto),
            "%d KB",
            tamano
        );

        int anchoTexto = MeasureText(texto, 11);

        DrawText(
            texto,
            area.x + (area.width - anchoTexto) / 2,
            area.y + 25,
            11,
            LIGHTGRAY
        );
    }
}

// ==========================================
// DIBUJAR TARJETA DE PROCESO
// ==========================================

void dibujarTarjetaProceso(
    Rectangle area,
    const Proceso& proceso,
    bool ejecutando
)
{
    Color fondo = ejecutando
        ? Color{30, 85, 55, 255}
        : Color{25, 36, 32, 255};

    Color borde = ejecutando
        ? Color{70, 220, 140, 255}
        : Color{55, 85, 68, 255};

    DrawRectangleRounded(
        area,
        0.12f,
        6,
        fondo
    );

    DrawRectangleRoundedLinesEx(
        area,
        0.12f,
        6,
        1,
        borde
    );

    char texto[64];

    snprintf(
        texto,
        sizeof(texto),
        "P%d",
        proceso.getId()
    );

    DrawText(
        texto,
        area.x + 10,
        area.y + 8,
        18,
        RAYWHITE
    );

    snprintf(
        texto,
        sizeof(texto),
        "Tamano: %d KB",
        proceso.getTamano()
    );

    DrawText(
        texto,
        area.x + 10,
        area.y + 34,
        13,
        LIGHTGRAY
    );

    snprintf(
        texto,
        sizeof(texto),
        "Restante: %d",
        proceso.getcuantoRestante()
    );

    DrawText(
        texto,
        area.x + 10,
        area.y + 54,
        13,
        LIGHTGRAY
    );
}

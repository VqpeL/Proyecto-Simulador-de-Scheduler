
#include "raylib.h"
#include "interfaz.h"

int main()
{
    // Activar pantalla completa.
    SetConfigFlags(FLAG_FULLSCREEN_MODE);

    // Obtener la resolución del monitor principal.
    int ancho = GetMonitorWidth(0);
    int alto = GetMonitorHeight(0);

    InitWindow(ancho, alto, "Simulador de Sistemas Operativos");
    SetTargetFPS(60);
    SetExitKey(KEY_ESCAPE);

    Interfaz interfaz;
    interfaz.ejecutar();

    CloseWindow();

    return 0;
}

#include "raylib.h"
#include "interfaz.h"

int main() {
    // Inicializar ventana sin bordes.
    SetConfigFlags(FLAG_WINDOW_UNDECORATED);
    InitWindow(800, 600, "Simulador de Sistemas Operativos");

    // Obtener la resolucion y posicion del monitor.
    int monitor = GetCurrentMonitor();
    int ancho = GetMonitorWidth(monitor);
    int alto = GetMonitorHeight(monitor);
    Vector2 posicion = GetMonitorPosition(monitor);

    // Un problema muy raro: parpadeo y problemas con Alt + Tab al usar la resolucion exacta.
    // Solucion: aumentar un pixel al ancho de la ventana.
    // referencias del error: https://github.com/raysan5/raylib/issues/5854 y https://discourse.glfw.org/t/cannot-manage-to-create-borderless-windowed-form/1592

    // SetWindowSize(ancho, alto); // Version anterior con error
    SetWindowSize(ancho + 1, alto);
    SetWindowPosition((int)posicion.x, (int)posicion.y);
    
    SetTargetFPS(60);
    SetExitKey(KEY_ESCAPE);

    Interfaz interfaz;
    interfaz.ejecutar();

    CloseWindow();

    return 0;
}
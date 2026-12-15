#include "interfaz.h"
#include "raygui.h"
#include <cstdio>
#include <algorithm>

void Interfaz::dibujarResultados(){
    // Escalado de la interfaz
    const float sw = (float)GetScreenWidth();
    const float sh = (float)GetScreenHeight();
    const float sx = sw / 1100.0f;
    const float sy = sh / 720.0f;
    const float s = std::min(sx, sy);

    auto X = [&](float v){ return (int)(v * sx); };
    auto Y = [&](float v){ return (int)(v * sy); };
    auto F = [&](float v){ return std::max(11, (int)(v * s)); };
    auto R = [&](float x, float y, float w, float h){
        return Rectangle{x * sx, y * sy, w * sx, h * sy};
    };

    // Colores
    const Color fondo{3, 20, 14, 255};
    const Color panel{4, 29, 21, 255};
    const Color borde{39, 112, 78, 255};
    const Color verde{91, 245, 125, 255};
    const Color secundario{185, 207, 193, 255};
    const Color blanco{240, 248, 243, 255};
    const Color azul{18, 91, 190, 255};
    const Color libreColor{22, 145, 63, 255};

    // Funciones auxiliares de dibujo
    auto texto = [&](const char* t, float x, float y, int size, Color color){
        DrawText(t, X(x), Y(y), F(size), color);
    };

    auto tarjeta = [&](float x, float y, float w, float h){
        Rectangle r = R(x, y, w, h);
        DrawRectangleRounded(r, 0.07f, 8, panel);
        DrawRectangleRoundedLinesEx(r, 0.07f, 8, 1.2f, borde);
    };

    auto indicador = [&](float x, const char* titulo, int valor){
        tarjeta(x, 157, 243, 108);
        texto(titulo, x + 15, 170, 17, secundario);

        char numero[32];
        snprintf(numero, sizeof(numero), "%d", valor);
        texto(numero, x + 15, 204, 32, verde);
    };

    // Encabezado
    ClearBackground(fondo);
    DrawRectangle(0, 0, (int)sw, Y(85), Color{0, 17, 11, 255});
    DrawRectangle(0, Y(82), (int)sw, Y(3), verde);

    texto("SIMULADOR DE SISTEMAS OPERATIVOS", 40, 25, 27, blanco);
    texto("RESULTADOS DE LA SIMULACION", 40, 103, 24, verde);
    texto("Resumen al detener la simulacion", 40, 132, 15, secundario);

    GuiSetStyle(DEFAULT, TEXT_SIZE, F(17));

    // Verificar que exista una simulacion
    if (!simulador){
        texto("No hay resultados disponibles.", 40, 180, 18, blanco);

        if (GuiButton(R(770, 642, 290, 42), "VOLVER A CONFIGURACION"))
            pantallaActual = Pantalla::Configuracion;

        return;
    }

    // Obtener el algoritmo utilizado
    const AlgoritmoMemoria modo = simulador->getAlgoritmo();
    const char* algoritmo = modo == AlgoritmoMemoria::FirstFit ? "First Fit" :
        (modo == AlgoritmoMemoria::WorstFit ? "Worst Fit" : "Buddy System");

    // Obtener estadisticas
    const int generados = simulador->getProcesosGenerados();
    const int admitidos = simulador->getProcesosAdmitidos();
    const int terminados = simulador->getProcesosTerminados();
    const int memoriaTotal = simulador->getMemoriaMB() * 1024;

    int memoriaLibre = 0;

    // Obtener memoria libre segun el algoritmo
    if (modo == AlgoritmoMemoria::FirstFit){
        memoriaLibre = simulador->obtenerFirstFit()->memoriaLibre();
    }
    else if (modo == AlgoritmoMemoria::WorstFit){
        memoriaLibre = simulador->obtenerWorstFit()->memoriaLibre();
    }
    else{
        for (const auto& bloque : simulador->obtenerBuddySystem()->obtenerBloques()){
            if (bloque.estaLibre())
                memoriaLibre += bloque.getTamano();
        }
    }

    // Calcular porcentajes
    const int ocupada = memoriaTotal - memoriaLibre;
    const float ocupacion = memoriaTotal > 0 ? (float)ocupada / memoriaTotal : 0.0f;
    const float completados = admitidos > 0 ? (float)terminados / admitidos : 0.0f;

    // Estadisticas principales
    indicador(40, "Procesos generados", generados);
    indicador(299, "Procesos admitidos", admitidos);
    indicador(558, "Procesos completados", terminados);
    indicador(817, "Ciclos ejecutados", simulador->getCiclo());

    char buf[128];

    // Panel de configuracion
    tarjeta(40, 280, 495, 228);
    texto("Configuracion utilizada", 60, 297, 21, blanco);

    texto("Algoritmo de memoria", 60, 338, 15, secundario);
    texto(algoritmo, 312, 338, 17, verde);

    snprintf(buf, sizeof(buf), "%d MB", simulador->getMemoriaMB());
    texto("Memoria total", 60, 369, 15, secundario);
    texto(buf, 312, 369, 17, blanco);

    snprintf(buf, sizeof(buf), "%d", simulador->getCuantoSistema());
    texto("Quantum del sistema", 60, 400, 15, secundario);
    texto(buf, 312, 400, 17, blanco);

    snprintf(buf, sizeof(buf), "%d KB", simulador->getTamanoMaximo());
    texto("Tamano maximo de proceso", 60, 431, 15, secundario);
    texto(buf, 312, 431, 17, blanco);

    snprintf(buf, sizeof(buf), "%d", simulador->getCuantoMaximo());
    texto("Quantum maximo de proceso", 60, 462, 15, secundario);
    texto(buf, 312, 462, 17, blanco);

    // Panel de memoria
    tarjeta(550, 280, 510, 228);
    texto("Estado final de la memoria", 570, 297, 21, blanco);

    snprintf(buf, sizeof(buf), "%.1f%% ocupada", ocupacion * 100.0f);
    texto(buf, 570, 334, 27, verde);

    // Barra de ocupacion
    DrawRectangleRec(R(570, 378, 470, 24), libreColor);

    if (ocupada > 0)
        DrawRectangleRec(R(570, 378, 470 * ocupacion, 24), azul);

    DrawRectangleLinesEx(R(570, 378, 470, 24), 1.0f, borde);

    // Indicador de memoria reservada
    DrawRectangleRec(R(570, 421, 13, 13), azul);
    snprintf(buf, sizeof(buf), "Reservada: %d KB", ocupada);
    texto(buf, 590, 420, 15, blanco);

    // Indicador de memoria libre
    DrawRectangleRec(R(805, 421, 13, 13), libreColor);
    snprintf(buf, sizeof(buf), "Libre: %d KB", memoriaLibre);
    texto(buf, 825, 420, 15, blanco);

    if (modo == AlgoritmoMemoria::BuddySystem)
        texto("Incluye la fragmentacion interna de Buddy System.", 570, 464, 15, secundario);
    else
        texto("Ocupacion al detener la simulacion.", 570, 464, 15, secundario);

    
    // Desplazamiento de las tablas de resultados
    static int scrollRR = 0;
    static int scrollPendientes = 0;

    // Porcentaje de procesos completados
    if (admitidos > 0)
        snprintf(buf, sizeof(buf), "Finalizados / admitidos: %.1f%%", completados * 100.0f);
    else
        snprintf(buf, sizeof(buf), "Finalizados / admitidos: N/D");

    texto(buf, 740, 132, 15, verde);

    // Dibujar una tabla de procesos con desplazamiento
    auto tablaProcesos = [&](float x, float ancho, const char* titulo,
        const std::deque<Proceso*>& cola, int& scroll, bool esRR){

        tarjeta(x, 523, ancho, 141);

        snprintf(buf, sizeof(buf), "%s (%d)", titulo, (int)cola.size());
        texto(buf, x + 15, 533, 17, blanco);

        // Encabezados
        DrawRectangleRec(R(x + 12, 557, ancho - 24, 23), Color{8, 43, 31, 255});
        texto("Orden", x + 22, 562, 13, secundario);
        texto("Proceso", x + 100, 562, 13, secundario);
        texto("Memoria", x + 230, 562, 13, secundario);
        texto(esRR ? "Restante" : "Quantum", x + 360, 562, 13, secundario);

        // Controlar desplazamiento con la rueda del raton
        const int visibles = 3;
        const int maxScroll = std::max(0, (int)cola.size() - visibles);

        if (CheckCollisionPointRec(GetMousePosition(), R(x, 523, ancho, 141)))
            scroll -= (int)GetMouseWheelMove();

        scroll = std::clamp(scroll, 0, maxScroll);

        // Mostrar los procesos conservando su orden
        if (cola.empty()){
            texto("No hay procesos pendientes.", x + 22, 596, 15, secundario);
        }
        else{
            for (int i = scroll; i < (int)cola.size() && i < scroll + visibles; i++){
                const Proceso* p = cola[i];
                const float y = 584 + (i - scroll) * 20;
                const Color color = esRR && i == 0 ? verde : blanco;

                snprintf(buf, sizeof(buf), "%d", i + 1);
                texto(buf, x + 22, y, 14, color);

                snprintf(buf, sizeof(buf), "P%d", p->getId());
                texto(buf, x + 100, y, 14, color);

                snprintf(buf, sizeof(buf), "%d KB", p->getTamano());
                texto(buf, x + 230, y, 14, blanco);

                snprintf(buf, sizeof(buf), "%d", p->getcuantoRestante());
                texto(buf, x + 360, y, 14, blanco);

                DrawLine(X(x + 12), Y(y + 18), X(x + ancho - 12), Y(y + 18), borde);
            }
        }

        // Indicar si existen mas procesos
        if (maxScroll > 0){
            snprintf(buf, sizeof(buf), "%d-%d de %d | Usar rueda del raton",
                scroll + 1, std::min(scroll + visibles, (int)cola.size()), (int)cola.size());

            texto(buf, x + 15, 646, 12, secundario);
        }
    };

    // Procesos que quedaron dentro de Round Robin
    tablaProcesos(40, 495, "Cola Round Robin", simulador->obtenerColaRoundRobin(), scrollRR, true);

    // Procesos que no consiguieron ingresar a memoria
    tablaProcesos(550, 510, "Pendiente de ingresar", simulador->obtenerPendientes(), scrollPendientes, false);

    // Regresar a configuracion
    GuiSetStyle(DEFAULT, TEXT_SIZE, F(15));

    if (GuiButton(R(740, 674, 320, 36), "VOLVER A CONFIGURACION")){
        scrollRR = 0;
        scrollPendientes = 0;
        simulador.reset();
        mensaje.clear();
        configuracionCreada = false;
        pantallaActual = Pantalla::Configuracion;
    }
}

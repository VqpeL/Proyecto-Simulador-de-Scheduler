#include "interfaz.h"
#include "raygui.h"

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace
{
    const Color FONDO{3, 20, 14, 255};
    const Color PANEL{4, 29, 21, 255};
    const Color PANEL_INTERNO{8, 43, 31, 255};
    const Color BORDE{39, 112, 78, 255};
    const Color VERDE{91, 245, 125, 255};
    const Color VERDE_OSCURO{22, 145, 63, 255};
    const Color BLANCO{240, 248, 243, 255};
    const Color SECUNDARIO{185, 207, 193, 255};
    const Color AZUL{18, 91, 190, 255};
    const Color MORADO{125, 43, 161, 255};
    const Color AMARILLO{237, 205, 53, 255};

    struct Lienzo
    {
        float sx;
        float sy;
        float s;

        float x(float v) const { return v * sx; }
        float y(float v) const { return v * sy; }
        float w(float v) const { return v * sx; }
        float h(float v) const { return v * sy; }
        int font(float v) const { return std::max(10, (int)(v * s)); }
    };

    void texto(const Lienzo& c, const char* value, float x, float y,
               int size, Color color = BLANCO)
    {
        DrawText(value, (int)c.x(x), (int)c.y(y), c.font((float)size), color);
    }

    void textoConBorde(const Lienzo& c, const char* value, int x, int y,
                       int size, Color color = BLANCO)
    {
        const int px = (int)c.x((float)x);
        const int py = (int)c.y((float)y);
        const int fs = c.font((float)size);
        const int grosor = std::max(1, (int)c.s);
        const Color borde{0, 0, 0, 235};

        for (int dy = -grosor; dy <= grosor; ++dy)
        {
            for (int dx = -grosor; dx <= grosor; ++dx)
            {
                if (dx == 0 && dy == 0) continue;
                DrawText(value, px + dx, py + dy, fs, borde);
            }
        }
        DrawText(value, px, py, fs, color);
    }

    void panel(const Lienzo& c, Rectangle r)
    {
        Rectangle scaled{c.x(r.x), c.y(r.y), c.w(r.width), c.h(r.height)};
        DrawRectangleRounded(scaled, 0.035f, 8, PANEL);
        DrawRectangleRoundedLinesEx(scaled, 0.035f, 8, 1.3f, BORDE);
    }

    void titulo(const Lienzo& c, const char* value, float x, float y)
    {
        DrawRectangleRounded(
            Rectangle{c.x(x), c.y(y + 1), c.w(6), c.h(25)},
            0.4f, 6, VERDE);
        texto(c, value, x + 18, y, 21, BLANCO);
    }

    Color colorProceso(int id)
    {
        static const Color colores[] = {
            {17, 91, 185, 255}, {112, 39, 151, 255},
            {15, 125, 105, 255}, {153, 83, 22, 255},
            {41, 83, 151, 255}
        };
        return colores[(id > 0 ? id - 1 : 0) % 5];
    }

    void tarjetaProceso(const Lienzo& c, Rectangle r, const Proceso& p,
                        bool actual, bool compacto = false)
    {
        Rectangle a{c.x(r.x), c.y(r.y), c.w(r.width), c.h(r.height)};
        Color fondo = actual ? Color{0, 75, 34, 255} : PANEL_INTERNO;
        DrawRectangleRounded(a, 0.10f, 8, fondo);
        DrawRectangleRoundedLinesEx(a, 0.10f, 8,
                                     actual ? 2.0f : 1.2f,
                                     actual ? VERDE : Color{130, 171, 153, 255});

        char b[80];
        snprintf(b, sizeof(b), "P%d", p.getId());
        int fs = compacto ? 19 : 28;
        int tw = MeasureText(b, c.font((float)fs));
        textoConBorde(c, b,
                      (int)((a.x + (a.width - tw) / 2) / c.sx),
                      (int)((a.y + c.y(compacto ? 7 : 8)) / c.sy),
                      fs, BLANCO);

        snprintf(b, sizeof(b), "%d KB", p.getTamano());
        tw = MeasureText(b, c.font(compacto ? 13 : 17));
        textoConBorde(c, b,
                      (int)((a.x + (a.width - tw) / 2) / c.sx),
                      (int)((a.y + c.y(compacto ? 30 : 42)) / c.sy),
                      compacto ? 13 : 17, BLANCO);

        snprintf(b, sizeof(b), "Restante: %d", p.getcuantoRestante());
        tw = MeasureText(b, c.font(14));
        textoConBorde(c, b,
                      (int)((a.x + (a.width - tw) / 2) / c.sx),
                      (int)((a.y + c.y(compacto ? 49 : 67)) / c.sy),
                      14, SECUNDARIO);

        if (!compacto)
        {
            const char* estado = actual ? "EJECUTANDO" : "EN ESPERA";
            int bw = (int)c.w(actual ? 124 : 112);
            int bh = (int)c.h(27);
            int bx = (int)(a.x + (a.width - bw) / 2);
            int by = (int)(a.y + c.y(91));
            DrawRectangleRounded(Rectangle{(float)bx, (float)by,
                                            (float)bw, (float)bh},
                                 0.35f, 8, actual ? VERDE : Color{31, 91, 77, 255});
            int sf = c.font(13);
            int sw = MeasureText(estado, sf);
            textoConBorde(c, estado,
                          (int)((bx + (bw - sw) / 2) / c.sx),
                          (int)((by + (bh - sf) / 2) / c.sy),
                          13, actual ? Color{0, 30, 12, 255} : BLANCO);
        }
    }

    void dibujarBloque(const Lienzo& c, float x, float y, float w, float h,
                       int id, int size, bool libre, int restante)
    {
        Color color = libre ? Color{0, 133, 47, 255} : colorProceso(id);
        Rectangle r{c.x(x), c.y(y), c.w(w), c.h(h)};
        DrawRectangleRec(r, color);
        DrawRectangleLinesEx(r, 1.5f, Color{225, 245, 230, 255});
        if (w >= 65)
        {
            char linea1[48], linea2[40], linea3[40];
            snprintf(linea1, sizeof(linea1), "%s", libre ? "Libre" : "");
            if (!libre)
            {
                if (w >= 100) snprintf(linea1, sizeof(linea1), "P%d", id);
                else snprintf(linea1, sizeof(linea1), "P%d T:%d", id, restante);
            }
            snprintf(linea2, sizeof(linea2), "%d KB", size);
            int fs = c.font(w >= 100 ? 16 : 13);
            int w1 = MeasureText(linea1, fs);
            int w2 = MeasureText(linea2, fs);
            textoConBorde(c, linea1,
                          (int)((r.x + (r.width - w1) / 2) / c.sx),
                          (int)((r.y + c.y(7)) / c.sy), w >= 100 ? 16 : 13, BLANCO);
            textoConBorde(c, linea2,
                          (int)((r.x + (r.width - w2) / 2) / c.sx),
                          (int)((r.y + c.y(29)) / c.sy), w >= 100 ? 16 : 13, BLANCO);
            if (!libre && w >= 100)
            {
                snprintf(linea3, sizeof(linea3), "Restante: %d", restante);
                int fs3 = c.font(12);
                int w3 = MeasureText(linea3, fs3);
                textoConBorde(c, linea3,
                              (int)((r.x + (r.width - w3) / 2) / c.sx),
                              (int)((r.y + c.y(49)) / c.sy), 12, BLANCO);
            }
        }
    }

    const char* nombreEvento(const std::string& tipo)
    {
        if (tipo == "generacion") return "Llegada";
        if (tipo == "asignacion") return "Asignacion";
        if (tipo == "espera") return "Espera";
        if (tipo == "ejecucion") return "Ejecucion";
        if (tipo == "liberacion") return "Liberacion";
        return "Operacion";
    }

    Color colorEvento(const std::string& tipo)
    {
        if (tipo == "generacion") return AZUL;
        if (tipo == "espera") return AMARILLO;
        if (tipo == "asignacion") return VERDE_OSCURO;
        if (tipo == "liberacion") return Color{24, 130, 72, 255};
        if (tipo == "ejecucion") return Color{33, 92, 160, 255};
        return MORADO;
    }
}

void Interfaz::dibujarEjecucion()
{
    ClearBackground(FONDO);

    const float sw = (float)GetScreenWidth();
    const float sh = (float)GetScreenHeight();
    const Lienzo c{sw / 1672.0f, sh / 941.0f,
                   std::min(sw / 1672.0f, sh / 941.0f)};

    if (!simulador)
    {
        texto(c, "No existe una simulacion activa.", 40, 40, 22, RED);
        return;
    }

    // Cabecera
    DrawRectangle(0, 0, (int)sw, (int)c.y(91), Color{0, 17, 11, 255});
    DrawRectangleRounded(Rectangle{c.x(42), c.y(13), c.w(12), c.h(65)},
                         0.35f, 8, VERDE);
    texto(c, "Simulador de Sistemas Operativos", 76, 8, 39, BLANCO);
    texto(c, "Planificacion Round Robin  |  Administracion de Memoria",
          76, 57, 21, SECUNDARIO);

    Rectangle estado{c.x(1352), c.y(21), c.w(262), c.h(47)};
    DrawRectangleRounded(estado, 0.5f, 10,
                         simulacionPausada ? Color{70, 65, 17, 255} : PANEL_INTERNO);
    DrawRectangleRoundedLinesEx(estado, 0.5f, 10, 1.5f, VERDE);
    DrawCircle((int)c.x(1382), (int)c.y(44), c.w(8),
               simulacionPausada ? AMARILLO : VERDE);
    texto(c, simulacionPausada ? "Simulacion Pausada" : "Simulacion Activa",
          1405, 31, 20, BLANCO);

    const char* algoritmo = "First Fit";
    if (simulador->getAlgoritmo() == AlgoritmoMemoria::BuddySystem)
        algoritmo = "Buddy System";
    else if (simulador->getAlgoritmo() == AlgoritmoMemoria::WorstFit)
        algoritmo = "Worst Fit";

    // Configuracion actual
    panel(c, {30, 93, 1588, 87});
    titulo(c, "Configuracion Actual", 58, 120);
    DrawLine((int)c.x(388), (int)c.y(109), (int)c.x(388), (int)c.y(166), BORDE);
    DrawLine((int)c.x(694), (int)c.y(109), (int)c.x(694), (int)c.y(166), BORDE);
    DrawLine((int)c.x(1015), (int)c.y(109), (int)c.x(1015), (int)c.y(166), BORDE);
    DrawLine((int)c.x(1315), (int)c.y(109), (int)c.x(1315), (int)c.y(166), BORDE);

    char buf[128];
    texto(c, "Memoria Total", 458, 111, 18, SECUNDARIO);
    snprintf(buf, sizeof(buf), "%d MB (%d KB)", simulador->getMemoriaMB(),
             simulador->getMemoriaMB() * 1024);
    texto(c, buf, 458, 139, 25, BLANCO);

    texto(c, "Algoritmo de Memoria", 748, 111, 18, SECUNDARIO);
    texto(c, algoritmo, 748, 139, 25, VERDE);

    texto(c, "Quantum del Sistema", 1070, 111, 18, SECUNDARIO);
    snprintf(buf, sizeof(buf), "%d", simulador->getCuantoSistema());
    texto(c, buf, 1070, 139, 25, BLANCO);

    texto(c, "Ciclo Actual", 1382, 111, 18, SECUNDARIO);
    snprintf(buf, sizeof(buf), "%d", simulador->getCiclo());
    texto(c, buf, 1382, 139, 25, BLANCO);

    // Round Robin y pendientes
    panel(c, {30, 192, 887, 195});
    panel(c, {934, 192, 684, 195});
    titulo(c, "Round Robin - Cola de Listos", 57, 207);
    titulo(c, "Procesos Pendientes", 958, 207);

    const auto& cola = simulador->obtenerColaRoundRobin();
    const ResultadoCiclo& ultimo = simulador->obtenerUltimoResultado();

    // La cola conserva el orden Round Robin y se desplaza horizontalmente.
    const Rectangle viewportCola{
        c.x(78), c.y(241), c.w(817), c.h(127)
    };
    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, viewportCola))
        scrollCola -= GetMouseWheelMove() * c.w(95);

    const float anchoTarjetaRR = 208.0f;
    const float pasoTarjetaRR = 270.0f;
    const float anchoContenidoRR = cola.empty()
        ? 0.0f : 20.0f + (float)(cola.size() - 1) * pasoTarjetaRR + anchoTarjetaRR;
    const float maxScrollRR = std::max(0.0f, anchoContenidoRR - 817.0f);
    scrollCola = std::max(0.0f, std::min(scrollCola, maxScrollRR));

    BeginScissorMode((int)viewportCola.x, (int)viewportCola.y,
                     (int)viewportCola.width, (int)viewportCola.height);

    int indiceRR = 0;
    for (const Proceso* proceso : cola)
    {
        const float cardX = 99.0f + indiceRR * pasoTarjetaRR - scrollCola;
        tarjetaProceso(c, {cardX, 246, anchoTarjetaRR, 128}, *proceso,
                       simulador->hayUltimoResultado() &&
                       proceso->getId() == ultimo.idProceso);
        if (indiceRR > 0)
            texto(c, ">", cardX - 31.0f, 288, 34, BLANCO);
        ++indiceRR;
    }
    EndScissorMode();

    if (cola.empty())
        texto(c, "No hay procesos en la cola de listos.", 80, 270, 18, SECUNDARIO);

    // Indicador de desplazamiento horizontal.
    if (maxScrollRR > 0.0f)
    {
        const float trackX = 80.0f, trackY = 374.0f, trackW = 812.0f;
        DrawRectangleRounded(Rectangle{c.x(trackX), c.y(trackY),
                                       c.w(trackW), c.h(5)}, 0.5f, 6,
                             Color{34, 67, 51, 255});
        const float thumbW = std::max(45.0f, trackW * (817.0f / anchoContenidoRR));
        const float thumbX = trackX + (trackW - thumbW) * (scrollCola / maxScrollRR);
        DrawRectangleRounded(Rectangle{c.x(thumbX), c.y(trackY),
                                       c.w(thumbW), c.h(5)}, 0.5f, 6, VERDE);
    }

    // Tabla de pendientes
    DrawRectangleRounded(Rectangle{c.x(955), c.y(249), c.w(640), c.h(42)},
                         0.08f, 8, PANEL_INTERNO);
    texto(c, "Proceso", 982, 260, 16, BLANCO);
    texto(c, "Tamano (KB)", 1092, 260, 16, BLANCO);
    texto(c, "Quantum", 1255, 260, 16, BLANCO);
    texto(c, "Estado", 1430, 260, 16, BLANCO);

    const auto& pendientes = simulador->obtenerPendientes();
    float py = 301;
    int pendingCount = 0;
    for (const Proceso* p : pendientes)
    {
        if (pendingCount >= 2) break;
        if (pendingCount % 2 == 0)
            DrawRectangle(c.x(955), c.y(py), c.w(640), c.h(43), Color{5, 37, 27, 255});
        snprintf(buf, sizeof(buf), "P%d", p->getId());
        texto(c, buf, 1005, py + 7, 22, BLANCO);
        snprintf(buf, sizeof(buf), "%d", p->getTamano());
        texto(c, buf, 1135, py + 7, 22, BLANCO);
        snprintf(buf, sizeof(buf), "%d", p->getcuantoInicial());
        texto(c, buf, 1277, py + 7, 22, BLANCO);
        DrawRectangleRounded(Rectangle{c.x(1375), c.y(py + 5), c.w(205), c.h(32)},
                             0.25f, 8, Color{91, 67, 8, 255});
        DrawRectangleRoundedLinesEx(Rectangle{c.x(1375), c.y(py + 5), c.w(205), c.h(32)},
                                     0.25f, 8, 1.4f, AMARILLO);
        textoConBorde(c, "Esperando memoria", 1390, (int)(py + 11),
                      15, Color{255, 245, 170, 255});
        py += 47;
        ++pendingCount;
    }
    if (pendientes.empty())
        texto(c, "No hay procesos pendientes.", 982, 315, 17, SECUNDARIO);
    else if (pendientes.size() > 2)
    {
        snprintf(buf, sizeof(buf), "Y %d mas...", (int)pendientes.size() - 2);
        texto(c, buf, 982, 365, 13, SECUNDARIO);
    }

    // Representacion de memoria
    panel(c, {30, 399, 1588, 168});
    titulo(c, "Representacion de Memoria", 55, 413);
    snprintf(buf, sizeof(buf), "Memoria: %d KB", simulador->getMemoriaMB() * 1024);
    DrawRectangleRounded(Rectangle{c.x(1403), c.y(409), c.w(197), c.h(34)},
                         0.3f, 8, PANEL_INTERNO);
    texto(c, buf, 1420, 416, 16, BLANCO);

    const float mx = 76, my = 453, mw = 1506, mh = 64;
    const int total = simulador->getMemoriaMB() * 1024;
    float cursor = mx;
    int ocupados = 0, libres = 0, memoriaLibre = 0;

    auto renderBloques = [&](const auto& bloques, auto inicio, auto tamano,
                             auto id, auto libre, auto restante)
    {
        for (const auto& b : bloques)
        {
            const int size = tamano(b);
            const bool isFree = libre(b);
            const int pid = id(b);
            const float bw = mw * ((float)size / (float)total);
            dibujarBloque(c, cursor, my, bw, mh, pid, size, isFree,
                          isFree ? 0 : restante(b));
            cursor += bw;
            if (isFree) { ++libres; memoriaLibre += size; }
            else ++ocupados;
        }
    };

    if (simulador->getAlgoritmo() == AlgoritmoMemoria::FirstFit)
    {
        const auto* a = simulador->obtenerFirstFit();
        if (a) renderBloques(a->obtenerBloques(),
            [](const auto& b){ return b.inicio; },
            [](const auto& b){ return b.tamano; },
            [](const auto& b){ return b.proceso ? b.proceso->getId() : -1; },
            [](const auto& b){ return b.proceso == nullptr; },
            [](const auto& b){ return b.proceso ? b.proceso->getcuantoRestante() : 0; });
    }
    else if (simulador->getAlgoritmo() == AlgoritmoMemoria::WorstFit)
    {
        const auto* a = simulador->obtenerWorstFit();
        if (a) renderBloques(a->obtenerBloques(),
            [](const auto& b){ return b.inicio; },
            [](const auto& b){ return b.tamano; },
            [](const auto& b){ return b.proceso ? b.proceso->getId() : -1; },
            [](const auto& b){ return b.proceso == nullptr; },
            [](const auto& b){ return b.proceso ? b.proceso->getcuantoRestante() : 0; });
    }
    else
    {
        const auto* a = simulador->obtenerBuddySystem();
        if (a) renderBloques(a->obtenerBloques(),
            [](const auto& b){ return b.getInicio(); },
            [](const auto& b){ return b.getTamano(); },
            [](const auto& b){ return b.getIdProceso(); },
            [](const auto& b){ return b.estaLibre(); },
            [](const auto& b){ return b.getProceso().getcuantoRestante(); });
    }

    DrawRectangleRounded(Rectangle{c.x(82), c.y(531), c.w(18), c.h(18)},
                         0.2f, 6, AZUL);
    texto(c, "Proceso (ocupado)", 126, 531, 18, BLANCO);
    DrawRectangleRounded(Rectangle{c.x(348), c.y(531), c.w(18), c.h(18)},
                         0.2f, 6, VERDE_OSCURO);
    texto(c, "Hueco (libre)", 392, 531, 18, BLANCO);
    DrawLine((int)c.x(580), (int)c.y(530), (int)c.x(580), (int)c.y(556), BORDE);
    snprintf(buf, sizeof(buf), "Bloques ocupados: %d", ocupados);
    texto(c, buf, 646, 531, 18, BLANCO);
    DrawLine((int)c.x(923), (int)c.y(530), (int)c.x(923), (int)c.y(556), BORDE);
    snprintf(buf, sizeof(buf), "Huecos libres: %d", libres);
    texto(c, buf, 995, 531, 18, BLANCO);
    DrawLine((int)c.x(1218), (int)c.y(530), (int)c.x(1218), (int)c.y(556), BORDE);
    snprintf(buf, sizeof(buf), "Memoria libre: %d KB", memoriaLibre);
    texto(c, buf, 1290, 531, 18, BLANCO);

    // Registro de operaciones y detalle del algoritmo
    panel(c, {30, 580, 998, 255});
    panel(c, {1041, 580, 577, 255});
    titulo(c, "Registro de Operaciones", 55, 592);
    titulo(c, "Detalle del Algoritmo", 1065, 592);

    const auto& eventos = simulador->obtenerEventos();
    const float logX = 50.0f;
    const float logY = 626.0f;
    const float logW = 958.0f;
    const float logH = 197.0f;
    const float altoFila = 35.0f;
    const float altoContenidoLog = (float)eventos.size() * altoFila;
    const float maxScrollLog = std::max(0.0f, altoContenidoLog - logH);

    // Rueda del mouse sobre el registro: desplazamiento vertical.
    Rectangle viewportLog{c.x(logX), c.y(logY), c.w(logW), c.h(logH)};
    mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, viewportLog))
    {
        const float desplazamiento = GetMouseWheelMove();
        if (desplazamiento != 0.0f)
        {
            scrollRegistro -= desplazamiento * c.h(42);
            registroMovidoManualmente = true;
        }
    }

    // Mientras el usuario no intervenga, mantener visible el evento mas reciente.
    if ((int)eventos.size() > cantidadEventosAnterior &&
        !registroMovidoManualmente)
    {
        scrollRegistro = maxScrollLog;
    }

    cantidadEventosAnterior = (int)eventos.size();
    scrollRegistro = std::max(0.0f, std::min(scrollRegistro, maxScrollLog));

    BeginScissorMode((int)viewportLog.x, (int)viewportLog.y,
                     (int)viewportLog.width, (int)viewportLog.height);

    for (int i = 0; i < (int)eventos.size(); ++i)
    {
        const Evento& e = eventos[(size_t)i];
        const float rowY = logY + i * altoFila - scrollRegistro;

        if (rowY + altoFila < logY || rowY > logY + logH)
            continue;

        DrawLine((int)c.x(50), (int)c.y(rowY + 34),
                 (int)c.x(1008), (int)c.y(rowY + 34),
                 Color{28, 68, 50, 255});
        DrawRectangleRounded(Rectangle{c.x(80), c.y(rowY + 3),
                                       c.w(108), c.h(26)},
                             0.25f, 7, colorEvento(e.tipo));
        textoConBorde(c, nombreEvento(e.tipo), 94, (int)(rowY + 7), 14, BLANCO);

        std::string descripcion = e.descripcion;
        if (descripcion.size() > 90)
            descripcion = descripcion.substr(0, 87) + "...";
        texto(c, descripcion.c_str(), 215, rowY + 6, 16, BLANCO);

        snprintf(buf, sizeof(buf), "C%d", e.ciclo);
        texto(c, buf, 925, rowY + 7, 14, SECUNDARIO);
    }
    EndScissorMode();

    if (eventos.empty())
        texto(c, "Las operaciones apareceran aqui al avanzar los ciclos.",
              80, 650, 17, SECUNDARIO);

    // Barra de desplazamiento vertical del registro.
    if (maxScrollLog > 0.0f)
    {
        const float trackX = 1013.0f, trackY = logY, trackH = logH;
        DrawRectangleRounded(Rectangle{c.x(trackX), c.y(trackY),
                                       c.w(6), c.h(trackH)}, 0.5f, 6,
                             Color{34, 67, 51, 255});
        const float thumbH = std::max(28.0f, trackH * (logH / altoContenidoLog));
        const float thumbY = trackY + (trackH - thumbH) * (scrollRegistro / maxScrollLog);
        DrawRectangleRounded(Rectangle{c.x(trackX), c.y(thumbY),
                                       c.w(6), c.h(thumbH)}, 0.5f, 6, VERDE);
    }

    // El proyecto registra eventos generales; se muestra el evento real mas
    // reciente en lugar de inventar una traza interna que el algoritmo no expone.
    if (!eventos.empty())
    {
        const Evento& e = eventos.back();
        texto(c, algoritmo, 1085, 640, 22, VERDE);
        texto(c, "Ultima operacion registrada:", 1085, 680, 16, SECUNDARIO);
        DrawTextEx(GetFontDefault(), e.descripcion.c_str(),
                   Vector2{c.x(1085), c.y(711)},
                   c.font(17), 1.0f, BLANCO);
        snprintf(buf, sizeof(buf), "Ciclo asociado: %d", e.ciclo);
        texto(c, buf, 1085, 790, 15, SECUNDARIO);
    }
    else
    {
        texto(c, algoritmo, 1085, 640, 22, VERDE);
        texto(c, "Aun no hay operaciones registradas.", 1085, 690, 16, SECUNDARIO);
    }

    // Barra inferior y controles
    panel(c, {30, 847, 1588, 73});

    Rectangle next{c.x(71), c.y(860), c.w(234), c.h(48)};
    Rectangle pause{c.x(324), c.y(860), c.w(165), c.h(48)};
    Rectangle stop{c.x(508), c.y(860), c.w(167), c.h(48)};

    // Los atajos de teclado ejecutan exactamente las mismas acciones que los botones.
    const bool avanzar = GuiButton(next, "[N] Siguiente ciclo") || IsKeyPressed(KEY_N);
    const bool alternarPausa = GuiButton(
        pause, simulacionPausada ? "[P] Reanudar" : "[P] Pausar") ||
        IsKeyPressed(KEY_P);
    const bool detener = GuiButton(stop, "[S] Detener") || IsKeyPressed(KEY_S);

    if (avanzar && !simulacionPausada)
        simulador->ejecutarCiclo();

    if (alternarPausa)
        simulacionPausada = !simulacionPausada;

    if (detener)
    {
        simulador->detener();
        simulacionPausada = false;
        pantallaActual = Pantalla::Resultados;
    }

    DrawLine((int)c.x(793), (int)c.y(860), (int)c.x(793), (int)c.y(907), BORDE);

    texto(c, "Procesos Atendidos", 900, 864, 16, SECUNDARIO);
    snprintf(buf, sizeof(buf), "%d", simulador->getProcesosAdmitidos());
    texto(c, buf, 900, 884, 24, BLANCO);
    DrawLine((int)c.x(1074), (int)c.y(860), (int)c.x(1074), (int)c.y(907), BORDE);

    texto(c, "Procesos Completados", 1155, 864, 16, SECUNDARIO);
    snprintf(buf, sizeof(buf), "%d", simulador->getProcesosTerminados());
    texto(c, buf, 1155, 884, 24, BLANCO);
    DrawLine((int)c.x(1356), (int)c.y(860), (int)c.x(1356), (int)c.y(907), BORDE);

    texto(c, "Ciclos Ejecutados", 1435, 864, 16, SECUNDARIO);
    snprintf(buf, sizeof(buf), "%d", simulador->getCiclo());
    texto(c, buf, 1435, 884, 24, BLANCO);
}

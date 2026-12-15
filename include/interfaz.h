
#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "raylib.h"
#include "simulador.h"

#include <memory>
#include <string>

enum class Pantalla
{
    Configuracion,
    Ejecucion,
    Resultados
};

void dibujarBloqueMemoria(
    Rectangle area,
    int inicio,
    int tamano,
    int idProceso,
    bool libre
);

void dibujarTarjetaProceso(
    Rectangle area,
    const Proceso& proceso,
    bool ejecutando
);

class Interfaz
{
private:
    // Configuración seleccionada
    int memoria = 0;
    int algoritmo = 0;

    char quantumSistemaTexto[8] = "4";
    char tamanoMaximoTexto[8] = "512";
    char quantumMaximoTexto[8] = "20";

    // Estados de los controles
    bool editMemoria = false;
    bool editAlgoritmo = false;

    bool editQuantum = false;
    bool editTamano = false;
    bool editQuantumMaximo = false;

    bool configuracionCreada = false;
    bool simulacionPausada = false;
    int nivelVelocidad = 0;
    float tiempoAcumulado = 0.0f;
    float scrollRegistro = 0.0f;
    bool registroMovidoManualmente = false;
    int cantidadEventosAnterior = 0;
    float scrollCola = 0.0f;

    std::string mensaje = "";

    std::unique_ptr<Simulador> simulador;

    // Opciones de los desplegables
    const char* opcionesMemoria = "1 MB;4 MB;8 MB";
    const char* opcionesAlgoritmo =
        "First Fit;Buddy System;Worst Fit";

    // Áreas de los controles
    Rectangle areaMemoria = {75, 310, 430, 40};
    Rectangle areaAlgoritmo = {590, 310, 395, 40};

    Rectangle areaQuantum = {75, 415, 430, 40};
    Rectangle areaTamano = {590, 415, 395, 40};
    Rectangle areaQuantumMaximo = {75, 520, 430, 40};

    Pantalla pantallaActual = Pantalla::Configuracion;

    void dibujarConfiguracion();
    void dibujarEjecucion();
    void dibujarResultados();

public:
    void ejecutar();
};

#endif

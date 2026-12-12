
#ifndef SIMULADOR_H
#define SIMULADOR_H

#include <deque>
#include <list>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "procesos.h"
#include "roundRobin.h"
#include "FirstFit.h"
#include "buddySystem.h"
#include "worstfit.h"

enum class AlgoritmoMemoria {
    FirstFit,
    BuddySystem,
    WorstFit
};

struct Evento {
    int ciclo;
    std::string tipo;
    std::string descripcion;
};

class Simulador {
private:
    int memoriaMB;
    int memoriaKB;
    int cuantoSistema;
    int tamanoMaximo;
    int cuantoMaximo;

    AlgoritmoMemoria algoritmo;

    std::unique_ptr<FirstFit> firstFit;
    std::unique_ptr<BuddySystem> buddy;
    std::unique_ptr<WorstFit> worstFit;

    RoundRobin roundRobin;

    // Se utiliza list para conservar las direcciones de los procesos.
    std::list<Proceso> procesos;

    // Procesos que todavía no consiguen memoria.
    std::deque<Proceso*> pendientes;

    std::vector<Evento> eventos;

    std::mt19937 generador;

    int siguienteId;
    int ciclo;
    int procesosAdmitidos;
    int procesosTerminados;
    ResultadoCiclo ultimoResultado{};
    bool hayResultado;
    bool detenido;

    int aleatorio(int minimo, int maximo);
    void generarProceso();
    bool asignarMemoria(Proceso& proceso);
    void liberarMemoria(int idProceso);
    void registrarEvento(const std::string& tipo,
                         const std::string& descripcion);

public:
    Simulador(int memoriaMB,
              int cuantoSistema,
              int tamanoMaximo,
              int cuantoMaximo,
              AlgoritmoMemoria algoritmo);

    void ejecutarCiclo();
    void detener();

    int getCiclo() const;
    int getProcesosGenerados() const;
    int getProcesosAdmitidos() const;
    int getProcesosTerminados() const;

    int getMemoriaMB() const;
    int getCuantoSistema() const;
    int getTamanoMaximo() const;
    int getCuantoMaximo() const;

    AlgoritmoMemoria getAlgoritmo() const;

    bool estaDetenido() const;
    bool hayProcesosPendientes() const;
    bool hayUltimoResultado() const;

    const std::list<Proceso>& obtenerProcesos() const;
    const std::deque<Proceso*>& obtenerPendientes() const;
    const std::deque<Proceso*>& obtenerColaRoundRobin() const;
    const std::vector<Evento>& obtenerEventos() const;

    const FirstFit* obtenerFirstFit() const;
    const BuddySystem* obtenerBuddySystem() const;
    const WorstFit* obtenerWorstFit() const;
    const ResultadoCiclo& obtenerUltimoResultado() const;
};

#endif


#include "simulador.h"

#include <stdexcept>
#include <utility>

Simulador::Simulador(int memoriaMB,
                     int cuantoSistema,
                     int tamanoMaximo,
                     int cuantoMaximo,
                     AlgoritmoMemoria algoritmo)
    : memoriaMB(memoriaMB),
      memoriaKB(memoriaMB * 1024),
      cuantoSistema(cuantoSistema),
      tamanoMaximo(tamanoMaximo),
      cuantoMaximo(cuantoMaximo),
      algoritmo(algoritmo),
      roundRobin(cuantoSistema),
      generador(std::random_device{}()),
      siguienteId(1),
      ciclo(0),
      procesosAdmitidos(0),
      procesosTerminados(0),
      hayResultado(false),
      detenido(false)
{
    if (memoriaMB != 1 && memoriaMB != 4 && memoriaMB != 8) {
        throw std::invalid_argument("Memoria invalida.");
    }

    if (cuantoSistema <= 0 || cuantoMaximo <= 0) {
        throw std::invalid_argument("Quantum invalido.");
    }

    if (tamanoMaximo < 32 || tamanoMaximo > memoriaKB) {
        throw std::invalid_argument("Tamano maximo invalido.");
    }

    switch (algoritmo) {
        case AlgoritmoMemoria::FirstFit:
            firstFit = std::make_unique<FirstFit>(memoriaKB);
            break;

        case AlgoritmoMemoria::BuddySystem:
            buddy = std::make_unique<BuddySystem>(memoriaMB);
            break;

        case AlgoritmoMemoria::WorstFit:
            worstFit = std::make_unique<WorstFit>(memoriaKB);
            break;
    }
}

int Simulador::aleatorio(int minimo, int maximo)
{
    std::uniform_int_distribution<int> distribucion(minimo, maximo);
    return distribucion(generador);
}

void Simulador::registrarEvento(const std::string& tipo,
                                const std::string& descripcion)
{
    eventos.push_back({ciclo, tipo, descripcion});
}

void Simulador::generarProceso()
{
    int tamano = aleatorio(32, tamanoMaximo);
    int cuanto = aleatorio(1, cuantoMaximo);

    procesos.emplace_back(siguienteId, tamano, cuanto);

    Proceso* nuevo = &procesos.back();

    pendientes.push_back(nuevo);

    registrarEvento(
        "generacion",
        "Se genero P" + std::to_string(siguienteId) +
        " (" + std::to_string(tamano) + " KB)"
    );

    siguienteId++;
}

bool Simulador::asignarMemoria(Proceso& proceso)
{
    switch (algoritmo) {
        case AlgoritmoMemoria::FirstFit:
            return firstFit->asignar(proceso);

        case AlgoritmoMemoria::BuddySystem:
            return buddy->asignarProceso(proceso);

        case AlgoritmoMemoria::WorstFit:
            return worstFit->asignar(proceso);
    }

    return false;
}

void Simulador::liberarMemoria(int idProceso)
{
    switch (algoritmo) {
        case AlgoritmoMemoria::FirstFit:
            firstFit->liberar(idProceso);
            break;

        case AlgoritmoMemoria::BuddySystem:
            buddy->liberarProceso(idProceso);
            break;

        case AlgoritmoMemoria::WorstFit:
            worstFit->liberar(idProceso);
            break;
    }
}

void Simulador::ejecutarCiclo()
{
    if (detenido) {
        return;
    }

    ciclo++;

    // Generar un proceso solamente cuando no hay pendientes.
    if (pendientes.empty()) {
        generarProceso();
    }

    // Intentar admitir el primer proceso pendiente.
    if (!pendientes.empty()) {
        Proceso* proceso = pendientes.front();

        if (asignarMemoria(*proceso)) {
            roundRobin.agregarProceso(*proceso);

            registrarEvento(
                "asignacion",
                "P" + std::to_string(proceso->getId()) +
                " ingreso a Round Robin"
            );

            pendientes.pop_front();
            procesosAdmitidos++;
        }
        else {
            registrarEvento(
                "espera",
                "P" + std::to_string(proceso->getId()) +
                " permanece pendiente por falta de espacio"
            );
        }
    }

    // Ejecutar un proceso de Round Robin.
    if (!roundRobin.estaVacia()) {
        ultimoResultado = roundRobin.ejecutarCiclo();
        hayResultado = true;

        const ResultadoCiclo& resultado = ultimoResultado;

        registrarEvento(
            "ejecucion",
            "P" + std::to_string(resultado.idProceso) +
            " ejecuto " + std::to_string(resultado.tiempoConsumido) +
            " unidades. Restante: " +
            std::to_string(resultado.tiempoRestante)
        );

        if (resultado.terminado) {
            liberarMemoria(resultado.idProceso);
            procesosTerminados++;

            registrarEvento(
                "liberacion",
                "P" + std::to_string(resultado.idProceso) +
                " termino y libero su memoria"
            );
        }
    }

    // Sincronizar las copias de procesos de Buddy System.
    if (buddy != nullptr) {
        buddy->actualizarProcesos(procesos);
    }
}

void Simulador::detener()
{
    detenido = true;
}

int Simulador::getCiclo() const
{
    return ciclo;
}

int Simulador::getProcesosGenerados() const
{
    return siguienteId - 1;
}

int Simulador::getProcesosAdmitidos() const
{
    return procesosAdmitidos;
}

int Simulador::getProcesosTerminados() const
{
    return procesosTerminados;
}

int Simulador::getMemoriaMB() const
{
    return memoriaMB;
}

int Simulador::getCuantoSistema() const
{
    return cuantoSistema;
}

int Simulador::getTamanoMaximo() const
{
    return tamanoMaximo;
}

int Simulador::getCuantoMaximo() const
{
    return cuantoMaximo;
}

AlgoritmoMemoria Simulador::getAlgoritmo() const
{
    return algoritmo;
}

bool Simulador::estaDetenido() const
{
    return detenido;
}

bool Simulador::hayProcesosPendientes() const
{
    return !pendientes.empty();
}

const std::list<Proceso>& Simulador::obtenerProcesos() const
{
    return procesos;
}

const std::deque<Proceso*>& Simulador::obtenerPendientes() const
{
    return pendientes;
}

const std::deque<Proceso*>& Simulador::obtenerColaRoundRobin() const
{
    return roundRobin.obtenerCola();
}

const std::vector<Evento>& Simulador::obtenerEventos() const
{
    return eventos;
}

const FirstFit* Simulador::obtenerFirstFit() const
{
    return firstFit.get();
}

const BuddySystem* Simulador::obtenerBuddySystem() const
{
    return buddy.get();
}

const WorstFit* Simulador::obtenerWorstFit() const
{
    return worstFit.get();
}

const ResultadoCiclo& Simulador::obtenerUltimoResultado() const
{
    return ultimoResultado;
}

bool Simulador::hayUltimoResultado() const
{
    return hayResultado;
}

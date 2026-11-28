#include "procesos.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>

// proceso 

Proceso::Proceso()
    : id(ID_HUECO), tam(0), cuanto(0), cuantoInicial(0),
      direccion(-1), tiempoLlegada(0), tiempoInicio(-1), tiempoFin(-1) {}

Proceso::Proceso(int id, int tam, int cuanto, int tiempoLlegada)
    : id(id), tam(tam), cuanto(cuanto), cuantoInicial(cuanto),
      direccion(-1), tiempoLlegada(tiempoLlegada), tiempoInicio(-1), tiempoFin(-1) {}

Proceso Proceso::crearHueco(int tam, int direccion) {
    Proceso h(ID_HUECO, tam, 0);
    h.direccion = direccion;
    return h;
}

int Proceso::getId() const            { return id; }
int Proceso::getTam() const       { return tam; }
int Proceso::getCuanto() const        { return cuanto; }
int Proceso::getCuantoInicial() const { return cuantoInicial; }
int Proceso::getDireccion() const     { return direccion; }
int Proceso::getTiempoLlegada() const { return tiempoLlegada; }
int Proceso::getTiempoInicio() const  { return tiempoInicio; }
int Proceso::getTiempoFin() const     { return tiempoFin; }

void Proceso::setTam(int t)       { tam = t; }
void Proceso::setCuanto(int c)        { cuanto = std::max(0, c); }
void Proceso::setDireccion(int d)     { direccion = d; }
void Proceso::setTiempoInicio(int t)  { tiempoInicio = t; }
void Proceso::setTiempoFin(int t)     { tiempoFin = t; }

bool Proceso::esHueco() const         { return id == ID_HUECO; }
bool Proceso::haTerminado() const     { return !esHueco() && cuanto <= 0; }
bool Proceso::estaEnMemoria() const   { return direccion >= 0; }

int Proceso::ejecutar(int unidades) {
    if (esHueco() || unidades <= 0) return 0;
    int consumido = std::min(unidades, cuanto);
    cuanto -= consumido;
    return consumido;
}

int Proceso::tamBloqueBuddy(int tamMinBloque) const {
    int bloque = std::max(1, tamMinBloque);
    while (bloque < tam) bloque <<= 1;
    return bloque;
}

std::string Proceso::toString() const {
    std::ostringstream ss;
    ss << "[" << id << "," << tam << "," << cuanto << "]";
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Proceso& p) {
    return os << p.toString();
}

// generador_procesos 

GeneradorProcesos::GeneradorProcesos(int tamMaxProceso, int cuantoMaxProceso,
                                     int tamMinProceso, unsigned int semilla)
    : siguienteId(1), tamMin(tamMinProceso), tamMax(tamMaxProceso),
      cuantoMax(cuantoMaxProceso),
      motor(semilla == 0 ? std::random_device{}() : semilla) {
    setLimites(tamMaxProceso, cuantoMaxProceso);
}

void GeneradorProcesos::setLimites(int tamMaxProceso, int cuantoMaxProceso) {
    if (tamMaxProceso < 1 || cuantoMaxProceso < 1)
        throw std::invalid_argument("Los limites del generador deben ser >= 1");
    tamMax = tamMaxProceso;
    cuantoMax = cuantoMaxProceso;
    if (tamMin > tamMax) tamMin = tamMax;
}

Proceso GeneradorProcesos::generar(int tiempoActual) {
    std::uniform_int_distribution<int> distTam(tamMin, tamMax);
    std::uniform_int_distribution<int> distCuanto(1, cuantoMax);
    return Proceso(siguienteId++, distTam(motor), distCuanto(motor), tiempoActual);
}

int GeneradorProcesos::getSiguienteId() const { return siguienteId; }
void GeneradorProcesos::reiniciar() { siguienteId = 1; }

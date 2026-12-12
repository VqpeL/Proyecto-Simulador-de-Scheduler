#ifndef PROCESOS_H
#define PROCESOS_H

#include <iostream>
#include <random>
#include <string>

// tamaños en KB.
// Formato de salida [1,300,10]

class Proceso {
public:
    static const int ID_HUECO = 0;

    Proceso();
    Proceso(int id, int tam, int cuanto, int tiempoLlegada = 0);

    // Fabrica de huecos, util para BuddySystem / FirstFit
    static Proceso crearHueco(int tam, int direccion = -1);

    //.    Getters 
    int getId() const;
    int getTam() const;
    int getCuanto() const;           // cuanto restante
    int getCuantoInicial() const;    // cuanto con el que nacio el proceso
    int getDireccion() const;        // direccion de inicio en memoria si no esta cargado sera -1
    int getTiempoLlegada() const;
    int getTiempoInicio() const;     // primera vez que obtuvo CPU si aun no sera -1
    int getTiempoFin() const;        // cuando termino si aun no -1

    //.   Setters          
    void setTam(int tam);
    void setCuanto(int cuanto);
    void setDireccion(int direccion);
    void setTiempoInicio(int t);
    void setTiempoFin(int t);

    //.   Estado 
    bool esHueco() const;
    bool haTerminado() const;        // cuanto restante <= 0
    bool estaEnMemoria() const;      // direccion >= 0

    // Round Robin:  resta hasta "unidades" de cuanto y regrea lo que realmente
    // consunio (si le quedaba menos que el cuanto del sistema, regresa menos)
    int ejecutar(int unidades);

    // Buddy System: menor potencia de 2 >= tam, nunca menor que a el tamMinBloque
    int tamBloqueBuddy(int tamMinBloque = 32) const;

    //  --- [1,300,10] -----
    std::string toString() const;

    friend std::ostream& operator<<(std::ostream& os, const Proceso& p);

private:
    int id;
    int tam;
    int cuanto;
    int cuantoInicial;
    int direccion;
    int tiempoLlegada;
    int tiempoInicio;
    int tiempoFin;
};

// genera procesos aleatorios con base en los parametros configurables
// Los ides empiezan en 1 porque el 0 esta reservado para huecos
class GeneradorProcesos {
public:
    GeneradorProcesos(int tamMaxProceso, int cuantoMaxProceso,
                      int tamMinProceso = 1, unsigned int semilla = 0);

    void setLimites(int tamMaxProceso, int cuantoMaxProceso);

    // crea un proceso nuevo
    Proceso generar(int tiempoActual = 0);

    int getSiguienteId() const;
    void reiniciar();                // vuelve el contador de ides a 1

private:
    int siguienteId;
    int tamMin;
    int tamMax;
    int cuantoMax;
    std::mt19937 motor;
};

#endif

#ifndef WORSTFIT_H
#define WORSTFIT_H

#include <vector>
#include "procesos.h"

struct BloqueWorstFit {
    int inicio;
    int tamano;
    Proceso* proceso;
};

class WorstFit {
private:
    int memoriaTotal;
    std::vector<BloqueWorstFit> bloques;

    bool contiene(int idProceso) const;

public:
    explicit WorstFit(int tamanoMemoria);

    bool asignar(Proceso& proceso);
    bool liberar(int idProceso);
    int memoriaLibre() const;
    int memoriaOcupada() const;
    int getMemoriaTotal() const;
    const std::vector<BloqueWorstFit>& obtenerBloques() const;
    void mostrarMemoria() const;
};

#endif
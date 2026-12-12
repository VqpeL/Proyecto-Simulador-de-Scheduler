#include "worstfit.h"
#include <iostream>
#include <stdexcept>

// Memorias fijas de 1, 4 u 8 MB.
WorstFit::WorstFit(int tamanoMemoria) : memoriaTotal(tamanoMemoria) {
    if (tamanoMemoria != 1024 && tamanoMemoria != 4096 && tamanoMemoria != 8192) {
        throw std::invalid_argument("La memoria debe ser 1024, 4096 u 8192 KB");
    }
    bloques.push_back({0, memoriaTotal, nullptr});
}

bool WorstFit::contiene(int idProceso) const {
    if (idProceso <= 0) return false;

    for (const BloqueWorstFit& bloque : bloques) {
        if (bloque.proceso != nullptr &&
            bloque.proceso->getId() == idProceso) {
            return true;
        }
    }

    return false;
}

bool WorstFit::asignar(Proceso& proceso) {
    const int requerido = proceso.getTamano();

    if (proceso.getId() <= 0 || requerido <= 0 ||
        requerido > memoriaTotal || contiene(proceso.getId()) ||
        proceso.procesoTerminado()) {
        return false;
    }

    // Worst Fit: buscar el hueco libre MAS GRANDE donde quepa el proceso.
    int indiceElegido = -1;
    int mayorHueco = -1;

    for (std::size_t i = 0; i < bloques.size(); ++i) {
        if (bloques[i].proceso == nullptr &&
            bloques[i].tamano >= requerido) {

            if (bloques[i].tamano > mayorHueco) {
                mayorHueco = bloques[i].tamano;
                indiceElegido = static_cast<int>(i);
            }
        }
    }

    if (indiceElegido == -1) {
        // Puede haber memoria libre, pero no un hueco suficiente.
        return false;
    }

    std::size_t idx = static_cast<std::size_t>(indiceElegido);

    if (bloques[idx].tamano > requerido) {
        const BloqueWorstFit sobrante = {
            bloques[idx].inicio + requerido,
            bloques[idx].tamano - requerido,
            nullptr
        };

        bloques.insert(bloques.begin() + idx + 1, sobrante);
        bloques[idx].tamano = requerido;
    }

    bloques[idx].proceso = &proceso;
    return true;
}

bool WorstFit::liberar(int idProceso) {
    if (idProceso <= 0) return false;

    for (std::size_t i = 0; i < bloques.size(); ++i) {

        if (bloques[i].proceso != nullptr &&
            bloques[i].proceso->getId() == idProceso) {

            bloques[i].proceso = nullptr;

            // Fusionar con el siguiente hueco libre.
            if (i + 1 < bloques.size() &&
                bloques[i + 1].proceso == nullptr) {

                bloques[i].tamano += bloques[i + 1].tamano;
                bloques.erase(bloques.begin() + i + 1);
            }

            // Fusionar con el hueco anterior.
            if (i > 0 && bloques[i - 1].proceso == nullptr) {

                bloques[i - 1].tamano += bloques[i].tamano;
                bloques.erase(bloques.begin() + i);
            }

            return true;
        }
    }

    return false;
}

int WorstFit::memoriaLibre() const {
    int libre = 0;

    for (const BloqueWorstFit& bloque : bloques) {
        if (bloque.proceso == nullptr) {
            libre += bloque.tamano;
        }
    }

    return libre;
}

int WorstFit::memoriaOcupada() const {
    return memoriaTotal - memoriaLibre();
}

int WorstFit::getMemoriaTotal() const {
    return memoriaTotal;
}

const std::vector<BloqueWorstFit>& WorstFit::obtenerBloques() const {
    return bloques;
}

void WorstFit::mostrarMemoria() const {

    for (const BloqueWorstFit& bloque : bloques) {
        std::cout << "[";

        if (bloque.proceso == nullptr) {
            std::cout << "0," << bloque.tamano << ",0]";
        }
        else {
            std::cout << bloque.proceso->getId() << ","
                      << bloque.tamano << ","
                      << bloque.proceso->getcuantoRestante()
                      << "]";
        }
    }
    std::cout << "\n";
}
#pragma once
#include <condition_variable>
#include <mutex>
#include <list>
#include <chrono>
using namespace std;

// Semaforo com fila FIFO e down com tempo limite
class Semaforo {
    struct Espera { condition_variable cv; bool liberado = false; };
    mutex m;
    list<Espera*> fila;
    int valor = 0;
    bool cancelado = false;
public:
    void iniciar(int v) { lock_guard<mutex> l(m); valor = v; cancelado = false; }

    // false = estourou o tempo ou a fase foi interrompida
    bool down(int ms) {
        unique_lock<mutex> l(m);
        if (cancelado) return false;
        if (valor > 0) { valor--; return true; }
        Espera eu;
        fila.push_back(&eu);                       // entra no FIM da fila
        eu.cv.wait_for(l, chrono::milliseconds(ms),
                       [&] { return eu.liberado || cancelado; });
        if (eu.liberado) return true;
        fila.remove(&eu);                          // desistiu: sai da fila
        return false;
    }

    void up() {
        lock_guard<mutex> l(m);
        if (fila.empty()) { valor++; return; }
        Espera* primeiro = fila.front();           // acorda o PRIMEIRO
        fila.pop_front();
        primeiro->liberado = true;
        primeiro->cv.notify_one();
    }

    void cancelar() {
        lock_guard<mutex> l(m);
        cancelado = true;
        for (Espera* e : fila) e->cv.notify_one();
    }
};

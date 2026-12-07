#include "estado.h"
#include <random>
using namespace std;

atomic<int> vida{3};
atomic<int> pontuacao{0};
int faseAtual = 1;

Semaforo sem_mutex;            // = 1
Semaforo sem_empty;            // = N_ESTOQUE
Semaforo sem_full[N_TIPOS];    // = 0, um por tipo de bolo
vector<int> estoque;           // protegido por sem_mutex

atomic<bool> fimFase{false};
atomic<int> consumidoresAtivos{0};

int sortear(int a, int b) {                       // thread-safe
    thread_local mt19937 gen(random_device{}());
    return uniform_int_distribution<int>(a, b)(gen);
}

int tipoDe(const Bolo& b) {
    return b.massa * NR * NC + (b.recheio + 1) * NC + (b.cobertura + 1);
}

string nomeDe(int tipo) {
    int m = tipo / (NR * NC), r = (tipo / NC) % NR, c = tipo % NC;
    string s = "bolo de " + MASSAS[m];
    if (r) s += " + recheio de " + RECHEIOS[r - 1];
    if (c) s += " + cobertura de " + COBERTURAS[c - 1];
    return s;
}

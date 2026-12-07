#pragma once
#include <atomic>
#include <chrono>
#include <string>
#include <vector>
#include "semaforo.h"
using namespace std;

// Tipos e variaveis compartilhadas entre as threads
using Relogio = chrono::steady_clock;

const int N_ESTOQUE = 5;
const vector<string> MASSAS     = {"chocolate", "coco", "morango", "laranja", "cenoura"};
const vector<string> RECHEIOS   = {"brigadeiro", "nutella", "coco", "ninho"};
const vector<string> COBERTURAS = {"confete", "pasta americana", "ganache"};

// tipo de bolo = (massa, recheio, cobertura); recheio/cobertura 0 = sem
const int NR = 5;   // 4 recheios + "sem"
const int NC = 4;   // 3 coberturas + "sem"
const int N_TIPOS = 5 * NR * NC;

extern atomic<int> vida;
extern atomic<int> pontuacao;
extern int faseAtual;

extern Semaforo sem_mutex;            // = 1
extern Semaforo sem_empty;            // = N_ESTOQUE
extern Semaforo sem_full[N_TIPOS];    // = 0, um por tipo de bolo
extern vector<int> estoque;           // protegido por sem_mutex

extern atomic<bool> fimFase;
extern atomic<int> consumidoresAtivos;

struct Bolo { int massa, recheio, cobertura; };   // indices nos vetores globais

struct Item { int categoria, indice; };           // 0=massa 1=recheio 2=cobertura
struct Menu {
    vector<int> massas, recheios, coberturas;     // disponiveis na fase (p/ consumidor)
    vector<Item> itens;                           // embaralhado: numero = posicao + 1
};

struct Dificuldade {
    int duracaoFase, paciencia, intervaloChegada, nroMaxConsumidores;
    int nroMaxMassas, nroMaxRecheios, nroMaxCoberturas;
    int pontosBase, bonusMaximo, tempoTravarProdutor, timeoutMutex;
};

int sortear(int a, int b);
int tipoDe(const Bolo& b);
string nomeDe(int tipo);

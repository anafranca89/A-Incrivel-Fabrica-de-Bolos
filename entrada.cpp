#include "entrada.h"
#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
using namespace std;

// Uma unica thread le o teclado; assim o produtor nunca fica preso no cin.
mutex mtxEntrada;
condition_variable cvEntrada;
queue<string> linhas;
atomic<bool> entradaFechada{false};

void lerTeclado() {
    string s;
    while (getline(cin, s)) {
        lock_guard<mutex> l(mtxEntrada);
        linhas.push(s);
        cvEntrada.notify_one();
    }
    entradaFechada = true;
}

bool proximaLinha(string& s, int ms) {
    unique_lock<mutex> l(mtxEntrada);
    if (!cvEntrada.wait_for(l, chrono::milliseconds(ms), [] { return !linhas.empty(); }))
        return false;
    s = linhas.front();
    linhas.pop();
    return true;
}

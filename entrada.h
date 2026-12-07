#pragma once
#include <atomic>
#include <string>
using namespace std;

extern atomic<bool> entradaFechada;

void lerTeclado();                       // roda em uma thread propria
bool proximaLinha(string& s, int ms);    // false se nada chegou em ms

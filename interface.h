#pragma once
#include "estado.h"
using namespace std;

// Tudo que escreve no terminal (protegido por um mutex interno)
void imprimir(const string& s);
int alturaTerminal();
void mostrarMenu(const Menu& menu, int maxClientes);
void desenharPainel();
void limparMensagens();
void copiarEstoque();       // chamar SEGURANDO sem_mutex
void adicionarCliente(int id, const string& pedido, Relogio::time_point limite);
void removerCliente(int id);

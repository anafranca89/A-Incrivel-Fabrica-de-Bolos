#include "estado.h"
#include "entrada.h"
#include "fase.h"
#include "interface.h"
#include <cstdlib>
#include <iostream>
#include <thread>
using namespace std;

// "interface" do jogo
void interface() {
    thread(lerTeclado).detach();
    cout << "\033[?1049h" << flush;                 // tela propria do jogo
    while (vida > 0 && !entradaFechada) {
        fase();
        if (vida > 0 && !entradaFechada) {
            imprimir("\nFase " + to_string(faseAtual) + " concluida!");
            faseAtual++;
            this_thread::sleep_for(chrono::seconds(3));
        }
    }
    cout << "\033[r\033[?1049l";                   // volta ao terminal normal
    imprimir("\nFIM DE JOGO. Pontuacao: " + to_string(pontuacao) +
             " | Fase: " + to_string(faseAtual));
}



int main() {
#ifdef _WIN32
    system("");        // ativa os codigos ANSI no console do Windows usados para a tela do menu não "mexer"
#endif
    interface();
}

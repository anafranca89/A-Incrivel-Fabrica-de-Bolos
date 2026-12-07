#include "produtor.h"
#include "entrada.h"
#include "interface.h"
#include <algorithm>
#include <sstream>
using namespace std;

/*Produz um bolo de um determinado tipo e tenta colocar no estoque. 
Verifica se o estoque está cheio.

condicao pra produzir X: empty > 0
down empty
up full[X]

*/

// converte "2 4" em um Bolo; false se a receita for invalida
static bool lerReceita(istringstream& in, const Menu& menu, Bolo& b) {
    b = {-1, -1, -1};
    int n;
    while (in >> n) {
        if (n < 1 || n > (int)menu.itens.size()) return false;
        const Item& it = menu.itens[n - 1];
        int& campo = it.categoria == 0 ? b.massa : it.categoria == 1 ? b.recheio : b.cobertura;
        if (campo != -1) return false;                      // categoria repetida
        campo = it.indice;
    }
    return in.eof() && b.massa != -1;
}

void produtor(Menu menu, Dificuldade d) {
    string linha;
    while (!fimFase) {
        if (!proximaLinha(linha, 100)) continue;
        limparMensagens();     // a cada entrada so fica o resultado atual

        istringstream in(linha);
        in >> ws;
        bool descartar = in.peek() == 'x';
        if (descartar) in.get();

        Bolo b;
        if (!lerReceita(in, menu, b)) { imprimir("Receita invalida."); continue; }
        int tipo = tipoDe(b);

        if (descartar) {
            if (!sem_full[tipo].down(0)) { imprimir("Nao ha esse bolo sobrando."); continue; }
            if (!sem_mutex.down(d.timeoutMutex)) { sem_full[tipo].up(); continue; }
            estoque.erase(find(estoque.begin(), estoque.end(), tipo));
            copiarEstoque();
            sem_mutex.up();
            sem_empty.up();
            imprimir("Descartado: " + nomeDe(tipo));
            desenharPainel();
            continue;
        }

        if (!sem_empty.down(d.tempoTravarProdutor)) {       // down(empty)
            if (!fimFase) imprimir("Estoque cheio! Voce perdeu esse bolo.");
            continue;
        }
        if (!sem_mutex.down(d.timeoutMutex)) { sem_empty.up(); continue; }
        estoque.push_back(tipo);
        copiarEstoque();
        imprimir("Guardado: " + nomeDe(tipo));
        sem_mutex.up();
        sem_full[tipo].up();                                // up(full[X])
        desenharPainel();      // mostra o estoque na hora
    }
}

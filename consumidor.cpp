#include "consumidor.h"
#include "interface.h"
#include <algorithm>
using namespace std;

void consumidor(int id, Bolo pedido, Dificuldade d) {
    int tipo = tipoDe(pedido);
    string eu = "Cliente " + to_string(id);

    auto chegada = Relogio::now();
    adicionarCliente(id, nomeDe(tipo), chegada + chrono::milliseconds(d.paciencia));
    bool pegou = sem_full[tipo].down(d.paciencia);          // down(full[X])
    if (pegou && !sem_mutex.down(d.timeoutMutex)) {         // down(mutex)
        sem_full[tipo].up();                                // devolve a reserva
        pegou = false;
    }

    if (pegou) {
        auto it = find(estoque.begin(), estoque.end(), tipo);
        estoque.erase(it);
        copiarEstoque();
        sem_mutex.up();
        sem_empty.up();

        int esperou = chrono::duration_cast<chrono::milliseconds>(Relogio::now() - chegada).count();
        int pontos = d.pontosBase + d.bonusMaximo * max(0, d.paciencia - esperou) / d.paciencia;
        pontuacao += pontos;
        imprimir("[OK] " + eu + " comprou! +" + to_string(pontos) +
                 " (total " + to_string(pontuacao) + ")");
    } else if (!fimFase) {
        int restam = --vida;
        if (restam >= 0)
            imprimir("[X] " + eu + " foi embora. Vidas: " + to_string(restam));
        if (restam <= 0) {                                  // fim imediato
            fimFase = true;
            sem_mutex.cancelar();
            sem_empty.cancelar();
            for (auto& s : sem_full) s.cancelar();
        }
    }
    removerCliente(id);
    consumidoresAtivos--;
}

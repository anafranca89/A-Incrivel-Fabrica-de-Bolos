#include "fase.h"
#include "consumidor.h"
#include "entrada.h"
#include "menu.h"
#include "produtor.h"
#include "tela.h"
#include <thread>
#include <vector>
using namespace std;

Dificuldade gerarDificuldade(int fase) {
    Dificuldade d;
    d.duracaoFase         = 60000;                          // ms
    d.paciencia           = max(10000, 27000 - 3000 * fase);
    d.intervaloChegada    = max(3000, 9000 - 1000 * fase);
    d.nroMaxConsumidores  = min(6, 1 + fase);               // simultaneos
    d.nroMaxMassas        = min(5, 1 + fase);
    d.nroMaxRecheios      = min(4, fase);
    d.nroMaxCoberturas    = min(3, fase - 1);
    d.pontosBase          = 100 * fase;
    d.bonusMaximo         = 50 * fase;
    d.tempoTravarProdutor = 5000;
    d.timeoutMutex        = 1000;
    return d;
}



vector<int> escolher(int total, int qtd) {
    vector<int> v;
    for (int i = 0; i < total; i++) v.push_back(i);
    for (int i = total - 1; i > 0; i--) swap(v[i], v[sortear(0, i)]);
    v.resize(qtd);
    return v;
}

Menu gerarMenu(int nroMassa, int nroRecheio, int nroCober) {
    Menu menu;
    menu.massas     = escolher(MASSAS.size(), nroMassa);
    menu.recheios   = escolher(RECHEIOS.size(), nroRecheio);
    menu.coberturas = escolher(COBERTURAS.size(), nroCober);
    for (int i : menu.massas)     menu.itens.push_back({0, i});
    for (int i : menu.recheios)   menu.itens.push_back({1, i});
    for (int i : menu.coberturas) menu.itens.push_back({2, i});
    for (int i = menu.itens.size() - 1; i > 0; i--)
        swap(menu.itens[i], menu.itens[sortear(0, i)]);
    return menu;
}

void fase() {
    Dificuldade d = gerarDificuldade(faseAtual);
    Menu menu = gerarMenu(d.nroMaxMassas, d.nroMaxRecheios, d.nroMaxCoberturas);

    // reinicializa estoque e semaforos
    estoque.clear();
    copiarEstoque();
    sem_mutex.iniciar(1);
    sem_empty.iniciar(N_ESTOQUE);
    for (auto& s : sem_full) s.iniciar(0);
    fimFase = false;

    // so comeca a fase quando a janela comportar o menu + painel
    /*Isso ajuda a jogabilidade, pro jogador conseguir ler o menu durante o jogo*/
    int precisa = (menu.itens.size() + 1) / 2 + d.nroMaxConsumidores + N_ESTOQUE + 10;
    string enter;
    while (alturaTerminal() < precisa && !entradaFechada) {
        imprimir("Janela pequena: " + to_string(alturaTerminal()) + " linhas, preciso de " +
                 to_string(precisa) + ". Aumente a janela (ou diminua a fonte) e aperte Enter.");
        while (!proximaLinha(enter, 100) && !entradaFechada) {}
    }

    mostrarMenu(menu, d.nroMaxConsumidores);

    thread tProdutor(produtor, menu, d);
    vector<thread> consumidores;

    auto fim = Relogio::now() + chrono::milliseconds(d.duracaoFase);
    auto proximaChegada = Relogio::now();
    int id = 1;

    // depois do tempo da fase nao chega mais ninguem, mas o painel segue atualizando
    while (!fimFase && !entradaFechada && (Relogio::now() < fim || consumidoresAtivos > 0)) {
        if (Relogio::now() < fim && Relogio::now() >= proximaChegada && consumidoresAtivos < d.nroMaxConsumidores) {
            Bolo p = {menu.massas[sortear(0, menu.massas.size() - 1)], -1, -1};
            if (!menu.recheios.empty() && sortear(0, 1))
                p.recheio = menu.recheios[sortear(0, menu.recheios.size() - 1)];
            if (!menu.coberturas.empty() && sortear(0, 1))
                p.cobertura = menu.coberturas[sortear(0, menu.coberturas.size() - 1)];

            consumidoresAtivos++;
            consumidores.emplace_back(consumidor, id++, p, d);
            proximaChegada = Relogio::now() + chrono::milliseconds(d.intervaloChegada);
        }
        desenharPainel();
        this_thread::sleep_for(chrono::milliseconds(200));
    }

    for (auto& t : consumidores) t.join();
    fimFase = true;
    tProdutor.join();
    desenharPainel();          // estado final (vidas e pontos)
}

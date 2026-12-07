#include <iostream>
#include <vector>
#include <thread>
#include <random>

using namespace std;


// ===================== GLOBAIS =====================
const int N_ESTOQUE = 5; //maximo de bolos no estoque
const vector<string> MASSAS     = vector<string> MASSAS = {"chocolate", "coco", "morango", "laranja", "cenoura"};
const vector<string> RECHEIOS   = {"brigadeiro", "nutella", "coco", "ninho"};
const vector<string> COBERTURAS = {"confete", "pasta americana", "ganache"};


mutex mtxTela;
void imprimir(const string& s) { lock_guard<mutex> l(mtxTela); cout << s << endl; } //impressão na tela é uma thread


//======================================================




struct Dificuldade {
    int duracaoFase, paciencia, intervaloChegada, nroMaxConsumidores;
    int nroMaxMassas, nroMaxRecheios, nroMaxCoberturas;
    int pontosBase, bonusMaximo, tempoTravarProdutor, timeoutMutex;
};


// ===================== DIFICULDADE E MENU =====================
Dificuldade gerarDificuldade(int fase) {
    Dificuldade d;
    d.duracaoFase         = 60000;                          // ms
    d.paciencia           = max(10000, 27000 - 3000 * fase); // paciencia dos consumidores 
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

struct Bolo {
     int massa, recheio, cobertura; 
    };  
 
struct Item {
     int categoria, indice; // 0=massa 1=recheio 2=cobertura
 };           
struct  struct Menu {
    vector<int> massas, recheios, coberturas;     // disponiveis na fase (p/ consumidor)
    vector<Item> itens;                           // embaralhado: numero = posicao + 1
};



int sortear(int a, int b) {                       // thread-safe
    thread_local mt19937 gen(random_device{}());   // gera uma semente independente para cada thread
    return uniform_int_distribution<int>(a, b)(gen); // pseudoaletório, no intervalo de A a B
}

vector vetor<int> escolher(int total, int qtd) {
    vector<int> v;
    for (int i = 0; i < total; i++) v.push_back(i);
    for (int i = total - 1; i > 0; i--) swap(v[i], v[sortear(0, i)]);
    v.resize(qtd);
    return v;
}



/*Decide a qtd de massas/recheio/coberturas que estarao disponiveis na fase. 
Aleatoriamente escolhe os tipos a serem mostrados ao jogador
*/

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


void mostrarMenu(const Menu& menu) {
    string s = "\n------- MENU -------\n";
    for (size_t i = 0; i < menu.itens.size(); i++) {
        const Item& it = menu.itens[i];
        s += to_string(i + 1) + ") ";
        if (it.categoria == 0)      s += "massa de " + MASSAS[it.indice];
        else if (it.categoria == 1) s += "recheio de " + RECHEIOS[it.indice];
        else                        s += "cobertura de " + COBERTURAS[it.indice];
        s += "\n";
    }
    s += "Produzir: digite 1 a 3 numeros (massa obrigatoria). Ex: 2 4\n";
    s += "Jogar fora do estoque: x + numeros. Ex: x 2 4";
    imprimir(s);
}


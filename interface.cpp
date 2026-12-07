#include "interface.h"
#include <algorithm>
#include <iostream>
#include <map>
#include <mutex>
using namespace std;

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef interface
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

static mutex mtxTela;
void imprimir(const string& s) { lock_guard<mutex> l(mtxTela); cout << s << endl; }

struct Cliente { string pedido; Relogio::time_point limite; };
static map<int, Cliente> naLoja;      // protegido por mtxTela; ordenado por chegada
static int linhaPainel = 1;           // linha da tela onde o painel comeca
static int vagasPainel = 0;           // = maximo de clientes simultaneos da fase
static int linhaMensagens = 1;        // primeira linha abaixo do painel
static vector<int> estoqueTela;       // copia do estoque p/ desenhar; protegida por mtxTela

// chamar SEGURANDO sem_mutex, logo depois de alterar o estoque
void copiarEstoque() { lock_guard<mutex> l(mtxTela); estoqueTela = estoque; }

// altura da janela do terminal (1000 se nao der para medir)
int alturaTerminal() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO i;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &i))
        return i.srWindow.Bottom - i.srWindow.Top + 1;
#else
    winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_row > 0) return w.ws_row;
#endif
    return 1000;
}

void desenharPainel() {
    lock_guard<mutex> l(mtxTela);
    if (alturaTerminal() < linhaMensagens + 2) return;   // nao cabe: nao desenha
    cout << "\0337";           // salva o cursor (onde o jogador digita)
    int linha = linhaPainel;
    auto escrever = [&](const string& s) {
        cout << "\033[" << linha++ << ";1H\033[2K" << s;
    };
    escrever("CLIENTES ESPERANDO | Vidas: " + to_string(max(0, vida.load())) +
             " | Pontos: " + to_string(pontuacao.load()));
    auto it = naLoja.begin();
    for (int i = 0; i < vagasPainel; i++) {
        if (it == naLoja.end()) { escrever("  -"); continue; }
        auto ms = chrono::duration_cast<chrono::milliseconds>(it->second.limite - Relogio::now()).count();
        escrever("  Cliente " + to_string(it->first) + " [" +
                 to_string(max<long long>(0, (ms + 999) / 1000)) + "s] " + it->second.pedido);
        ++it;
    }
    escrever("ESTOQUE (" + to_string(estoqueTela.size()) + "/" + to_string(N_ESTOQUE) + ")");
    for (int i = 0; i < N_ESTOQUE; i++)
        escrever(i < (int)estoqueTela.size() ? "  - " + nomeDe(estoqueTela[i]) : "  -");
    escrever("----------------------------------------");
    cout << "\0338" << flush;  // volta o cursor
}

// apaga tudo abaixo do painel e poe o cursor la
void limparMensagens() {
    lock_guard<mutex> l(mtxTela);
    cout << "\033[" << linhaMensagens << ";1H\033[J" << flush;
}

void adicionarCliente(int id, const string& pedido, Relogio::time_point limite) {
    lock_guard<mutex> l(mtxTela);
    naLoja[id] = {pedido, limite};
}

void removerCliente(int id) {
    lock_guard<mutex> l(mtxTela);
    naLoja.erase(id);
}

void mostrarMenu(const Menu& menu, int maxClientes) {
    string s = "===== FASE " + to_string(faseAtual) + " | MENU =====\n";
    for (size_t i = 0; i < menu.itens.size(); i++) {
        const Item& it = menu.itens[i];
        string item = to_string(i + 1) + ") ";
        if (it.categoria == 0)      item += "massa de " + MASSAS[it.indice];
        else if (it.categoria == 1) item += "recheio de " + RECHEIOS[it.indice];
        else                        item += "cobertura de " + COBERTURAS[it.indice];
        if (i % 2 == 0 && i + 1 < menu.itens.size()) {
            item.resize(36, ' ');                   // coluna da esquerda
            s += item;
        } else {
            s += item + "\n";
        }
    }
    s += "Produzir: digite 1 a 3 numeros (massa obrigatoria). Ex: 2 4\n";
    s += "Jogar fora do estoque: x + numeros. Ex: x 2 4";
    s += "\n----------------------------------------";

    // limpa a tela; menu e painel ficam no topo e so o resto rola
    int linhasMenu = count(s.begin(), s.end(), '\n') + 1;
    {
        lock_guard<mutex> l(mtxTela);
        linhaPainel = linhasMenu + 1;
        vagasPainel = maxClientes;
        int inicioRolagem = linhaPainel + vagasPainel + N_ESTOQUE + 3;   // 2 titulos + separador
        linhaMensagens = inicioRolagem;
        cout << "\033[r\033[2J\033[H" << s
             << "\033[" << inicioRolagem << "r"
             << "\033[" << inicioRolagem << ";1H" << flush;
    }
    desenharPainel();
}

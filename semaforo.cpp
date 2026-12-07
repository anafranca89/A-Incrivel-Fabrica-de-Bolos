
#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <string>
using namespace std;



namespace configuracao {
constexpr int CAPACIDADE_ESTOQUE = 9;        // nroMaxEstoque (fixo): "_ _ _ _ _ _ _ _ _"
constexpr int DURACAO_FASE_PADRAO_S = 45;    // duracaoFase (fixa), em segundos
constexpr int VIDAS_INICIAIS = 3;
constexpr int BONUS_FIM_DE_FASE = 50;        // multiplicado pelo número da fase
constexpr int PERIODO_TELA_MS = 100;         // intervalo entre quadros
// O jogador escolhe itens por teclas 1..9, então cabem no máximo 9 itens no cardápio da fase.
constexpr int MAX_MASSAS_NO_MENU = 4;
constexpr int MAX_RECHEIOS_NO_MENU = 3;
constexpr int MAX_COBERTURAS_NO_MENU = 2;    // 4 + 3 + 2 = 9
}  // namespace configuracao

// SEMÁFORO TEMPORIZADO
//   * baixar() (down) tem TEMPO LIMITE;
//   * baixar() coloca a thread no FIM de uma fila e subir() (up) acorda a PRIMEIRA (FIFO).
// Como cada tipo de bolo tem seu semáforo, existe uma fila para cada tipo de bolo.
// =====================================================================

class Semaphore {
    mutex m_;
    condition_variable cv_;
    int count_;
    int initial_;
    uint64_t next_ticket_ = 0;
    deque<uint64_t> fila_;   // threads bloqueadas, em ordem de chegada
    bool aborted_ = false;

public:
    explicit Semaphore(int initial = 0) : count_(initial), initial_(initial) {}

    // Retorna true se conseguiu decrementar; false se estourou o tempo (ou abort).
    bool down(milliseconds timeout) {
        unique_lock<mutex> lk(m_);
        uint64_t me = next_ticket_++;
        fila_.push_back(me);                       // entra no fim da fila
        bool ok = cv_.wait_for(lk, timeout, [&] {
            return aborted_ || (count_ > 0 && fila_.front() == me);  // so o 1o da fila passa
        });
        if (ok && !aborted_) {
            fila_.pop_front();
            --count_;
            cv_.notify_all();                      // o proximo da fila pode ter vaga tambem
            return true;
        }
        fila_.erase(find(fila_.begin(), fila_.end(), me));  // desistiu / abortou
        cv_.notify_all();
        return false;
    }

    void up() {
        lock_guard<mutex> lk(m_);
        ++count_;
        cv_.notify_all();                          // acorda; so o primeiro da fila segue
    }

    int value() {
        lock_guard<mutex> lk(m_);
        return count_;
    }

    void abort() {                                 // usado no fim de jogo/fase
        lock_guard<mutex> lk(m_);
        aborted_ = true;
        cv_.notify_all();
    }

    void reset() {                                 // so chamar sem threads esperando
        lock_guard<mutex> lk(m_);
        aborted_ = false;
        count_ = initial_;
        fila_.clear();
    }
};
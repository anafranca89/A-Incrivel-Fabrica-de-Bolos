# A Incrível Fábrica de Bolos

Jogo de terminal em C++ feito para a disciplina SSC0140 – Sistemas Operacionais I (ICMC – USP). Ele usa threads e semáforos para modelar o problema do produtor-consumidor.

## Sobre o jogo

Você é o padeiro de uma fábrica de bolos. Os clientes chegam com pedidos e cada um tem um tempo limitado para ser atendido. O bolo que você monta vai para um estoque de 5 posições, de onde os clientes o retiram.

## Threads e semáforos

- Jogador: thread produtora, monta os bolos e coloca no estoque.
- Clientes: uma thread consumidora por cliente.
- Entrada: thread que lê o teclado e coloca as linhas numa fila.
- Principal: controla a duração da fase, cria os clientes e atualiza o painel na tela.

Semáforos usados: `mutex` para o acesso ao estoque, `empty` para as vagas livres e `full[tipo]` para a quantidade de bolos de cada tipo.

## Como compilar e rodar

Baixe o ZIP com os arquivos da branch `main`, abra o terminal na pasta e use o Makefile:

```bash
make all
make run
```

## Como jogar

1. Veja o menu da fase, com massas, recheios e coberturas numerados.
2. Digite os números correspondentes aos ingredientes do pedido do cliente.
3. Se nenhum cliente tiver esse pedido, o bolo entra para o estoque.

Regras:

- Quanto mais rápido os clientes são atendidos, melhor a pontuação.
- Se um cliente não for atendido, você perde 1 das 3 vidas iniciais. Com 0 vidas, o jogo acaba.
- Se o estoque estiver cheio por 5 segundos, o bolo é perdido.
- Cada fase tem um tempo mínimo para ser completada. Quanto maior a fase, mais rápido os clientes chegam, mais opções o menu oferece e maior a pontuação.

## Autoras

- Ana Julia Lopez Franqueira de França
- Clara Santos de Melo
- Maria Fernanda Maia de Souza Pinto

Professora: Kalinka Regina Lucas Jaquie Castelo Branco

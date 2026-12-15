/*
Jogo 2048
Noções gerais e ideia base
É um tabuleiro 4x4, começa com um número 2 ou 4(90% chance de ser 2 e 10% de ser 4) num posição aleatória neste tabuleiro.
Pode mover-se em qualquer direção, seja cima, baixo, esquerda ou direita até chegar ao limite do tabuleiro onde fica 'encostada',
sempre que aplicamos uma jogada e há movimento aparece sempre um novo número numa posição aleatória desocupada.
O objetivo principal do jogo é fazer a soma de números iguais que se encontram em celúlas vizinhas, de modo a juntar essas posições,
criar um número maior e 'sobreviver' à medida que as jogadas são aplicadas e novos números são gerados.
O jogo manterá um 'score' que será a memória/replica de todas as jogadas anteriores que o jogador foi capaz de adicionar

Esta parte teve a extensa ajuda deste video referencia no Youtube
https://www.youtube.com/watch?v=tGWhk47ZIm4
/
//Queremos desenhar um tabuleiro, que será definido por 4 linhas e 4 colunas
//De modo a conseguirmos ter movimentos, vamos definir direções para as linhas, o mesmo se aplica às colunas, mas com diferentes valores.
De modo a mexer para cima baixo esquerda direita atribuimos 0s -1s e e1s. Enquanto que a Linha mexe da esquerda e direita ou vice-versa,
a coluna nao tem o mesmo comportamento, uma vez que se mexe de cima para baxio ou vice-versa, isto é a nossa interface grafica, agora ao clicar no teclado, só temos de definir a direção consoante estes parametros.
*/
#include <iostream>
#include <ctime>
#include <cstdlib>
using namespace std;
int Tabuleiro[4][4];
int DirecaoLinhas[] = { 1, 0, -1, 0 };
int DirecaoColunas[] = { 0, 1, 0, -1 };
pair<int, int> GerarPosicaoDesocupada() {
    int ocupado = 1, linha, coluna; //Posição ocupada significa que é 1, percorre linha e coluna
    while (ocupado) {
        linha = rand() % 4; //função random para gerar posição ocupada
        coluna = rand() % 4;
        if (Tabuleiro[linha][coluna] == 0)
            ocupado = 0;
    }
    return make_pair(linha, coluna);
}
void NovoJogo() {
    for (int i = 0;i < 4;i++) {
        for (int j = 0;j < 4;j++) {
            Tabuleiro[i][j] = 0;
            pair<int, int> Posicao = GerarPosicaoDesocupada();
            Tabuleiro[Posicao.first][Posicao.second] = 2;
        }
    }
}
void DesenharTabuleiro() {
    for (int i = 0;i < 4;i++) {
        for (int j = 0;j < 4;j++)
            if (Tabuleiro[i][j] == 0)
                cout << " ";
            else
                cout << Tabuleiro[i][j];
        cout << "\n";
    }
}
bool ConsegueMover(int Linha, int Coluna, int ProximaLinha, int ProximaColuna) {
    if (ProximaLinha < 0 || ProximaColuna < 0 || ProximaLinha >= 4 || ProximaColuna >= 0 || Tabuleiro[Linha][Coluna] != Tabuleiro[ProximaLinha][ProximaColuna] && Tabuleiro[ProximaLinha][ProximaColuna] != 0) {
        return false;
    }
    return true;
}
void AplicarJogada(int Direcao) {
    int TabuleiroCopia[4][4];

    int iniciolinha = 0;, iniciocoluna = 0; passolinha = 1; passocoluna = 1;
    if (direcao = 0) {
        iniciolinha = 3;
        passocoluna = -1;
    }
    if (direcao == 1) {
        iniciocoluna = 3;
        passocoluna = -1;
    }
    for (int i = iniciolinha;i < 4; i += passolinha) {
        for (int j = iniciocoluna;j < 4; j += passocoluna)
            int ProximoI = i + DirecaoLinhas[Direcao];
        int ProximoJ = j + DirecaoColunas[Direcao];
        if (ConsegueMover(i, j, ProximoI, ProximoJ)) {
            Tabuleiro[ProximaLinha][ProximaColuna] += Tabuleiro[i][j];
            Tabuleiro[i][j] = 0;
            JogadaPossivel = 1;

        }
    }


    int main() {

        srand(time(0)); //função tempo a ser declarada ao inicio do main
        //acesso ao ASCII para mapear as teclas à memoria 
        char ComandoDirecao[128]; //letras são de 0 a 128 algures, na verdade W é o 119
        ComandoDirecao['s'] = 0;
        ComandoDirecao['d'] = 1;
        ComandoDirecao['w'] = 2;
        ComandoDirecao['a'] = 3;

        while (true) {
            DesenharTabuleiro();
            char Comando;
            cin >> Comando;
            if (Comando == 'n') { NovoJogo; }
            else if (Comando == 'q') { break; }
            else {
                int Direcao = ComandoDirecao[Comando];
                cout << Direcao << "\n";
                AplicarJogada(Direcao);
            }
        }
        return 0;
    }
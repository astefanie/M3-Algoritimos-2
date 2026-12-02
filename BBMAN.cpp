#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <windows.h>
#include <conio.h>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace chrono;

const int CICLO_JOGO = 33;
const int INTERVALO_PASSO = 150;
const int PAVIO_BOMBA = 3000;
const int DURACAO_CHAMA = 500;
const int TEMPO_RODADA = 120000;

const int LIMITE_BOMBAS = 3;
const int ALCANCE_BOMBA = 2;
const int MAX_RODADS = 3;
const int VITORIAS_PARTIDA = 2;

const int CAPACIDADE_INICIAL = 2;

struct mapa {
    int linha;
    int colunas;
    string titulo;

    char** celulas;
    
    int linhaInicial1;
    int colunaInical1;
    int linhaInicial2;
    int colunaInicial2;

};

struct jogador{
    string nome;
    int linha;
    int coluna;
    bool vivo;

    int vitorias;
    int bombasAtivas;

    long long proximoPasso;
};

struct bomba{
    int linha;
    int coluna;
    int dano;
    int alcance;

    long long instanteColocacao;
    bool explodida;
};

struct chama{
    int linha;
    int coluna;

    long long instanteFim;
};

struct partida{
    mapa mapaOriginal;
    mapa mapa;

    jogador jogadores[2];

    bomba* bombas;
    int qntBombas;
    int capacidadeBombas;

    chama* chamas;
    int qntChamas;
    int capacidadeChamas;

    int numeroMapa;
    int rodada;

    bool pausada;

    long long tempoJogo;
    long long inicioRodada;

    steady_clock::time_point ultimoInstante;
};

struct registro{
    string nome1;
    string nome2;

    int mapa;

    int vitorias1;
    int vitorias2;
    int segundos;
};


void limparTela(){
    system("cls");
}

void menu()

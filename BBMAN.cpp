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
    int linhas;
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


template <typename T>
void crescerVetor(T*& vetor, int quantidade, int& capacidade) { //função para aumentar o vetor
    int novaCapacidade = capacidade * 2;
    T* novoVetor = new T[novaCapacidade];

    for(int i = 0; i < quantidade; i++){
        novoVetor[i] = vetor[i];
    }
    delete[] vetor;

    vetor = novoVetor
    capacidade = novaCapacidade;
}

template <typename T>
void adicionarElemento(T*& vetor, int& quantidade, int& capacidade, T elemento){ //verifica se tem espaço no vetor
    if (quantidade == capacidade){
        crecerVetor(vetor, quantidade, capacidade);
    }
    vetor[quantidade] = elemento;
    quantidade++;
}

template <typename T>
void removerFuncao(T* vetor, int& quantidade, int posicao){ //remover elemento
    if (posicao < 0 or posicao >= quantidade) {
        return;
    }
    for(int i = posicao; i < quantidade - 1; i++){
        vetor[i] = vetor[i + 1];]
    }
    quantidade--;
}

void alocarMapa(mapa& mapa, int linhas, int colunas){ //para poder usar mapas com qualquer dimensão
    mapa.linhas = linhas;
    mapa.colunas = colunas;
    mapa.celulas = new char*[linhas];

    for(int i = 0; i < linhas; i++){
        mapa.celulas[i] = new char[colunas];
    }
}

void liberarMapa(mapa& mapa){ //liberar mapa
    if (mapa.celulas != nullptr){
        for (int i = 0; i < mapa.linhas; i++){
            delete[] mapa.celulas[i];
        }
        delete[] mapa.celulas;
        mapa.celulas = nullptr;
    }
    mapa.linhas = 0;
    mapa.colunas = 0;
}

void copiarMapa (const mapa& original, mapa& destino){ //literal função que copia o mapa, a cada rodada nova o mapa reseta
    liberarMapa(destino);                                   
    alocarMapa(destino, original.linhas, original.colunas);

    destino.titulo = original.titulo;

    destino.linhaInicial1 = original.linhaInicial1;
    destino.colunaInicial1 = original.colunaInicial1;
    destino.linhaInicial2 = original.linhaInicial2;
    destino.colunaInicial2 = original.colunaInicial2;

    for(int i = 0; i < original.linhas; i++){
        for(int j = 0; j < original.colunas; j++){
            destino.celulas[i][j] = original.celulas[i][j];
        }
    }    
}

char traduzirCelula(char valor){ //feita para traduzir simbulos utilizando sobrecarga de funções
    switch (valor){
        case '#': return '#';
        case '+': return '+';
        case '.': return '.';
        case '1': return '1';
        case '2': return '2';
        default: return '?';
    }
}

char traduzirCelula(int valor){
    switch (valor){
        case 0: return '.';
        case 1: return '#';
        case 2: return '+';
        case 3: return '1';
        case 4: return '2';
        default: return '?';
    }
}

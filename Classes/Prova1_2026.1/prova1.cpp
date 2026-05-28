#include <iostream>
#include <cstdlib>

class Nodo {
public:
    int info;
    Nodo *prox;
};

class Nodo2 {
public:
    int info, cont;
    Nodo2 *ant, *prox;
};

class ListaSimples {
public:
    Nodo *inicio;
    ListaSimples();
    void append(int info);
    void imprime();
}; 

class ListaDupla {
public:
    Nodo2 *inicio;
    ListaDupla();
    void imprime();
};

ListaSimples::ListaSimples() {
    inicio = nullptr;
}

void ListaSimples::append(int info) {
    Nodo *novo = new Nodo;
    if (novo == nullptr) std::exit(1);
    (*novo).info = info;
    (*novo).prox = nullptr;

    if (inicio == nullptr) {
        inicio = novo;
        return;
    }

    Nodo *aux = inicio;
    while ((*aux).prox != nullptr) {
        aux = (*aux).prox;
    }
    (*aux).prox = novo;
}

void ListaSimples::imprime() {
    Nodo *aux = inicio;
    while (aux != nullptr) {
        std::cout << (*aux).info << " -> ";
        aux = (*aux).prox;
    }
    std::cout << "NULL\n";
}

ListaDupla::ListaDupla() {
    inicio = nullptr;
}

void ListaDupla::imprime() {
    Nodo2 *aux = inicio;
    while (aux != nullptr) {
        std::cout << "[" << (*aux).info << " | cont: " << (*aux).cont << "] <==> ";
        aux = (*aux).prox;
    }
    std::cout << "NULL\n";
}

Nodo2* compactarLista(Nodo *inicioSimples) {
    if (inicioSimples == nullptr) return nullptr;

    Nodo2 *inicioDupla = nullptr;
    Nodo2 *fimDupla = nullptr;
    Nodo *atual = inicioSimples;

    while (atual != nullptr) {
        int valorAtual = (*atual).info;
        int contador = 0;

        while (atual != nullptr && (*atual).info == valorAtual) {
            contador++;
            atual = (*atual).prox;
        }

        Nodo2 *novoNodo = new Nodo2();
        if (novoNodo == nullptr) std::exit(1);

        (*novoNodo).info = valorAtual;
        (*novoNodo).cont = contador;
        (*novoNodo).prox = nullptr;
        (*novoNodo).ant = nullptr;

        if (inicioDupla == nullptr) {
            inicioDupla = novoNodo;
            fimDupla = novoNodo;
        } else {
            (*fimDupla).prox = novoNodo;
            (*novoNodo).ant = fimDupla;
            fimDupla = novoNodo;
        }
    }
    return inicioDupla;
}

Nodo* reconstruirListaInversa(Nodo2 *inicioDupla) {
    if (inicioDupla == nullptr) return nullptr;

    Nodo2 *fimDupla = inicioDupla;
    while ((*fimDupla).prox != nullptr) {
        fimDupla = (*fimDupla).prox;
    }

    Nodo *inicioSimplesInversa = nullptr;
    Nodo2 *atualDupla = fimDupla;

    while (atualDupla != nullptr) {
        for (int i = 0; i < (*atualDupla).cont; i++) {
            Nodo *novoNodoSimples = new Nodo();
            if (novoNodoSimples == nullptr) std::exit(1);

            (*novoNodoSimples).info = (*atualDupla).info;
            (*novoNodoSimples).prox = inicioSimplesInversa;
            inicioSimplesInversa = novoNodoSimples;
        }
        atualDupla = (*atualDupla).ant;
    }
    return inicioSimplesInversa;
}

int main() {
    ListaSimples listaOriginal;

    listaOriginal.append(1);
    listaOriginal.append(1);
    listaOriginal.append(1);
    listaOriginal.append(0);
    listaOriginal.append(0);
    listaOriginal.append(1);

    std::cout << "Lista Simples Original:\n";
    listaOriginal.imprime();

    ListaDupla listaCompactada;
    listaCompactada.inicio = compactarLista(listaOriginal.inicio);

    std::cout << "\nLista Dupla Gerada:\n";
    listaCompactada.imprime();

    return 0;
}
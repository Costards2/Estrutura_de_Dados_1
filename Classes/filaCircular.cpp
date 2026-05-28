#include <iostream>
#include <cstdlib>
#include <string>

class Nodo{
    public:
        Nodo *prox;
        char  info;
};

class Fila{
    private:
        Nodo *inicio;
        Nodo *fim;
    public:
        Fila();
        void enfilerar(char character);
        char desinfilerar();
        void imprimir();
};

Fila::Fila(){
    inicio = nullptr;
    fim = nullptr;
}

void Fila::enfilerar(char character){
    Nodo *novo = new Nodo;
    if(novo == nullptr){
        exit(1);
    }
    
    if(inicio == nullptr){
        inicio = novo; 
    }
    else{
        (*fim).prox = novo;
    }

    (*novo).prox = inicio;
    (*novo).info = character;
    fim = novo;
}

char Fila::desinfilerar(){
    Nodo *aux = inicio;
    char character;
    if(inicio == nullptr){
        fim = nullptr;
        std::cout << "Fila vazia!\n";
        return 1;
    }
    character = (*aux).info;
    inicio = (*aux).prox;

    delete aux;

    return character;
}

void Fila::imprimir(){
    Nodo *aux = inicio;
    while(true){
        std::cout << (*aux).info << std::endl;
        aux = (*aux).prox;
    }
}

int main(){
    Fila f;
    std::string str;

    std::cout << "Digite uma string:" << std::endl;
    std::cin >> str;

    int i = 0;
    char character;

    while(i < str.length())
    {
        character = str[i];
        f.enfilerar(character);
        i++;
    }

    f.imprimir();

    return 0;
}
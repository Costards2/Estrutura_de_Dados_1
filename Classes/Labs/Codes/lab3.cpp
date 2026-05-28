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
        bool vazia();
};

class Pilha{
    private:
        Nodo * topo;
    public:
        Pilha();
        void empilhar(char character);
        char desempilhar();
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

    (*novo).prox = nullptr;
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

Pilha::Pilha(){
    topo = nullptr;
}

void Pilha::empilhar(char character){
    Nodo *novo = new Nodo;
    if(novo == nullptr){
        exit(1);
    }

    (*novo).info = character;
    (*novo).prox = topo; 
    topo = novo;
}

char Pilha::desempilhar(){
    if(topo == nullptr){
        std::cout << "Pilha vazia!\n";
    }

    Nodo *aux = new Nodo;
    char character;
    aux = topo;
    topo = (*aux).prox;
    character = (*aux).info;

    delete aux;

    return character;
}

int main(){
    Fila f;
    Pilha p;
    std::string palindromo;

    std::cout << "Digite o palindromo" << std::endl;
    std::cin >> palindromo;

    int i = 0;
    char character;
    while(i < palindromo.length())
    {
        character = palindromo[i];
        f.enfilerar(character);
        p.empilhar(character);
        i++;
    }

    std::cout << "Enfilerado e Empilhado" << std::endl;

    i = 0;
    while(i < palindromo.length())
    {
        character = f.desinfilerar();

        if(character != p.desempilhar())
        {
            std::cout << "Não é palindromo!" << std::endl;
            return 1;
        }

        i++;
    }

    std::cout << "É um palindromo!" << std::endl;

    return 0;
}
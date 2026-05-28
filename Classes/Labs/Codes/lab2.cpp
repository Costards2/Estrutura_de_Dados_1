#include <iostream>
#include <cstdlib>
#include <cmath>
#include <random> 
#include <time.h>

class Nodo{
public:
    int idade;
    int senha; //int info;
    Nodo *prox;
};

class Fila{
private:
    Nodo *inicio;
    Nodo *fim;

public:
    int cont = 0;
    
    Fila();
    void enfilerar(int n, int idade);
    int desenfilerar();
    void imprimir();
    bool vazia();
};

void gerar(Fila &p, Fila &c, int numPessoas);

int main(){
    Fila p;
    Fila c; 
    int pessoas;

    std::cout << "Quantas pessoas você deseja gerar para as fila?\n";
    std::cin >> pessoas;

    gerar(p, c, pessoas);

    std::cout << "Desenfilerando...\n";

    int countPref = 0;

    for (int i = 0; i < pessoas; i++)
    {
        if(countPref < 3 && !p.vazia()){
            int senha = p.desenfilerar();
            std::cout << "Senha : " << senha << "\n"; 
            std::cout << "======+++++======\n"; 
            countPref++;
        }
        else if(!c.vazia()){
            int senha = c.desenfilerar();
            std::cout << "Senha : " << senha << "\n"; 
            std::cout << "======+++++======\n"; 
            countPref = 0;
        }
    }
}

Fila::Fila(){
    inicio = nullptr;
    fim = nullptr;
}

void Fila::enfilerar(int n, int idade){
    Nodo *novo = new Nodo; //malloc

    if(novo == nullptr){
        std::cout << "Erro de memória!\n";
        exit(1);
    }

    if(inicio == nullptr){
        inicio = novo;
        fim = novo;
    }
    else{
        (*fim).prox = novo;
        fim = novo;
    }

    (*novo).prox = nullptr;
    (*novo).senha = n;
    (*novo).idade = idade;
}

int Fila::desenfilerar(){
    if(inicio == nullptr){
        fim = nullptr;
        std::cout << "Fila vazia!\n";
        return 1;
    }

    Nodo *aux = inicio; 
    int senha = (*aux).senha;

    inicio = (*aux).prox; 

    std::cout << "Ida
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    : " << (*aux).idade << "\n"; 

    delete aux;

    return senha;
}

bool Fila::vazia(){
    return inicio == nullptr; 
}

void Fila::imprimir(){

}

void gerar(Fila &p, Fila &c, int numPessoas){
    for(int i = 0; i < numPessoas; i++){
        int idade = rand() % 100 + 1;

        if(idade >=60){
            p.enfilerar(p.cont, idade);
            p.cont++;
        }
        else{
            c.enfilerar(c.cont, idade);
            c.cont++; 
        }
    }
}
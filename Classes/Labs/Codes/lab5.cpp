#include <iostream>
#include <cstring>

using namespace std;

class Nodo { 
    public:
        string info;
        Nodo *prox;
        Nodo *ant;
};

class ListaDupla{
    public:
        Nodo *inicio;
        Nodo *atual;
        ListaDupla();
        void inserir(string n);
        void remover();
        void corrigir(string n);
        string moverAtual(char op);
        void imprimir();
};

ListaDupla :: ListaDupla(){
    inicio = nullptr;
    atual = nullptr;
}

void ListaDupla :: inserir(string n){
    Nodo *novo,*aux;
    novo = new Nodo;

    if(novo == nullptr){
        exit(1);
    }

    (*novo).info = n;

    if(inicio == nullptr){
        inicio = novo;
        (*novo).ant = inicio;
        (*novo).prox = inicio;
        aux = novo;
    }
    else{
        aux = atual;
        (*novo).prox = (*aux).prox;
        (*(*aux).prox).ant = novo;
        (*novo).ant = aux;
        (*aux).prox = novo; 
        aux = novo;
    }
    atual = aux;
}

void ListaDupla::imprimir(){
    if (inicio == nullptr) return;
    Nodo *aux;

    aux = inicio;
    cout << (*aux).info << " ";
    while((*aux).prox != inicio){
        aux = (*aux).prox;
        cout << (*aux).info << " ";
    }
}

void ListaDupla::remover(){
    Nodo *aux;
   
    aux = atual;
    if(atual == nullptr){
        cout << "Sem palavras na frase, insira primeiro";
        return;
    }

    if ((*atual).prox == atual) {
        inicio = nullptr;
        atual = nullptr;
    } else {
        if (atual == inicio) {
            inicio = (*atual).prox;
        }
        (*(*atual).ant).prox = (*atual).prox;
        (*(*atual).prox).ant = (*atual).ant;
        atual = (*atual).prox;
    }
    delete aux;
}

string ListaDupla::moverAtual(char op){
    if (atual == nullptr) return "";
    if(op == '<'){
        atual = (*atual).ant;
    }
    if(op == '>'){
        atual = (*atual).prox;
    }

    return (*atual).info;
}

void ListaDupla::corrigir(string n){
    if(atual == nullptr){
        cout << "Sem palavras na frase, insira primeiro";
        return;
    }
    (*atual).info = n;
}

void menu(ListaDupla &frase){
    if(frase.inicio != nullptr){
        cout << endl << "Frase:" << endl << endl;
        frase.imprimir();
        cout << endl << endl << "Palavra atual: ";
        cout << (*frase.atual).info;
        cout << endl << "--------------------" << endl;
    }
    cout << endl << "i: inserir (apos palavra atual)" << endl;
    cout << "r: remover palavra atual" << endl;
    cout << "c: corrigir palavra atual" << endl;
    cout << "<: mover palavra atual para anterior" << endl;
    cout << ">: mover palavra atual para proxima" << endl;
    cout << "x: sair" << endl << endl;
    cout << "Digite sua opcao: ";
}

int main(){
    ListaDupla frase;
    char op;
    string word, word2;

    do
    {   
        menu(frase);
        cin >> op;

        switch (op)
        {
            case 'i':
                cout << endl << "Digite a palavra para inserir: ";
                cin >> word;
                frase.inserir(word);
                break;
            case 'r':
                frase.remover();
                break;
            case 'c':
                cout << endl << "Digite a palavra para substituir atual: ";
                cin >> word2;
                frase.corrigir(word2);
                break;
            case '<':
                cout << frase.moverAtual('<');
                break;
            case '>':
                cout << frase.moverAtual('>');
                break;
            case 'x': 
                exit(0);
            default:
                cout << "Opcao invalida, tente novamente";
                break;
        }
    } while (1);
    
    return 0;
}

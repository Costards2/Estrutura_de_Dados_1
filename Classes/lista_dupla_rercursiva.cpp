#include <iostream>
#include <cstring>

using namespace std;

class Nodo { 
    public:
        int info;
        Nodo *prox;
        Nodo *ant;
};

class ListaDupla{
    public:
        Nodo *inicio;
        Nodo *atual;
        ListaDupla();
        void inserir(int num);
        void remover();
        int moverAtual(char op);
        void buscar(int num, Nodo *nodo);
        void imprimir();
};

ListaDupla :: ListaDupla(){
    inicio = nullptr;
    atual = nullptr;
}

void ListaDupla :: inserir(int num){
    Nodo *novo,*aux;
    novo = new Nodo;

    if(novo == nullptr){
        exit(1);
    }

    (*novo).info = num;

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

void ListaDupla::remover(){
    Nodo *aux;
   
    aux = atual;
    if(atual == nullptr){
        cout << "Sem palavras na lista, insira primeiro";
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

int ListaDupla::moverAtual(char op){
    if (atual == nullptr) return 0;
    if(op == '<'){
        atual = (*atual).ant;
    }
    if(op == '>'){
        atual = (*atual).prox;
    }

    return (*atual).info;
}

void ListaDupla::buscar(int num, Nodo *nodo){
    if (nodo == nullptr) {
        cout << "Numero nao encontrado ou lista vazia." << endl;
        return;
    }

    if((*nodo).info == num){
        atual = nodo;
        cout << "Numero encontrado! O elemento atual foi atualizado." << endl;
        return;
    }
    
    if((*nodo).prox == inicio){
        cout << "Numero nao encontrado." << endl;
        return;
    }
    
    buscar(num, (*nodo).prox);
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


void menu(ListaDupla &lista){
    if(lista.inicio != nullptr){
        cout << endl << "Lista:" << endl << endl;
        lista.imprimir();
        cout << endl << endl << "Numero atual: ";
        cout << (*lista.atual).info;
        cout << endl << "--------------------" << endl;
    }
    cout << endl << "i: inserir (apos numero atual)" << endl;
    cout << "r: remover int atual" << endl;
    cout << "b: busca o int digitado" << endl;
    cout << "<: mover numero atual para anterior" << endl;
    cout << ">: mover numero atual para proximo" << endl;
    cout << "x: sair" << endl << endl;
    cout << "Digite sua opcao: ";
}

int main(){
    ListaDupla lista;
    char op;
    int num;

    do
    {   
        menu(lista);
        cin >> op;

        switch (op)
        {
            case 'i':
                cout << endl << "Digite o num que deseja para inserir: ";
                cin >> num;
                lista.inserir(num);
                break;
            case 'r':
                lista.remover();
                break;
            case 'b':
                cout << endl << "Digite o num que deseja para buscar: ";
                cin >> num;
                lista.buscar(num, lista.inicio);
                break;
            case '<':
                lista.moverAtual('<');
                break;
            case '>':
                lista.moverAtual('>');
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
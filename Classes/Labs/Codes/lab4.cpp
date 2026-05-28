#include <iostream>

class Nodo{
public:
    int info;
    Nodo *prox;
};

class Lista{
private:
    Nodo *inicio;
public:
    Lista();
    int tamanho();
    void append(int info);
    void inserePos(int info, int pos);
    int retira(int info);
    void ordenar();
    void imprime();
};

Lista::Lista(){
    inicio = nullptr;
}

int Lista::tamanho(){
    Nodo *aux = inicio;
    int count = 0;

    while(aux != nullptr){
        count++;
        aux = aux->prox;
    }
    return count;
}

void Lista::append(int info){
    Nodo *novo = new Nodo;
    if(novo == nullptr) exit(1);

    novo->info = info;
    novo->prox = nullptr;

    if(inicio == nullptr){
        inicio = novo;
        return;
    }

    Nodo *aux = inicio;
    while(aux->prox != nullptr){
        aux = aux->prox;
    }

    aux->prox = novo;
}

void Lista::inserePos(int info, int pos){
    Nodo *novo = new Nodo;
    if(novo == nullptr) exit(1);

    novo->info = info;
    novo->prox = nullptr;

    if(pos == 0){
        novo->prox = inicio;
        inicio = novo;
        return;
    }

    Nodo *atual = inicio;
    int i = 0;

    while(atual != nullptr && i < pos - 1){
        atual = atual->prox;
        i++;
    }

    if(atual == nullptr){
        std::cout << "Posicao invalida\n";
        delete novo;
        return;
    }

    novo->prox = atual->prox;
    atual->prox = novo;
}

int Lista::retira(int valor){
    if(inicio == nullptr){
        std::cout << "Lista vazia\n";
        return -1;
    }

    Nodo *atual = inicio;
    Nodo *anterior = nullptr;

    while(atual != nullptr){
        if(atual->info == valor){

            if(anterior == nullptr){ // remove início
                inicio = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }

            int removido = atual->info;
            delete atual;
            return removido;
        }

        anterior = atual;
        atual = atual->prox;
    }

    std::cout << "Valor nao encontrado\n";
    return -1;
}

void Lista::ordenar(){
    if(inicio == nullptr) return;

    bool trocou;
    do{
        trocou = false;
        Nodo *atual = inicio;

        while(atual->prox != nullptr){
            if(atual->info > atual->prox->info){
                int temp = atual->info;
                atual->info = atual->prox->info;
                atual->prox->info = temp;
                trocou = true;
            }
            atual = atual->prox;
        }

    } while(trocou);
}

void Lista::imprime(){
    Nodo *aux = inicio;
    while(aux != nullptr){
        std::cout << aux->info << " -> ";
        aux = aux->prox;
    }
    std::cout << "NULL\n";
}

int main(){
    Lista lista;

    lista.append(30);
    lista.append(10);
    lista.append(50);
    lista.append(20);

    std::cout << "Lista inicial:\n";
    lista.imprime();

    std::cout << "Tamanho: " << lista.tamanho() << "\n";

    lista.inserePos(99, 2);
    std::cout << "\nDepois de inserir 99 na posicao 2:\n";
    lista.imprime();

    lista.retira(10);
    std::cout << "\nDepois de remover 10:\n";
    lista.imprime();

    lista.ordenar();
    std::cout << "\nLista ordenada:\n";
    lista.imprime();

    return 0;
}
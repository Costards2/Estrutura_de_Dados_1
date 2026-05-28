#include <iostream>
#include <cstdlib>
#include <cmath>

class Nodo
{
public:
    int info;
    Nodo *prox;
};

class Pilha
{
private:
    Nodo *topo;

public:
    Pilha();
    void empilhar(int n);
    int desempilhar();
    void imprimir();
    bool vazia();
    int count();
};

void binario(Pilha &p);
void decimal(Pilha &p);

int main()
{
    Pilha p;

    while (true)
    {
        int escolha;

        std::cout << "\n====== MENU ======\n";
        std::cout << "1 - Empilhar número em binário\n";
        std::cout << "2 - Mostrar pilha (binário)\n";
        std::cout << "3 - Converter para decimal\n";
        std::cout << "4 - Sair\n";
        std::cout << "Escolha: ";
        std::cin >> escolha;

        switch (escolha)
        {
        case 1:
            binario(p);
            break;

        case 2:
            std::cout << "Binário na pilha: ";
            p.imprimir();
            break;

        case 3:
            decimal(p);
            break;

        case 4:
            std::cout << "Encerrando...\n";
            return 0; // exit(0)

        default:
            std::cout << "Opção inválida!\n";
            exit(1); // return 1
        }
    }
}

// Construtor
Pilha::Pilha()
{
    topo = nullptr;
}

// Verifica se está vazia
bool Pilha::vazia()
{
    return topo == nullptr;
}

// Empilhar
void Pilha::empilhar(int n)
{
    Nodo *novo = new Nodo;

    if (novo == nullptr)
    {
        std::cout << "Erro de memória!\n";
        exit(1);
    }

    novo->info = n;
    novo->prox = topo;
    topo = novo;
}

// Desempilhar
int Pilha::desempilhar()
{
    if (topo == nullptr)
        return -1;

    Nodo *aux = topo;
    int valor = aux->info;

    topo = topo->prox;
    delete aux;

    return valor;
}

// Imprimir pilha
void Pilha::imprimir()
{
    std::cout << std::string(50, '\n');

    if (topo == nullptr)
    {
        std::cout << "(vazia)\n";
        return;
    }

    Nodo *aux = topo;

    while (aux != nullptr)
    {
        std::cout << aux->info;
        aux = aux->prox;
    }

    std::cout << std::endl;
}

int Pilha::count()
{
    std::cout << std::string(50, '\n');

    int count = 0;
    Nodo *aux = topo;

    while (aux != nullptr)
    {
        count++;
        aux = aux->prox;
    }

    return count;
}

// Converte decimal para binário e empilha
void binario(Pilha &p)
{
    std::cout << std::string(50, '\n');

    int num;

    std::cout << "Digite um número decimal: ";
    std::cin >> num;

    if (num == 0)
    {
        p.empilhar(0);
        return;
    }

    while (num != 0)
    {
        int resto = num % 2;
        p.empilhar(resto);
        num /= 2;
    }

    std::cout << "Número convertido e empilhado!\n";
}

void decimal(Pilha &p)
{
    int exponecial = p.count() - 1;
    int decimal = 0;

    while (!p.vazia())
    {
        int bit = p.desempilhar();

        if (bit == 1)
        {
            decimal += pow(2, exponecial);
        }

        exponecial--;
    }

    std::cout << "Decimal:\n";
    std::cout << decimal << std::endl;
}
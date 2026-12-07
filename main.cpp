
#include <iostream>
#include "sorteiaPalavra.hpp"
#include "salvaHistorico.hpp"
#include <ctime>
#include <cstdlib>
#include <cstring>
#include <fstream>

#define TAMANHO_PALAVRA 6
#define TENTATIVAS_MAX 6

using namespace std;

const string RESET = "\033[0m";
const string VERDE = "\033[32m";
const string AMARELO = "\033[33m";
const string CINZA = "\033[90m";
const string AZUL = "\033[36m";
const string NEGRITO = "\033[1m";

bool verificaValidadePalavra(char entrada[], int tam)
{
    if (strlen(entrada) != tam - 1)
    {
        cout << AMARELO << "A palavra deve conter 5 caracteres" << RESET << endl;
        return false;
    }

    for (int i = 0; i < tam - 1; i++)
    {
        if (!((entrada[i] >= 'a' && entrada[i] <= 'z') || (entrada[i] >= 'A' && entrada[i] <= 'Z')))
        {
            cout << AMARELO << "A palavra deve conter somente letras" << RESET << endl;
            return false;
        }
    }

    return true;
}

void preenchePalavra(char palavraDigitada[], int tam)
{
    char entrada[100];

    cout << AZUL << "Digite a palavra: " << RESET << endl;
    cin.getline(entrada, 100);

    bool palavraValida = verificaValidadePalavra(entrada, tam);

    while (!palavraValida)
    {
        cout << AZUL << "Digite a palavra: " << RESET << endl;
        cin.getline(entrada, 100);
        palavraValida = verificaValidadePalavra(entrada, tam);
    }

    for (int i = 0; i < tam; i++)
    {
        palavraDigitada[i] = entrada[i];
    }
}

void limpaString(char string[], int tam)
{
    for (int i = 0; i < tam - 1; i++)
    {
        string[i] = 'X';
    }
}

int verificaIgualdade(char palavra[], char palavraDigitada[], char resultado[], int tam)
{
    int letrasPosCerta = 0;

    limpaString(resultado, tam);

    for (int i = 0; i < tam - 1; i++)
    {
        if (palavraDigitada[i] == palavra[i])
        {
            resultado[i] = 'V';
            letrasPosCerta++;
        }
        else
        {
            for (int j = 0; j < tam; j++)
            {
                if (palavraDigitada[i] == palavra[j])
                {
                    resultado[i] = 'A';
                }
            }
        }
    }

    return letrasPosCerta;
}

int menu()
{
    int opcao;

    cout << AZUL << NEGRITO;
    cout << "\n====================================\n";
    cout << "                TERMO               \n";
    cout << "====================================\n";
    cout << RESET;

    cout << "\nEscolha uma modalidade:\n\n";

    cout << VERDE << "1." << RESET << " TERMO    - 1 palavra\n";
    cout << AMARELO << "2." << RESET << " DUETO    - 2 palavras\n";
    cout << AZUL << "3." << RESET << " QUARTETO - 4 palavras\n";

    cout << "\n0. Sair do jogo\n";

    cout << "\nSua escolha: ";
    cin >> opcao;

    while (cin.fail() || opcao < 0 || opcao > 3)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << AMARELO << "Opcao invalida! Escolha novamente: " << RESET;
        cin >> opcao;
    }

    cin.ignore(1000, '\n');

    return opcao;
}

void jogar(int quantidadePalavras, int tentativasMax)
{
    char palavras[4][TAMANHO_PALAVRA];
    char palavraDigitada[TAMANHO_PALAVRA];
    char resultados[4][9][TAMANHO_PALAVRA];

    bool venceu[4] = {false, false, false, false};

    int tentativas = 0;
    int palavrasDescobertas = 0;

    for (int i = 0; i < quantidadePalavras; i++)
    {
        sorteiaPalavra(palavras[i], TAMANHO_PALAVRA);

        for (int j = 0; j < 9; j++)
        {
            limpaString(resultados[i][j], TAMANHO_PALAVRA);
        }
    }

    cout << AZUL << NEGRITO;
    cout << "\n====================================\n";
    cout << "           VAMOS JOGAR!             \n";
    cout << "====================================\n";
    cout << RESET;

    cout << "\nVoce precisa descobrir "
         << quantidadePalavras << " palavra(s).";

    cout << "\nVoce tem " << tentativasMax << " tentativas.\n";

    cout << endl;
    cout << VERDE << "V" << RESET << " = Letra na posicao correta" << endl;
    cout << AMARELO << "A" << RESET << " = Letra existe, mas esta em outra posicao" << endl;
    cout << CINZA << "X" << RESET << " = Letra nao existe na palavra" << endl;

    while (tentativas < tentativasMax &&
           palavrasDescobertas < quantidadePalavras)
    {
        cout << "\n------------------------------------\n";

        cout << NEGRITO << "TENTATIVA "
             << tentativas + 1 << " DE "
             << tentativasMax << RESET << endl;

        preenchePalavra(palavraDigitada, TAMANHO_PALAVRA);

        for (int i = 0; i < quantidadePalavras; i++)
        {
            if (!venceu[i])
            {
                int letrasCorretas = verificaIgualdade(
                    palavras[i],
                    palavraDigitada,
                    resultados[i][tentativas],
                    TAMANHO_PALAVRA
                );

                if (letrasCorretas == TAMANHO_PALAVRA - 1)
                {
                    venceu[i] = true;
                    palavrasDescobertas++;

                    cout << VERDE << "\nVoce descobriu a palavra "
                         << i + 1 << "!" << RESET << endl;
                }
            }
        }

        tentativas++;

        for (int i = 0; i < quantidadePalavras; i++)
        {
            cout << "\n" << NEGRITO;
            cout << "========== PALAVRA " << i + 1 << " ==========";
            cout << RESET << endl;

            if (venceu[i])
            {
                cout << VERDE << "PALAVRA DESCOBERTA: "
                     << palavras[i] << RESET << endl;
            }
            else
            {
                for (int j = 0; j < tentativas; j++)
                {
                    cout << "  ";

                    for (int k = 0; k < TAMANHO_PALAVRA - 1; k++)
                    {
                        if (resultados[i][j][k] == 'V')
                            cout << VERDE << "V ";
                        else if (resultados[i][j][k] == 'A')
                            cout << AMARELO << "A ";
                        else
                            cout << CINZA << "X ";

                        cout << RESET;
                    }

                    cout << endl;
                }
            }
        }
    }

    bool vitoria = (palavrasDescobertas == quantidadePalavras);

    cout << "\n====================================\n";

    if (vitoria)
    {
        cout << VERDE << NEGRITO;
        cout << "          VOCE VENCEU!              \n";
        cout << RESET;
    }
    else
    {
        cout << AMARELO << NEGRITO;
        cout << "          VOCE PERDEU!              \n";
        cout << RESET;

        cout << "\nAs palavras eram:\n";

        for (int i = 0; i < quantidadePalavras; i++)
        {
            cout << "Palavra " << i + 1 << ": "
                 << palavras[i] << endl;
        }
    }

    cout << "\nPalavras descobertas: "
         << palavrasDescobertas << " de "
         << quantidadePalavras << endl;

    cout << "Tentativas utilizadas: " << tentativas << endl;

    cout << "====================================\n";

    salvaHistorico(tentativas, vitoria);
}

int main()
{
    int seed = time(0);
    srand(seed);

    int opcao;

    do
    {
        opcao = menu();

        switch (opcao)
        {
            case 1:
                jogar(1, TENTATIVAS_MAX);
                break;

            case 2:
                jogar(2, 7);
                break;

            case 3:
                jogar(4, 9);
                break;

            case 0:
                cout << AZUL;
                cout << "\nObrigado por jogar! Ate a proxima!\n";
                cout << RESET;
                break;
        }

    } while (opcao != 0);

    return 0;
}

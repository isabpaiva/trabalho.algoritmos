#include <iostream>  // cout e cin
#include <cstdlib>   // rand() e srand()
#include <fstream>   // leitura e gravacao de arquivos

using namespace std;

// Valida a existência do campo minado, ou seja, se o tamanho da matriz e a quantidade de bombas 
// sao validos
bool campoValido(int colunas, int linhas, int bombas)
{
    if (colunas > 0 && linhas > 0 && bombas < linhas * colunas && bombas > 0 && colunas <= 50 && linhas <= 50)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int getLinhasMatriz(char nome_arquivo[100]) 
{
    int linhas;
    ifstream arquivo(nome_arquivo);

    if (!arquivo.is_open())
    {
        cout << endl;
        cout << "[ERRO] Nao foi possivel abrir o arquivo da grade." << endl;
        return -1;
    }

    arquivo >> linhas;

    return linhas;
}

int getColunasMatriz(char nome_arquivo[100]) 
{
    int colunas;
    ifstream arquivo(nome_arquivo);

    if (!arquivo.is_open())
    {
        cout << endl;
        cout << "[ERRO] Nao foi possivel abrir o arquivo da grade." << endl;
        return -1;
    }

    arquivo >> colunas >> colunas;

    return colunas;
}

// Salva o campo minado no arquivo, sobrescrevendo o jogo anterior
void salvarCampo(bool v[50][50], int linhas, int colunas, const char nome_arquivo[])
{

    ofstream arquivo(nome_arquivo);
    if (!arquivo.is_open())
    {
        cout << endl;
        cout << "[ERRO] Nao foi possivel salvar a grade no arquivo." << endl;
        return;
    }
    arquivo << linhas << " " << colunas << endl;
    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; j < colunas; j++)
        {
            arquivo << v[i][j] << " ";
        }

        arquivo << endl;
    }

    arquivo.close();
}

// Distribui as bombas aleatoriamente
void bombasAleatorias(int bombas, int linhas, int colunas)
{
    // gerar número aleatório para a coluna e para linha que indicam a posição de cada bomba
    int distribuidas = 0;
    bool matriz_bombas[50][50] = {};
    while (distribuidas < bombas)
    {
        int posLinha = rand() % linhas;
        int posColuna = rand() % colunas;
        if (matriz_bombas[posLinha][posColuna] == false)
        {
            matriz_bombas[posLinha][posColuna] = true;
            distribuidas++;
        }
    }
    salvarCampo(matriz_bombas, linhas, colunas, "campo.txt");
    return;
}

// Le o campo minado do arquivo, valida e retorna a quantidade de bombas (ou -1 se der erro)
int lerCampo(bool v[50][50], const char nome_arquivo[])
{
    ifstream arquivo(nome_arquivo);
    int linhas, colunas;

    if (!arquivo.is_open())
    {
        cout << endl;
        cout << "[ERRO] Nao foi possivel abrir o arquivo da grade." << endl;
        return -1;
    }

    arquivo >> linhas >> colunas;

    if (!arquivo || linhas <= 0 || colunas <= 0 ||
        linhas > 50 || colunas > 50)
    {
        cout << endl;
        cout << "[ERRO] O arquivo tem dimensoes invalidas." << endl;
        arquivo.close();
        return -1;
    }

    int valor;
    int bombas = 0;

    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; j < colunas; j++)
        {
            if (!(arquivo >> valor) || (valor != 0 && valor != 1))
            {
                cout << endl;
                cout << "[ERRO] O arquivo tem valores invalidos no campo." << endl;
                arquivo.close();
                return -1;
            }

            v[i][j] = valor;

            if (valor == 1)
            {
                bombas++;
            }
        }
    }

    arquivo.close();

    if (!campoValido(colunas, linhas, bombas))
    {
        cout << endl;
        cout << "[ERRO] O campo do arquivo e impossivel de jogar." << endl;
        return -1;
    }

    return bombas;
}

// Calcula, para cada casa, quantas bombas existem nas 8 casas vizinhas
void matrizNumeros(int matriz_num[50][50], bool matriz_bombas[50][50], int linhas, int colunas)
{
    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; j < colunas; j++)
        {
            if (matriz_bombas[i][j])
            {
                if ((i - 1) >= 0)
                {
                    matriz_num[i - 1][j]++;
                    if ((j + 1) <= colunas)
                    {
                        matriz_num[i - 1][j + 1]++;
                    }
                    if ((j - 1) >= 0)
                    {
                        matriz_num[i - 1][j - 1]++;
                    }
                }
                if ((j - 1) >= 0)
                {
                    matriz_num[i][j - 1]++;
                    if ((i + 1) <= linhas)
                    {
                        matriz_num[i + 1][j - 1]++;
                    }
                }
                if ((j + 1) <= colunas)
                {
                    matriz_num[i][j + 1]++;
                }
                if ((i + 1) <= linhas)
                {
                    matriz_num[i + 1][j]++;
                    if ((j + 1) <= colunas)
                    {
                        matriz_num[i + 1][j + 1]++;
                    }
                }
            }
        }
    }
}

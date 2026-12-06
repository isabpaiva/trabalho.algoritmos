#include <iostream>  // cout e cin
#include <cstdlib>   // rand() e srand()
#include <ctime>     // time(), semente do sorteio
#include <fstream>   // leitura e gravacao de arquivos
#include <cstring>   // strcpy()
#include <iomanip>   // setw(), alinhamento do tabuleiro

using namespace std;

// FUNÇÕES INDISPENSÁVEIS PARA A FUNCIONALIDADE DO JOGO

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

// Salva o campo minado no arquivo, sobrescrevendo o jogo anterior
void salvarCampo(bool (&v)[50][50], int linhas, int colunas, const char nome_arquivo[])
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
}

// Le o campo minado do arquivo, valida e retorna a quantidade de bombas (ou -1 se der erro)
int lerCampo(bool (&v)[50][50], const char nome_arquivo[], int &linhas, int &colunas)
{
    ifstream arquivo(nome_arquivo);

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
void matrizNumeros(int **(&matriz_num), bool **(&matriz_bombas), int linhas, int colunas)
{
    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; i < colunas; j++)
        {
            if (matriz_bombas[i][j])
            {
                if ((i - 1) >= 0)
                {
                    matriz_num[i - 1][j]++;
                    if ((j + 1) <= 50)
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
                    if ((i + 1) <= 50)
                    {
                        matriz_num[i + 1][j - 1]++;
                    }
                }
                if ((j + 1) <= 50)
                {
                    matriz_num[i][j + 1]++;
                }
                if ((i + 1) <= 50)
                {
                    matriz_num[i + 1][j]++;
                    if ((j + i) <= 50)
                    {
                        matriz_num[i + 1][j + 1]++;
                    }
                }

                //[i-1][j-1] ok
                //[i-1][j]ok
                //[i-1][j+1] ok
                //[i][j-1]ok
                //[i][j+1] ok
                //[i+1][j-1]  ok
                //[i+1][j]  ok
                //[i+1][j+1]  ok
            }
        }
    }
}

// Revela a posicao escolhida e, se nao tiver bomba ao redor, abre os vizinhos automaticamente. 
// Retorna quantas casas abriu, ou -1 se for bomba
int revelarPosicao(int tam[2], int pos[2], bool matriz_bombas[50][50], bool matriz_reveladas[50][50], int matriz_num[50][50])
{
    int i = pos[0];
    int j = pos[1];

    // fora do tabuleiro ou ja revelada
    if (i < 0 || i >= tam[0] || j < 0 || j >= tam[1] || matriz_reveladas[i][j])
        return 0;

    matriz_reveladas[i][j] = true;

    if (matriz_bombas[i][j])
        return -1;

    int total = 1;

    // se nao tem bomba ao redor, revela os vizinhos
    if (matriz_num[i][j] == 0)
    {
        for (int a = -1; a <= 1; a++)
        {
            for (int b = -1; b <= 1; b++)
            {
                int novo[2] = {i + a, j + b};
                total += revelarPosicao(tam, novo, matriz_bombas, matriz_reveladas, matriz_num);
            }
        }
    }
    return total;
}

// Coloca ou tira a bandeira da posicao. Retorna true se a posicao nao puder receber bandeira
bool alternarBandeira(int tam[2], int pos[2], bool matriz_reveladas[50][50], bool matriz_bandeiras[50][50])
{
    int i = pos[0];
    int j = pos[1];

    if (i < 0 || i >= tam[0] || j < 0 || j >= tam[1] || matriz_reveladas[i][j])
        return true; // posicao invalida

    matriz_bandeiras[i][j] = !matriz_bandeiras[i][j];
    return false;
}

// FUNÇÕES DE IMPRESSÃO

// Imprime a introdução do jogo
void imprimeIntroducao()
{
    cout << "===============================================================" << endl;
    cout << "|                   *** SEMESTRE MINADO ***                   |" << endl;
    cout << "|          Sobreviva ao periodo sem cair nas provas!          |" << endl;
    cout << "===============================================================" << endl;
    cout << endl;
    cout << "Bem-vindo(a) a vida universitaria!" << endl;
    cout << "O semestre comecou e o calendario esta cheio de armadilhas." << endl;
    cout << endl;
    cout << "OBJETIVO:" << endl;
    cout << "Abrir todos os dias seguros do semestre sem cair em" << endl;
    cout << "nenhuma PROVA SURPRESA (as bombas do jogo)." << endl;
    cout << endl;
    cout << "COMO JOGAR?" << endl;
    cout << "A cada jogada, escolha se quer revelar um dia [R] ou marcar" << endl;
    cout << "uma suspeita com bandeira [F]. Depois, informe a coluna e a" << endl;
    cout << "linha desejadas, contando a partir de 1." << endl;
    cout << endl;
    cout << "LEGENDA DO TABULEIRO:" << endl;
    cout << " [.] Casa fechada (pode ser aula normal ou prova surpresa)." << endl;
    cout << " [0] Dia tranquilo! Nenhuma prova ao redor." << endl;
    cout << " [1 a 8] Indica quantas provas estao escondidas ao redor." << endl;
    cout << " [F] BANDEIRA para voce marcar onde ha suspeita de prova" << endl;
    cout << "     e nao esquecer de estudar." << endl;
    cout << " [B] PROVA SURPRESA! Voce reprova na hora e perde o jogo." << endl;
    cout << endl;
    cout << "Esta pronto(a)? Vamos montar sua grade!" << endl;
}

// Imprime as opções do jogador
char imprimeOpcoes()
{
    char opc;
    cout << endl;
    cout << " [R] Revelar um dia (e torcer para nao ter prova)" << endl;
    cout << " [F] Marcar ou desmarcar possivel prova (bandeira)" << endl;
    cout << " [S] Sair do jogo" << endl;
    cout << "> Digite sua opcao: ";
    cin >> opc;
    
    while (opc != 'r' && opc != 'R' &&
           opc != 'f' && opc != 'F' &&
           opc != 's' && opc != 'S')
    {
        cout << endl;
        cout << "[AVISO] Opcao invalida! Digite apenas R, F ou S: ";
        cin >> opc;
    }

    return opc;
}

// Imprime o resultado final
void imprimeResultado(bool ganhou, bool desistiu)
{
    cout << endl;
    if (desistiu)
    {
        cout << "===============================================================" << endl;
        cout << "|                      SEMESTRE TRANCADO                      |" << endl;
        cout << "===============================================================" << endl;
        cout << "Voce saiu antes do fim. Sem reprovacao, mas tambem sem ferias." << endl;
        cout << endl;
        cout << "STATUS: TRANCADO(A)." << endl;
    }
    else if (ganhou)
    {
        cout << "===============================================================" << endl;
        cout << "|                  *** FERIAS MERECIDAS! ***                  |" << endl;
        cout << "===============================================================" << endl;
        cout << "Parabens! Voce desviou de todas as provas surpresa" << endl;
        cout << "e finalizou o semestre com sucesso." << endl;
        cout << endl;
        cout << "STATUS: APROVADO(A)! Pode fechar o terminal e ir descansar." << endl;
    }
    else
    {
        cout << "===============================================================" << endl;
        cout << "|                   XXX PROVA SURPRESA! XXX                   |" << endl;
        cout << "===============================================================" << endl;
        cout << "Voce abriu o dia errado e deu de cara com uma prova de" << endl;
        cout << "Algoritmos sem ter estudado nada." << endl;
        cout << endl;
        cout << "STATUS: REPROVADO(A)! Encontro marcado com o Lugao no proximo semestre." << endl;
    }
}

// Imprime o campo minado atual
void imprimeCampo(int linhas, int colunas, int bombas, bool matriz_bombas[50][50], bool matriz_bandeiras[50][50], bool matriz_reveladas[50][50], int matriz_num[50][50])
{
    int marcadas = 0;
    for (int i = 0; i < linhas; i++)
    {
        for (int j = 0; j < colunas; j++)
        {
            if (matriz_bandeiras[i][j])
            {
                marcadas++;
            }
        }
    }

    cout << endl;
    cout << "Provas: " << marcadas << " sinalizadas // " << bombas << " surpresas previstas. " << endl;
    cout << endl;

    cout << "    ";
    for (int j = 0; j < colunas; j++)
    {
        cout << setw(2) << j + 1 << " ";
    }
    cout << endl;

    cout << "   +";
    for (int j = 0; j < colunas; j++)
    {
        cout << "---";
    }
    cout << endl;

    for (int i = 0; i < linhas; i++)
    {
        cout << setw(2) << i + 1 << " |";

        for (int j = 0; j < colunas; j++)
        {
            if (matriz_reveladas[i][j])
            {
                if (matriz_bombas[i][j])
                {
                    cout << " B ";
                }
                else
                {
                    cout << " " << matriz_num[i][j] << " ";
                }
            }
            else if (matriz_bandeiras[i][j])
            {
                cout << " F ";
            }
            else
            {
                cout << " . ";
            }
        }
        cout << endl;
    }
}

// FUNÇÃO PRINCIPAL
int main()
{
    // Quando executar o programa em momentos diferentes, ele tem sementes diferentes
    srand(time(0));
    bool opcao_jogar = false;
    char opcao_matriz;
    int linhas = 0;
    int colunas = 0;
    int bombas = 0;
    char nome_arquivo[100];
    int matriz_num[50][50] = {};
    bool matriz_bombas[50][50] = {};
    bool matriz_reveladas[50][50] = {};
    bool matriz_bandeiras[50][50] = {};

    imprimeIntroducao();

    // Loop de uso/reutilizacao do programa
    do
    { 
        opcao_jogar = false;
        cout << endl;
        cout << "Voce deseja utilizar uma grade pre-pronta?" << endl;
        cout << " [S] Sim (escolher dificuldade)" << endl;
        cout << " [N] Nao (montar grade personalizada)" << endl;
        cout << "> Digite sua opcao: ";
        cin >> opcao_matriz; 

        // DEBUG validacao do tutu
        switch (opcao_matriz)
        {
        case 's':
        case 'S':
        {
            char dif;
            cout << endl;
            cout << "Escolha a dificuldade do seu semestre:" << endl;
            cout << " [F] Facil || Grade YxY e Z provas" << endl; //DEBUG completar com que o tutu fizer
            cout << " [M] Medio || Grade YxY e Z provas" << endl; //DEBUG completar com que o tutu fizer
            cout << " [D] Dificil || Grade YxY e Z provas" << endl; //DEBUG completar com que o tutu fizer
            cout << "> Digite sua opcao: ";
            cin >> dif;

            while (dif != 'f' && dif != 'F' &&
                   dif != 'm' && dif != 'M' &&
                   dif != 'd' && dif != 'D')
            {
                cout << endl;
                cout << "[AVISO] Dificuldade invalida! Digite F, M ou D: ";
                cin >> dif;
            }

            switch (dif)
            {
            case 'f':
            case 'F':
                // debug linkar arquivo;
                break;
            case 'm':
            case 'M':
                // debug linkar arquivo;
                break;
            case 'd':
            case 'D':
                // debug linkar arquivo;
                break;
            }
            break;
        }

        case 'n':
        case 'N':
            do
            {   
                cout << endl;
                cout << "Informe as propriedades da sua grade aleatoria:" << endl;                
                cout << "> Quantas semanas de aula (linhas) tera seu semestre? No maximo 50: ";
                cin >> linhas;
                cout << "> Quantas aulas por semana (colunas)? No maximo 50: ";
                cin >> colunas;
                cout << "> Quantas provas surpresa (bombas) o professor escondeu? No maximo " << linhas * colunas - 1 << ": ";
                cin >> bombas;

                if (!campoValido(colunas, linhas, bombas))
                {
                    cout << endl
                         << "[AVISO] Falha na matricula! Esse calendario academico e impossivel. Tente novamente." << endl
                         << endl;
                }

            } while (!campoValido(colunas, linhas, bombas));

            bombasAleatorias(bombas, linhas, colunas);
            strcpy(nome_arquivo, "campo.txt");
            break;

        default:
            cout << endl;
            cout << "[AVISO] Opcao invalida! Digite S ou N." << endl;
            // return 0; //DEBUG - isso finaliza o programa ao inves de pedir um comando novo
            opcao_jogar = true;
            continue;
        }

        bombas = lerCampo(matriz_bombas, nome_arquivo, linhas, colunas);
        if (bombas == -1)
        {
            // return 0; //DEBUG - isso finaliza o programa ao inves de pedir uma matriz nova
            opcao_jogar = true;
            continue;
        }

        // LAURA-COMECEI AQUI
        int tam[2] = {linhas, colunas};
        int pos[2];
        int cont_pos_reveladas = 0;
        bool ganhou = false, perdeu = false, desistiu = false;  
        //DEBUG amiga lembrei de adicionar o desistiu, prq vai ter um sair ne.

        // zera tudo para um jogo novo
        for (int i = 0; i < 50; i++)
            for (int j = 0; j < 50; j++)
            {
                matriz_num[i][j] = 0;
                matriz_reveladas[i][j] = false;
                matriz_bandeiras[i][j] = false;
            }

        matrizNumeros //(TENHO QUE COMPLETAR);

        while (!ganhou && !perdeu)
        {
            imprimeCampo(linhas, colunas, bombas, matriz_bombas, matriz_bandeiras, matriz_reveladas, matriz_num);
            char opc = imprimeOpcoes();

            if (opc == 's' || opc == 'S')
            {
                desistiu = true;
                break;
            }

            /* DEBUG - Isa aqui. Lalau,  aqui embaixo alem de mudar o cout colocando instrucoes de digitacao, mudei um trem tbm.
            O tabuleiro mostra as colunas e linhas comecando em 1, entao o jogador digita a partir de 1.
            Mas a matriz comeca no indice 0, por isso coloquei o pos[1]-- e o pos[0]-- depois de cada cin,
            pra converter o numero digitado no indice certo. Sem isso abria a casa do lado. */

            cout << "> Digite a coluna (de 1 a " << colunas << "): ";
            cin >> pos[1];
            pos[1]--;
            cout << "> Digite a linha (de 1 a " << linhas << "): ";
            cin >> pos[0];
            pos[0]--;


            // valida antes de acessar as matrizes
            if (pos[0] < 0 || pos[0] >= linhas || pos[1] < 0 || pos[1] >= colunas)
            {
                cout << endl;
                cout << "[AVISO] Posicao invalida (fora da grade)! Tente novamente. " << endl; // ISA - amiga só padronizei o cout, ta?
                continue;
            }

            if (opc == 'r' || opc == 'R')
            {
                if (matriz_bandeiras[pos[0]][pos[1]])
                {
                    cout << endl;
                    cout << "[AVISO] Esse dia esta com bandeira. Tire a bandeira antes de revelar." << endl;   // ISA - amiga só padronizei o cout, ta?
                } else if (matriz_reveladas[pos[0]][pos[1]]) {
                    cout << endl;
                    cout << "[AVISO] Esse dia ja foi revelado. Escolha outro." << endl;
                } else {
                    int novas = revelarPosicao(tam, pos, matriz_bombas, matriz_reveladas, matriz_num);
                    if (novas == -1)
                        perdeu = true;
                    else
                        cont_pos_reveladas += novas;
                }
            }
            else
            {
                if (alternarBandeira(tam, pos, matriz_reveladas, matriz_bandeiras)) {
                cout << endl;
                cout << "[AVISO] Esse dia ja foi revelado, nao da pra colocar bandeira." << endl;
                }
            }

            if (cont_pos_reveladas == linhas * colunas - bombas)
                ganhou = true;
        }

                if (!desistiu) {
                    for (int i = 0; i < linhas; i++)
                    {
                        for (int j = 0; j < colunas; j++)
                        {
                            if (matriz_bombas[i][j])
                            {
                                if (perdeu)
                                {
                                    matriz_reveladas[i][j] = true;
                                }
                                else
                                {
                                    matriz_bandeiras[i][j] = true;
                                }
                            }
                        }
                    }

        cout << endl;
        cout << "CALENDARIO FINAL:" << endl;
        imprimeCampo(linhas, colunas, bombas, matriz_bombas, matriz_bandeiras, matriz_reveladas, matriz_num);
        
        }

        imprimeResultado(ganhou,desistiu);

        cout << endl;
        cout << "Quer encarar outro semestre?" << endl;
        cout << " [S] Sim" << endl;
        cout << " [N] Nao" << endl;
        cout << "> Digite sua opcao: ";         // ISA - amiga só padronizei o coout, ta?
        char outra;
        cin >> outra;
        opcao_jogar = (outra == 'S' || outra == 's');
        // LAURA-PAREI AQUI

    } while (opcao_jogar == true);
}

/*DEBUG fazer funcao que coloca o numero de bombas proximas em cada posicao
(faz isso depois pq é mais complexo, arruma as outras coisas primeiro)*/

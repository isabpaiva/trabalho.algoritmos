#include <iostream>
#include <cstdlib> //rand() e srand()
#include <ctime>
#include <fstream>
#include <cstring>
#include <iomanip>

using namespace std;

// FUNÇÕES INDISPENSÁVEIS PARA A FUNCIONALIDADE DO JOGO

// Valida a existência do campo minado, ou seja, se o tamanho da matriz e a quantidade de bombas sao validos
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
    // DEBUG - tutu, isa aqui. testei e deu duplicidade de impressao com a main nesse erro aqui embaixo
    ofstream arquivo(nome_arquivo);
    if (!arquivo.is_open())
    {
        cout << "Erro ao abrir o arquivo!" << endl;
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

// Verifica se o arquivo do campo minado é valido
int lerCampo(bool (&v)[50][50], const char nome_arquivo[], int &linhas, int &colunas)
{
    ifstream arquivo(nome_arquivo);

    if (!arquivo.is_open())
    {
        cout << "Erro ao abrir o arquivo!" << endl;
        return -1;
    }

    arquivo >> linhas >> colunas;

    if (!arquivo || linhas <= 0 || colunas <= 0 ||
        linhas > 50 || colunas > 50)
    {
        cout << "Dimensoes invalidas!" << endl;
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
                cout << "Erro na leitura do campo!" << endl;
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
        cout << "Campo invalido!" << endl;
        return -1;
    }

    return bombas;
}

//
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

// LAURA-COMECEI AQUI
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

bool alternarBandeira(int tam[2], int pos[2], bool matriz_reveladas[50][50], bool matriz_bandeiras[50][50])
{
    int i = pos[0];
    int j = pos[1];

    if (i < 0 || i >= tam[0] || j < 0 || j >= tam[1] || matriz_reveladas[i][j])
        return true; // posicao invalida

    matriz_bandeiras[i][j] = !matriz_bandeiras[i][j];
    return false;
}
// LAURA-PAREI AQUI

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
    cout << "Abrir todas as casas seguras do semestre sem pisar em" << endl;
    cout << "nenhuma PROVA SURPRESA (as bombas do jogo)." << endl;
    cout << endl;
    cout << "COMO JOGAR?" << endl;
    cout << "A cada jogada, escolha se quer revelar um dia [R] ou marcar" << endl;
    cout << "uma suspeita com bandeira [F]. Depois, informe a linha e a" << endl;
    cout << "coluna desejadas." << endl;
    cout << endl;
    cout << "LEGENDA DO TABULEIRO:" << endl;
    cout << "  - [.] Casa fechada (pode ser aula normal ou prova surpresa)." << endl;
    cout << "  - [0] Dia tranquilo! Nenhuma prova ao redor." << endl;
    cout << "  - [1 a 8] Indica quantas provas estao escondidas ao redor." << endl;
    cout << "  - [F] BANDEIRA para voce marcar onde ha suspeita de prova e nao esquecer de estudar." << endl;
    cout << "  - [B] PROVA SURPRESA! Voce reprova na hora e perde o jogo." << endl;
    cout << endl;
    cout << "Esta pronto(a)? Vamos montar sua grade!" << endl;
    cout << endl;
}

// Imprime as opções do jogador
char imprimeOpcoes()
{
    char opc;
    cout << endl;
    cout << "[R] Para revelar um dia (e torcer para nao ter prova)" << endl;
    cout << "[F] Marcar possivel prova (bandeira)" << endl;
    cout << "[S] Sair do jogo" << endl;
    cout << "> Digite sua opcao: ";
    cin >> opc;

    while (opc != 'r' && opc != 'R' &&
           opc != 'f' && opc != 'F' &&
           opc != 's' && opc != 'S')
    {
        cout << "Opcao invalida! Digite R, F ou S: ";
        cin >> opc;
    }

    return opc;
}

// Imprime o resultado final
void imprimeResultado(bool ganhou)
{
    cout << endl;
    if (ganhou)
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
        cout << "|                XXX  PROVA SURPRESA!  XXX                     |" << endl;
        cout << "===============================================================" << endl;
        cout << "Voce abriu o dia errado e deu de cara com uma prova de" << endl;
        cout << "Algoritmos sem ter estudado nada." << endl;
        cout << endl;
        cout << "STATUS: REPROVADO(A)! Encontro marcado com o Lugao no proximo semestre." << endl;
    }
    cout << endl;
}

// Imprime o campo minado atual | DEBUG ISA - Precisa de ajustes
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
    cout << endl;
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
                cout << "Para gerar uma grade (campo minado) aleatorio informe as propriedades desejadas: " << endl;
                cout << "> Quantas semanas de aula (linhas) tera seu semestre? ";
                cin >> linhas;
                cout << "> Quantos dias de aula por semana (colunas)? "; // DEBUG sendo dias de aula por semana vai dar pra ter mais de 7 aulas por dia considerando 50 como valor maximo kkkkkk, mas pode deixar assim nao precisa fazer muito sentido nao
                cin >> colunas;
                cout << "> Quantas provas surpresa (bombas) o professor escondeu? ";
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
            cout << "Opcao invalida" << endl;
            // return 0; //DEBUG - isso finaliza o programa ao inves de pedir um comando novo
            opcao_jogar = true;
            continue;
        }

        bombas = lerCampo(matriz_bombas, nome_arquivo, linhas, colunas);
        if (bombas == -1)
        {
            // return 0; //DEBUG - isso finaliza o programa ao inves de pedir uma matriz nova
            cout << endl
                 << "[ERRO] Ocorreu algum erro na leitura/criacao da grade (campo minado)." << endl;
            opcao_jogar = true;
            continue;
        }

        // LAURA-COMECEI AQUI
        int tam[2] = {linhas, colunas};
        int pos[2];
        int cont_pos_reveladas = 0;
        bool ganhou = false, perdeu = false;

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
                perdeu = true;
                break;
            }

            cout << "> Digite qual a coluna da posicao que deseja revelar: ";
            cin >> pos[1];
            cout << "> Digite qual a linha da posicao que deseja revelar: ";
            cin >> pos[0];

            // valida antes de acessar as matrizes
            if (pos[0] < 0 || pos[0] >= linhas || pos[1] < 0 || pos[1] >= colunas)
            {
                cout << "[AVISO] Posicao invalida (fora da grade)! Digite um numero valido: " << endl;   // ISA - amiga só padronizei o cout, ta?
                continue;
            }

            if (opc == 'r' || opc == 'R')
            {
                if (matriz_bandeiras[pos[0]][pos[1]])
                {
                    cout << " [AVISO] Esse dia esta com bandeira. Tire a bandeira antes de revelar. " << endl; // ISA - amiga só padronizei o coout, ta?
                }
                else
                {
                    int novas = revelarPosicao(tam, pos, matriz_bombas, matriz_reveladas, matriz_num);
                    if (novas == -1)
                        perdeu = true;
                    else
                        cont_pos_reveladas += novas;
                }
            }
            else
            {
                if (alternarBandeira(tam, pos, matriz_reveladas, matriz_bandeiras))
                    cout << "[AVISO] Posicao invalida (fora da grade)! Digite um numero valido: " << endl;         // ISA - amiga só padronizei o coout, ta?
            }

            if (cont_pos_reveladas == linhas * colunas - bombas)
                ganhou = true;
        }

        imprimeResultado(ganhou);

        cout << endl;
        cout << "Quer encarar outro semestre?" << endl;
        cout << " [S] Sim" << endl;
        cout << " [N] Nao" << endl;
        cout << "> Digite sua opcao: " << endl;         // ISA - amiga só padronizei o coout, ta?
     
        char outra;
        cin >> outra;
        opcao_jogar = (outra == 'S' || outra == 's');
        // LAURA-PAREI AQUI

        opcao_jogar = (lerOpcao("SN") == 'S');

    } while (opcao_jogar == true);
}

/*DEBUG fazer funcao que coloca o numero de bombas proximas em cada posicao
(faz isso depois pq é mais complexo, arruma as outras coisas primeiro)*/

/*DEBUG a partir daqui é o que eu tinha feito antes,
ao decorrer do desenvolvimento das funcoes eu vou adicionando o resto das funcionalidades da main
(pra poder ir testando sem as coisas incompletas que sao usadas no final atrapalharem)

revela a posicao - laura
int funcao_6(int tam[2], int pos[2], vector<vector<bool>> matriz_bombas, vector<vector<bool>> matriz_reveladas, vector<vector<int>> matriz_num) {
    return 0;
}

//posiciona/remove uma bandeira - laura
bool funcao_8(int pos[2], vector<vector<bool>> matriz_reveladas, vector<vector<bool>> matriz_bandeiras) {
    return false;
}

int main() {
        vector<vector<int>> matriz_num;
        vector<vector<bool>> matriz_bombas;
        vector<vector<bool>> matriz_reveladas;
        vector<vector<bool>> matriz_bandeiras;

        for(int i=0; i<tam[0]; i++) { // zera todas as matrizes
            for(int j=0; j<tam[1]; j++) { // cria todas as posicoes da linha ja zerados
                matriz_num[i].push_back(0);
                matriz_bombas[i].push_back(false);
                matriz_reveladas[i].push_back(false);
                matriz_bandeiras[i].push_back(false);
            }
            //cria novas linhas
            vector<int> linha_int;
            vector<bool> linha_bool;

            matriz_num.push_back(linha_int);
            matriz_bombas.push_back(linha_bool);
            matriz_reveladas.push_back(linha_bool);
            matriz_bandeiras.push_back(linha_bool);
        }

        bombas = funcao_3(tam, matriz_bombas, nome_arquivo); // coloca as bombas nas posicoes corretas, tambem salva o numero de bombas
        funcao_4(tam, matriz_bombas, matriz_num); // coloca o numero de bombas proximas de cada posicao

        int cont_pos_reveladas = 0; // conta quantas posicoes (nao bombas) foram reveladas pro jogador
        bool ganhou = false, perdeu = false;

        while(!ganhou && !perdeu) {
            funcao_5(tam, matriz_bombas, matriz_bandeiras, matriz_reveladas, matriz_num); //imprime o campo minado para o usuario

            cout << "Digite \"R\" para revelar uma posicao" << endl;
            cout << "Digite \"F\" para posicionar uma bandeira" << endl;
            cout << "Digite \"S\" para sair do programa" << endl;

            char opc;
            cin >> opc; //DEBUG precisa de validacao
            int pos[2];

            switch(opc) {
                case 'r': // caso de revelar uma posicao ou colocar uma bandeira
                case 'R':
                case 'f':
                case 'F':
                    cout << "Digite qual a coluna da posicao desejada: ";
                    cin >> pos[1];
                    cout << "Digite qual a linha da posicao desejada: ";
                    cin >> pos[0];

                    if(opc == 'r' || opc == 'R') { // caso apenas para revelar uma posicao
                        //DEBUG adicionar uma verificacao para impedir de revelar uma posicao com bandeira
                        int novas_pos_reveladas = funcao_6(tam, pos, matriz_bombas, matriz_reveladas, matriz_num); // revela a posicao desejada e, se o numero da posicao revelada for 0, todas as posicoes ao redor (recursivamente), tambem retorna quantas posicoes foram reveladas. retorna -1 se revelar uma bomba
                        if(novas_pos_reveladas == -1) { // revelou uma bomba
                            perdeu = true;
                            break;
                        } else if(novas_pos_reveladas == 0) { // nao revelou nenhum espaco
                            //DEBUG adicionar uma mensagem ou nao?
                        } else { // revelou espaco novo (nao bomba)
                            cont_pos_reveladas += novas_pos_reveladas;
                        }
                    } else { // caso apenas para colocar/remover uma bandeira
                        if(funcao_8(pos, matriz_reveladas, matriz_bandeiras)) {
                            //DEBUG se o programa cai nesse if significa que a posicao e invalida, precisa de validacao
                        }
                    }
                break;

                case 's': // caso para quando o jogador decide sair do programa
                case 'S':
                    perdeu = true;
                    break;
                break;
            }

            if(cont_pos_reveladas == (tam[0]*tam[1]) - bombas) { //verifica se todas as posicoes nao bombas foram reveladas
                ganhou = true;
                break;
            }
        }

        funcao_7(ganhou); // imprime uma mensagem de vitoria/derrota
        //DEBUG nao precisa usar o perdeu aqui pq se ele nao ganha, ele perde. Mas o perdeu ainda e necessario antes pra saber quando sair do loop (em teoria)

        cout << "Deseja jogar novamente? (\"S\"/\"N\") ";
        char opc;
        cin >> opc;
        opcao_jogar = (opc == 'S' || opc == 's'); //DEBUG esse aqui nao precisa de mais validacao de input do que isso nao, tudo que nao for S ou s pode ser considerado como sair do programa

    } while(opcao_jogar);
}

*/

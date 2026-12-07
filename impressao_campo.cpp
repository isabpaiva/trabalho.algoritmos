#include <iostream>  // cout e cin
#include <iomanip>   // setw(), alinhamento do tabuleiro
#include <ctime>     // time()

using namespace std;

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
    cout << " [ ] Dia tranquilo! Nenhuma prova ao redor." << endl;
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
void imprimeResultado(bool ganhou, bool desistiu, int tempo_inicio)
{
    int tempo_jogo = time(0) - tempo_inicio; 
    cout << endl;
    if (desistiu)
    {
        cout << "===============================================================" << endl;
        cout << "|                      SEMESTRE TRANCADO                      |" << endl;
        cout << "===============================================================" << endl;
        cout << "Voce saiu antes do fim. Sem reprovacao, mas tambem sem ferias." << endl;
        cout << endl;
        cout << "STATUS: TRANCADO(A)." << endl;
        cout << "DURACAO DO SEMESTRE (TEMPO DE JOGO): " << tempo_jogo/60 << ":" << tempo_jogo%60 << endl;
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
        cout << "DURACAO DO SEMESTRE (TEMPO DE JOGO): " << tempo_jogo/60 << ":" << tempo_jogo%60 << endl;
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
        cout << "DURACAO DO SEMESTRE (TEMPO DE JOGO): " << tempo_jogo/60 << ":" << tempo_jogo%60 << endl;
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
                else if(matriz_num[i][j] != 0)
                {
                    cout << " " << matriz_num[i][j] << " ";
                }
                else 
                {
                    cout << " " << " " << " ";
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

// Lê e retorna um número inteiro com validação de entrada 
int leInteiro()
{
    int valor;

    while (!(cin >> valor)) 
    {
        cin.clear();
        cin.ignore(1000, '\n'); // limpa o buffer do cin
        cout << "[AVISO] Entrada inválida! Digite apenas numeros: ";
    }

    return valor;
}
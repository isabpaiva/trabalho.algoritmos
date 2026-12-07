#include <iostream>  // cout e cin
#include <cstdlib>   // rand() e srand()
#include <ctime>     // time(), semente do sorteio
#include <cstring>   // strcpy()

#include "geracao_campo.cpp"
#include "interacao_campo.cpp"
#include "impressao_campo.cpp"

using namespace std;

int main()
{
    // Quando executar o programa em momentos diferentes, ele tem sementes diferentes
    srand(time(0));

    bool opcao_jogar = false;
    char opcao_matriz;
    char nome_arquivo[100];

    int linhas = 0;
    int colunas = 0;
    int bombas = 0;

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

        switch (opcao_matriz)
        {
        case 's':
        case 'S':
            char dif;
            cout << endl;
            cout << "Escolha a dificuldade do seu semestre:" << endl;
            cout << " [F] Facil || Grade 10x10 e 8 provas" << endl;
            cout << " [M] Medio || Grade 10x10 e 15 provas" << endl;
            cout << " [D] Dificil || Grade 15x15 e 30 provas" << endl;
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
                strcpy(nome_arquivo, "campo_facil.txt");
                break;
            case 'm':
            case 'M':
                strcpy(nome_arquivo, "campo_medio.txt");
                break;
            case 'd':
            case 'D':
                strcpy(nome_arquivo, "campo_dificil.txt");
                break;
            }
            break;
        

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
                    cout << endl;
                    cout << "[AVISO] Falha na matricula! Esse calendario academico e impossivel. Tente novamente." << endl;
                    cout << endl;
                }

            } while (!campoValido(colunas, linhas, bombas));

            bombasAleatorias(bombas, linhas, colunas);
            strcpy(nome_arquivo, "campo.txt");
            break;

        default:
            cout << endl;
            cout << "[AVISO] Opcao invalida! Digite S ou N." << endl;
            opcao_jogar = true;
            continue;
        }

        linhas = getLinhasMatriz(nome_arquivo);
        colunas = getColunasMatriz(nome_arquivo);
        bombas = lerCampo(matriz_bombas, nome_arquivo);
        cout << bombas;
        if (bombas == -1)
        {
            opcao_jogar = true;
            continue;
        }

        int pos[2];
        int cont_pos_reveladas = 0;
        bool ganhou = false, perdeu = false, desistiu = false;

        // zera tudo para um jogo novo
        for (int i = 0; i < 50; i++)
            for (int j = 0; j < 50; j++)
            {
                matriz_num[i][j] = 0;
                matriz_reveladas[i][j] = false;
                matriz_bandeiras[i][j] = false;
            }

        matrizNumeros(matriz_num, matriz_bombas, linhas, colunas);

        int tempo_inicio = time(0);

        while (!ganhou && !perdeu)
        {
            imprimeCampo(linhas, colunas, bombas, matriz_bombas, matriz_bandeiras, matriz_reveladas, matriz_num);
            char opc = imprimeOpcoes();

            if (opc == 's' || opc == 'S')
            {
                desistiu = true;
                break;
            }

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
                cout << "[AVISO] Posicao invalida (fora da grade)! Tente novamente. " << endl;
                continue;
            }

            if (opc == 'r' || opc == 'R')
            {
                if (matriz_bandeiras[pos[0]][pos[1]])
                {
                    cout << endl;
                    cout << "[AVISO] Esse dia esta com bandeira. Tire a bandeira antes de revelar." << endl;
                } else {
                    int novas = revelarPosicao(linhas, colunas, pos, matriz_bombas, matriz_reveladas, matriz_bandeiras, matriz_num);
                    if (novas <= -1)
                        perdeu = true;
                    else
                        cont_pos_reveladas += novas;
                }
            }
            else
            {
                if (alternarBandeira(linhas, colunas, pos, matriz_reveladas, matriz_bandeiras)) {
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

        imprimeResultado(ganhou,desistiu,tempo_inicio);

        cout << endl;
        cout << "Quer encarar outro semestre?" << endl;
        cout << " [S] Sim" << endl;
        cout << " [N] Nao" << endl;
        cout << "> Digite sua opcao: ";         
        char outra;
        cin >> outra;

        while (outra != 'S' && outra != 's' && outra != 'N' && outra != 'n')
        {
            cout << endl;
            cout << "[AVISO] Opcao invalida! Digite S ou N: ";
            cin >> outra;
        }

        opcao_jogar = (outra == 'S' || outra == 's');

    } while (opcao_jogar == true);
}

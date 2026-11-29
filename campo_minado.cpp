#include <iostream>
#include <vector>
#include <cstdlib>//rand() e srand()
#include <ctime>
#include <fstream>
#include <string>
using namespace std;
//validar a existência do campo dinâmico
bool campoValido(int colunas,int linhas, int bombas)
{
    if(colunas>0 && linhas>0 && bombas<linhas*colunas && bombas>0 && colunas<=50 && linhas<=50)
    {
        return true;
    }
    else
    {
        return false;
    }
}
//distribuição aleatória das bombas, nesse caso para a matriz ser modificada na main, ela precisa ser passada para a função por referência
void bombasAleatorias(vector<vector<char>>&v, int bombas, int linhas, int colunas)
{
   //gerar número aleatório para a coluna e para linha que indicam a posição de cada bomba
   int distribuidas = 0;
   while(distribuidas<bombas)
   {
    int linha = rand()%linhas;//0 até linhas-1
    int coluna = rand()%colunas;//0 até colunas-1 
    if(v[linha][coluna]=='0')
    {
        v[linha][coluna] = 'P';
        distribuidas++;
    }
   }
}
void salvarCampo(const vector<vector<char>>& v)
{
    ofstream arquivo("campo.txt");
    if(!arquivo.is_open())
    {
    cout << "Erro ao abrir o arquivo!" << endl;
    return;
    }
    arquivo << v.size() << " " << v[0].size() << endl;
    for(int i = 0; i < v.size(); i++)
    {
        for(int j = 0; j < v[i].size(); j++)
        {
            arquivo << v[i][j] << " ";
        }

        arquivo << endl;
    }

    arquivo.close();
}
void lerCampo(vector<vector<char>>& v, string nome_arquivo)
{
    ifstream arquivo(nome_arquivo);
    if(!arquivo.is_open())
    {
    cout << "Erro ao abrir o arquivo!" << endl;
    return;
    }
    int linhas, colunas;
    arquivo>>linhas>>colunas;
    v = vector<vector<char>>(linhas, vector<char>(colunas, '0'));
    char caractere;
    for(int i=0; i<v.size(); i++)
    {
        for(int j=0; j<v[i].size();j++)
        {
        arquivo >> caractere; 
        v[i][j]=caractere;
        }
    }
    arquivo.close();
    
}
int main()
{   bool opcao_jogar = false;
    char opcao_matriz;
    int colunas, linhas, bombas; 
    vector<vector <char>>v;
    string nome_arquivo;


    do {
        cout << "==============================================================" << endl;
        cout << "|                  *** SEMESTRE MINADO ***                    |" << endl;
        cout << "|         Sobreviva ao periodo sem cair nas provas!           |" << endl;
        cout << "==============================================================" << endl << endl;
        cout << "Bem-vindo(a) a vida universitaria!" << endl;
        cout << "O semestre comecou e o calendario esta cheio de armadilhas." << endl;
        cout << "Seu objetivo: abrir todas as semanas seguras do semestre sem pisar em nenhuma PROVA SURPRESA (as minas do jogo)." << endl;
        cout << endl;
        cout << "COMO JOGAR:" << endl;
        cout << "- Os numeros mostram quantas provas estao escondidas ao redor." << endl;   
        cout << "- Se abrir uma casa com PROVA (*), voce pega DP na hora!  " << endl;
        cout << "- Use a bandeira (F) para marcar onde voce suspeita que tem prova e nao esquecer de estudar." << endl;
        cout << endl;
        cout << " Esta pronto(a)?" << endl;
        cout << "Vamos montar sua grade!" << endl;
        cout << "Digite \"P\" se voce deseja utilizar uma matriz pre-pronta ou digite \"N\" para gerar uma matriz aleatoria)" << endl;
        
        cin >> opcao_matriz;
        

        switch(opcao_matriz) { //DEBUG ambos casos de entrada precisao de validacao
            case 'P': // caso onde usa matriz pre-pronta
                cout << "Informe o nome do arquivo que contem a matriz pre-pronta: ";
                cin >> nome_arquivo;
                lerCampo(v, nome_arquivo); // le a matriz de bombas no arquivo
                break;

            case 'N': // caso onde usa matriz aleatoria
                srand(time(0));//quando executar o programa em momentos diferentes, ele tem sementes diferentes 
                do
                {
                cout << "Digite o numero de colunas: ";
                cin >> colunas;
                cout << "Digite o numero de linhas: ";
                cin >> linhas;
                cout << "Digite o numero de bombas: ";
                cin >> bombas;
                if(!campoValido(colunas, linhas, bombas))
                {
                    cout<<"Campo inválido! Tente novamente"<<endl;
                    cout << "Digite o numero de colunas: ";
                    cin >> colunas;
                    cout << "Digite o numero de linhas: ";
                    cin >> linhas;
                    cout << "Digite o numero de bombas: ";
                    cin >> bombas;
                }while(!campoValido(colunas, linhas, bombas));
            
                v = vector<vector <char>>(linhas, vector<char>(colunas,'0'));

                bombasAleatorias(v,bombas,linhas,colunas);
                salvarCampo(v);
                break;
                }
                //teste:
                for(int i = 0; i < v.size(); i++){
                    for(int j = 0; j < v[i].size(); j++){
                        cout << v[i][j] << " ";
                    }
                    cout << endl;
                    }
                    
                }while(opcao_jogar == true);
        }}

/*
//imprime o campo minado - isabella
void funcao_5(int tam[2], vector<vector<bool>> matriz_bombas, vector<vector<bool>> matriz_bandeiras, vector<vector<bool>> matriz_reveladas, vector<vector<int>> matriz_num) {
    return;
}

//revela a posicao - laura
int funcao_6(int tam[2], int pos[2], vector<vector<bool>> matriz_bombas, vector<vector<bool>> matriz_reveladas, vector<vector<int>> matriz_num) {
    return 0;
}

//imprime mensagem de vitoria/derrota - isabella
void funcao_7(bool ganhou) {
    return;
}

//posiciona/remove uma bandeira - laura
bool funcao_8(int pos[2], vector<vector<bool>> matriz_reveladas, vector<vector<bool>> matriz_bandeiras) {
    return false;
}

int main() {
    
        cout << "Digite \"P\" se voce deseja utilizar uma matriz pre-pronta ou digite \"N\" para gerar uma matriz aleatoria)" << endl;
        char opcao_matriz;
        cin >> opcao_matriz; //DEBUG precisa de validacao
        
        int tam[2]; // tamanho da matriz, indice 0 e equivalente ao numero de linhas e o indice 1 e equivalente ao numero de colunas
        char nome_arquivo[100];
        int bombas = 0;

        switch(opcao_matriz) { //DEBUG ambos casos de entrada precisao de validacao
            case 'p': // caso onde usa matriz pre-pronta
            case 'P':
                cout << "Informe o nome do arquivo que contem a matriz pre-pronta: ";
                cin >> nome_arquivo;
                funcao_2(tam, nome_arquivo); // le a matriz de bombas no arquivo, tambem salva o tamanho da matriz no vetor tam
            break;

            case 'n': // caso onde usa matriz aleatoria
            case 'N':
                cout << "Digite o numero de colunas: ";
                cin >> tam[1];
                cout << "Digite o numero de linhas: ";
                cin >> tam[0];
                cout << "Digite o numero de bombas: ";
                cin >> bombas;

                strcpy(nome_arquivo, "campo_minado.txt");
                funcao_1(tam, bombas, nome_arquivo); // gera uma matriz de bombas e salva ela em um arquivo, tambem salva o tamanho da matriz no vetor tam
            break;
        }
        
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
            cout << "Digite \"B\" para posicionar uma bandeira" << endl;
            cout << "Digite \"S\" para sair do programa" << endl;
            
            char opc;
            cin >> opc; //DEBUG precisa de validacao
            int pos[2];
            
            switch(opc) {
                case 'r': // caso de revelar uma posicao ou colocar uma bandeira
                case 'R':
                case 'b':
                case 'B':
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


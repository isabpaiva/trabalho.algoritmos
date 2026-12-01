#include <iostream>
#include <cstdlib>//rand() e srand()
#include <ctime>
#include <fstream>


using namespace std;

//validar a existência do campo minado, ou seja, se o tamanho da matriz e a quantidade de bombas sao validos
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

void bombasAleatorias(int bombas, int linhas, int colunas)
{
    //gerar número aleatório para a coluna e para linha que indicam a posição de cada bomba
    int distribuidas = 0;
    bool matriz_bombas[50][50]={};
    while(distribuidas<bombas)
    {
        int posLinha = rand()%linhas;
        int posColuna = rand()%colunas;
        if(matriz_bombas[posLinha][posColuna]== false)
        {
            matriz_bombas[posLinha][posColuna] = true;
            distribuidas++;
        }
    }
    salvarCampo(matriz_bombas,linhas, colunas, "campo.txt");
   
}

void salvarCampo(bool (&v)[50][50], int linhas, int colunas, char nome_arquivo)
{
    ofstream arquivo(nome_arquivo);
    if(!arquivo.is_open())
    {
    cout << "Erro ao abrir o arquivo!" << endl;
    return;
    }
    arquivo << linhas << " " << colunas << endl;
    for(int i = 0; i < v.size(); i++)
    {
        for(int j = 0; j < v[i].size(); j+=2)
        {
            arquivo << v[i][j]<<" ";
        }

        arquivo << endl;
    }

    arquivo.close();
}


void lerCampo(bool (&v)[50][50], char nome_arquivo, int &linhas, int&colunas)
{
    ifstream arquivo(nome_arquivo);
    if(!arquivo.is_open())
    {
    cout << "Erro ao abrir o arquivo!" << endl;
    return;
    }
    int linhas, colunas;
    arquivo>>linhas>>colunas;
    bool valor;
    for(int i=0; i<linhas; i++)
    {
        for(int j=0; j<colunas;j++)
        {
        arquivo >> valor; 
        v[i][j]=valor;
        }
    }
    arquivo.close();
    
}

//DEBUG - aqui estou usando bomba como B e bandeira como F, mas isso pode ser alterado depois
void imprimirIntroducao() {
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
    cout << "---------------------------------------------------------------" << endl;
    cout << "COMO JOGAR:" << endl;
    cout << "  - (.) casa fechada (pode ser aula normal ou prova surpresa)." << endl;
    cout << "  - Os numeros indicam quantas provas estao escondidas ao redor." << endl;
    cout << "  - Abriu uma PROVA (B)? Voce pega DP na hora e perde o jogo!" << endl;
    cout << "  - Use BANDEIRA (F) para marcar lugares onde tem provas suspeitas" << endl;
    cout << "    e voce nao esquecer de estudar." << endl;
    cout << "---------------------------------------------------------------" << endl;
    cout << endl;
    cout << "Esta pronto(a)? Vamos montar sua grade!" << endl;
    cout << endl;
}

//DEBUG precisa de validacao 
void imprimeOpcoes () {      

    cout << "> Digite sua opcao: ";
    cout << "[R] Para revelar um dia (e torcer para nao ter prova)" << endl;
    cout << "[B] Marcar possivel prova (bandeira)" << endl;
    cout << "[S] Sair do jogo" << endl;
    cin >> opc;

}

int main()
{   
    srand(time(0));//quando executar o programa em momentos diferentes, ele tem sementes diferentes 
    bool opcao_jogar = false;
    imprimirIntroducao();
    
    /*DEBUG - amigo acho que aqui ao inves de deseja utilizar uma grade eu colocaria um switch com as grades prontas 
    de acordo com o nível de difuldade que conversamos e uma opção de gerar a própria grade, sabe? Acha que faz sentido? 
    Prq a mim faz mais sentido do que pedir o nome do arquivo, prq o usuario n precisa saber, n? Só pra eu entender mesmo o role kkk */

    do { //loop de uso/reutilizacao do programa
        cout << "Voce deseja utilizar uma grade (campo minado) pre-pronta? (\"S\"/\"N\")" << endl;
        char opcao_matriz;
        cin >> opcao_matriz;

        char nome_arquivo[100]; 
        int bombas = 0;
        int tam[2] = {0,0}; //tamanho das matrizes/campo minado

        switch(opcao_matriz) { //DEBUG ambos casos de entrada precisao de validacao
            case 'S': // caso onde usa matriz pre-pronta
                cout << "Informe o nome do arquivo que contem a grade (campo minado) pre-pronta: ";
                cin >> nome_arquivo;
                break;

            case 'N': // caso onde usa matriz aleatoria
                int colunas, linhas, bombas;

                do {
                    cout << "Para gerar uma grade (campo minado) aleatorio informe as propriedades desejadas: " << endl;
                    cout << "Quantas semanas de aula (linhas) tera seu semestre? " ";
                    cin >> linhas;
                    cout << "Quantos dias de aula por semana (colunas)? "
                    cin >> colunas; 
                    cout << "Quantas provas surpresa (bombas) o professor escondeu? ";
                    cin >> bombas;

                    if(!campoValido(colunas, linhas, bombas)) {
                        cout << endl << "ERRO: Falha na matricula! Esse calendario academico e impossivel. Tente novamente." << endl << endl;
                    }

                } while(!campoValido(colunas, linhas, bombas));
                bombasAleatorias(bombas,linhas,colunas); 
                nome_arquivo="campo.txt"
                break;

            default:
                cout<<"Opção inválida"<<endl;
                return 0;
            }
        lerCampo(campo, nome_arquivo, linhas, colunas)  

        }
        //DEBUG teste:
        /*
        for(int i = 0; i < v.size(); i++){ 
            for(int j = 0; j < v[i].size(); j++){
                cout << v[i][j] << " ";
            }
            cout << endl;
            }
        }  
        */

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

        bombas = lerCampo(tam, matriz_bombas, nome_arquivo); //DEBUG mudar a funcao pra usar uma matriz de bool, fica mais facil sabendo o tamanho verdadeiro do campo minado (salvo em tam)
        //DEBUG fazer funcao que coloca o numero de bombas proximas em cada posicao (faz isso depois pq é mais complexo, arruma as outras coisas primeiro)

        
    } while(opcao_jogar == true);
}




//DEBUG a partir daqui é o que eu tinha feito antes, ao decorrer do desenvolvimento das funcoes eu vou adicionando o resto das funcionalidades da main (pra poder ir testando sem as coisas incompletas que sao usadas no final atrapalharem)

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


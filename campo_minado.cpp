#include <iostream>
#include <vector>
#include <cstdlib>//rand() e srand()
#include <ctime>
#include <fstream>
#include <string>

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
//DEBUG essa funcao nao deveria salvar na main por referencia, ao inves disso ela deveria salvar direto no arquivo (usando a funcao salvarCampo)
//DEBUG opcional, usar matriz de bool para representar as posicoes das bombas
void bombasAleatorias(vector<vector<char>>&v, int bombas, int linhas, int colunas)
{
    //DEBUG essa funcao deveria criar a matriz de onde as bombas vao ser colocadas dentro dela, para entao preencher-la e então salvar num arquivo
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
    //DEBUG chamar a funcao salvarCampo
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
            arquivo << v[i][j] << " "; //DEBUG opcional, caso use matriz de bool, lembra de alterar a logica de impressao no arquivo
        }

        arquivo << endl;
    }

    arquivo.close();
}

//DEBUG mudar a logica pra salvar em uma matriz de bool e nao de char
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

//DEBUG - aqui estou usando bomba como B e bandeira como F, mas isso pode ser alterado depois
void imprimirIntroducao() {
    cout << "===============================================================" << endl;
    cout << "|                  *** SEMESTRE MINADO ***                    |" << endl;
    cout << "|         Sobreviva ao periodo sem cair nas provas!           |" << endl;
    cout << "===============================================================" << endl << endl;
    cout << "Bem-vindo(a) a vida universitaria!" << endl;
    cout << "O semestre comecou e o calendario esta cheio de armadilhas." << endl;
    cout << "Seu objetivo: abrir todas as semanas seguras do semestre sem pisar em nenhuma PROVA SURPRESA (as bombas do jogo)." << endl;
    cout << endl;
    cout << "COMO JOGAR:" << endl;
    cout << "- Os numeros mostram quantas provas estao escondidas ao redor." << endl;   
    cout << "- Se abrir uma casa com PROVA (B), voce pega DP na hora!  " << endl;
    cout << "- Use a bandeira (F) para marcar onde voce suspeita que tem prova e nao esquecer de estudar." << endl;
    cout << endl;
    cout << " Esta pronto(a)?" << endl;
    cout << "Vamos montar sua grade!" << endl;
}


int main()
{   
    srand(time(0));//quando executar o programa em momentos diferentes, ele tem sementes diferentes 
    bool opcao_jogar = false;
    imprimirIntroducao();
    //vector<vector <char>>v; //DEBUG ao inves de usar isso, usa a matriz "matriz_bombas" que está agora na main, pode so remover essa linha

    do { //loop de uso/reutilizacao do programa
        cout << "Voce deseja utilizar uma matriz pre-pronta? (\"S\"/\"N\")" << endl;
        char opcao_matriz;
        cin >> opcao_matriz;

        char nome_arquivo[100]; //string nome_arquivo; //DEBUG usa char ao inves de string, ja nao era pra usar vector, vamos dar uma manerada 
        int bombas = 0;
        int tam[2] = {0,0}; //tamanho das matrizes/campo minado

        switch(opcao_matriz) { //DEBUG ambos casos de entrada precisao de validacao
            case 's':
            case 'S': // caso onde usa matriz pre-pronta
                cout << "Informe o nome do arquivo que contem a matriz pre-pronta: ";
                cin >> nome_arquivo;
                //DEBUG chama a funcao 2 - funcao que recebe o vetor "tam" e a string "nome_arquivo" e retorna o tamanho do campo minado por referencia para "tam"
                //lerCampo(v, nome_arquivo); // le a matriz de bombas no arquivo //DEBUG isso nao deveria ser feito nessa etapa do codigo, isso acontece dps, pode so remover essa linha
                break;

            case 'n':
            case 'N': // caso onde usa matriz aleatoria
                int colunas, linhas, bombas;

                do {
                    cout << "Para gerar um campo minado aleatorio informe as propriedades desejadas: " << endl;
                    cout << "Digite o numero de colunas: ";
                    cin >> colunas;
                    cout << "Digite o numero de linhas: ";
                    cin >> linhas;
                    cout << "Digite o numero de bombas: ";
                    cin >> bombas;

                    if(!campoValido(colunas, linhas, bombas)) {
                        cout << endl << "ERRO: esses valores sao invalidos, tente novamente" << endl << endl;
                    }
                } while(!campoValido(colunas, linhas, bombas));

                tam[0] = colunas;
                tam[1] = linhas;

                bombasAleatorias(v,bombas,linhas,colunas); //DEBUG essa funcao nao precisa receber a matriz de bombas para criar ela, ja que o valor criado nao vai ser retornado por referencia, e sim salvo num arquivo
                //salvarCampo(v); //DEBUG nao e mais necessario usar essa funcao na main, pode so remover essa linha
            break;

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


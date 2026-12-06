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

// Revela a posicao escolhida e, se nao tiver bomba ao redor, abre os vizinhos automaticamente. 
// Retorna quantas casas abriu, ou -1 se for bomba
int revelarPosicao(int linhas, int colunas, int pos[2], bool matriz_bombas[50][50], bool matriz_reveladas[50][50], bool matriz_bandeiras[50][50], int matriz_num[50][50])
{
    int i = pos[0];
    int j = pos[1];

    // fora do tabuleiro ou ja revelada
    if (i < 0 || i >= linhas || j < 0 || j >= colunas)
        return 0;

    int cont_bandeiras = 0;
    if(matriz_reveladas[i][j])
    {
        for (int a = -1; a <= 1; a++)
        {
            for (int b = -1; b <= 1; b++)
            {
                if(matriz_bandeiras[i + a][j + b])
                    cont_bandeiras++;
            }
        }
    }
    bool revelar_vizinhos = matriz_reveladas[i][j] && (matriz_num[i][j] != 0) && (cont_bandeiras == matriz_num[i][j]);

    if (matriz_bombas[i][j])
        return -linhas * colunas - 1;

    int total;
    if(matriz_reveladas[i][j])
        total = 0;
    else
        total = 1;

    matriz_reveladas[i][j] = true;

    // se nao tem bomba ao redor, revela os vizinhos
    if (matriz_num[i][j] == 0 || revelar_vizinhos)
    {
        for (int a = -1; a <= 1; a++)
        {
            for (int b = -1; b <= 1; b++)
            {
                int novo[2] = {i + a, j + b};
                if(!matriz_reveladas[novo[0]][novo[1]] && !matriz_bandeiras[novo[0]][novo[1]])
                    total += revelarPosicao(linhas, colunas, novo, matriz_bombas, matriz_reveladas, matriz_bandeiras, matriz_num);
            }
        }
    }
    return total;
}

// Coloca ou tira a bandeira da posicao. Retorna true se a posicao nao puder receber bandeira
bool alternarBandeira(int linhas, int colunas, int pos[2], bool matriz_reveladas[50][50], bool matriz_bandeiras[50][50])
{
    int i = pos[0];
    int j = pos[1];

    if (i < 0 || i >= linhas || j < 0 || j >= colunas || matriz_reveladas[i][j])
        return true; // posicao invalida

    matriz_bandeiras[i][j] = !matriz_bandeiras[i][j];
    return false;
}
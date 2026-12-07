// Revela a posicao escolhida e, se nao tiver bomba ao redor, abre os vizinhos automaticamente. 
// Retorna quantas casas abriu, ou -1 se for bomba
int revelarPosicao(int linhas, int colunas, int pos[2], bool matriz_bombas[50][50], bool matriz_reveladas[50][50], int matriz_num[50][50])
{
    int i = pos[0];
    int j = pos[1];

    // fora do tabuleiro ou ja revelada
    if (i < 0 || i >= linhas || j < 0 || j >= colunas || matriz_reveladas[i][j])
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
                total += revelarPosicao(linhas, colunas, novo, matriz_bombas, matriz_reveladas, matriz_num);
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
#include <iostream>
#include <stdlib.h>
#include <time.h>

using namespace std;

int main()
{
    int matrizPrincipal[4][4] = {
        {1, 1, 2, 2},
        {3, 3, 4, 4},
        {5, 5, 6, 6},
        {7, 7, 8, 8}
    };

    int matrizGabarito[4][4];
    int matrizJogo[4][4];
    int valores[16];

    int i, j, k;

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            matrizJogo[i][j] = 0;
        }
    }

    srand(time(NULL));

    int pos_sorteada, temp;
    int adjacente, lin_a, col_a, lin_b, col_b, encontrados;

    adjacente = 1;
    while (adjacente == 1)
    {
        k = 0;
        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 4; j++)
            {
                valores[k] = matrizPrincipal[i][j];
                k = k + 1;
            }
        }

        for (i = 15; i > 0; i--)
        {
            pos_sorteada = rand() % (i + 1);
            temp = valores[i];
            valores[i] = valores[pos_sorteada];
            valores[pos_sorteada] = temp;
        }

        k = 0;
        for (i = 0; i < 4; i++)
        {
            for (j = 0; j < 4; j++)
            {
                matrizGabarito[i][j] = valores[k];
                k = k + 1;
            }
        }

        adjacente = 0;
        int n;
        for (n = 1; n <= 8; n++)
        {
            encontrados = 0;
            lin_a = 0; col_a = 0; lin_b = 0; col_b = 0;
            for (i = 0; i < 4; i++)
            {
                for (j = 0; j < 4; j++)
                {
                    if (matrizGabarito[i][j] == n)
                    {
                        if (encontrados == 0)
                        {
                            lin_a = i;
                            col_a = j;
                        }
                        else
                        {
                            lin_b = i;
                            col_b = j;
                        }
                        encontrados = encontrados + 1;
                    }
                }
            }

            int dlin = lin_a - lin_b;
            int dcol = col_a - col_b;
            if (dlin < 0) dlin = -dlin;
            if (dcol < 0) dcol = -dcol;

            if (dlin <= 1 && dcol <= 1)
            {
                adjacente = 1;
            }
        }
    }

    int jogadas = 0;
    int pares = 0;
    int maxJogadas = 24;
    int totalPares = 8;

    int lin1, col1, lin2, col2;
    int valido;
    int opcaoInicio;

    valido = 0;
    while (valido == 0)
    {
        cout<<"====================================================="<<endl;
        cout<<"                 JOGO DA MEMORIA"<<endl;
        cout<<"====================================================="<<endl;
        cout<<"Matriz 4x4 - 8 pares para descobrir."<<endl;
        cout<<"Voce tem no maximo "<<maxJogadas<<" jogadas."<<endl;
        cout<<"Digite 1 para comecar o jogo: ";
        cin>>opcaoInicio;

        if (opcaoInicio == 1)
        {
            valido = 1;
        }
        else
        {
            cout<<"Opcao invalida. Digite 1 para comecar."<<endl;
        }
    }

    while (jogadas < maxJogadas && pares < totalPares)
    {
        cout<<endl;
        cout<<"====================================================="<<endl;
        cout<<"Jogadas realizadas: "<<jogadas<<" / "<<maxJogadas<<endl;
        cout<<"Pares encontrados : "<<pares<<" / "<<totalPares<<endl;
        cout<<"====================================================="<<endl;

        cout<<endl<<"Tabuleiro atual:"<<endl<<endl;
        cout<<"      Col1  Col2  Col3  Col4"<<endl;
        for (i = 0; i < 4; i++)
        {
            cout<<"Lin"<<(i + 1)<<"  ";
            for (j = 0; j < 4; j++)
            {
                if (matrizJogo[i][j] == 0)
                {
                    cout<<"  *   ";
                }
                else
                {
                    cout<<"  "<<matrizJogo[i][j]<<"   ";
                }
            }
            cout<<endl;
        }
        cout<<endl;

        valido = 0;
        while (valido == 0)
        {
            cout<<"Informe a COLUNA da primeira peca (1 a 4): ";
            cin>>col1;
            cout<<"Informe a LINHA da primeira peca (1 a 4): ";
            cin>>lin1;
            lin1 = lin1 - 1;
            col1 = col1 - 1;

            if (lin1 < 0 || lin1 > 3 || col1 < 0 || col1 > 3)
            {
                cout<<"Posicao invalida! Tente novamente."<<endl;
            }
            else if (matrizJogo[lin1][col1] != 0)
            {
                cout<<"Essa posicao ja foi descoberta! Escolha outra."<<endl;
            }
            else
            {
                valido = 1;
            }
        }

        cout<<"Peca virada: "<<matrizGabarito[lin1][col1]<<endl;

        valido = 0;
        while (valido == 0)
        {
            cout<<"Informe a COLUNA da segunda peca (1 a 4): ";
            cin>>col2;
            cout<<"Informe a LINHA da segunda peca (1 a 4): ";
            cin>>lin2;
            lin2 = lin2 - 1;
            col2 = col2 - 1;

            if (lin2 < 0 || lin2 > 3 || col2 < 0 || col2 > 3)
            {
                cout<<"Posicao invalida! Tente novamente."<<endl;
            }
            else if (matrizJogo[lin2][col2] != 0)
            {
                cout<<"Essa posicao ja foi descoberta! Escolha outra."<<endl;
            }
            else if (lin2 == lin1 && col2 == col1)
            {
                cout<<"Escolha uma posicao diferente da primeira!"<<endl;
            }
            else
            {
                valido = 1;
            }
        }

        cout<<"Peca virada: "<<matrizGabarito[lin2][col2]<<endl;

        if (matrizGabarito[lin1][col1] == matrizGabarito[lin2][col2])
        {
            cout<<endl<<">>> JOGADA OK <<<"<<endl;
            matrizJogo[lin1][col1] = matrizGabarito[lin1][col1];
            matrizJogo[lin2][col2] = matrizGabarito[lin2][col2];
            pares = pares + 1;
        }
        else
        {
            cout<<endl<<">>> JOGADA NAO OK <<<"<<endl;
        }

        jogadas = jogadas + 1;
    }

    cout<<endl;
    cout<<"====================================================="<<endl;
    cout<<"                 FIM DE JOGO"<<endl;
    cout<<"====================================================="<<endl;
    cout<<"Jogadas realizadas: "<<jogadas<<" / "<<maxJogadas<<endl;
    cout<<"Pares encontrados : "<<pares<<" / "<<totalPares<<endl;
    cout<<"====================================================="<<endl;

    cout<<endl<<"Tabuleiro final:"<<endl<<endl;
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            if (matrizJogo[i][j] == 0)
            {
                cout<<" *  ";
            }
            else
            {
                cout<<" "<<matrizJogo[i][j]<<"  ";
            }
        }
        cout<<endl;
    }

    cout<<endl;
    if (pares == totalPares)
    {
        cout<<"PARABENS! Voce descobriu todos os pares. VOCE VENCEU!"<<endl;
    }
    else
    {
        cout<<"Suas jogadas se esgotaram antes de descobrir todos os pares."<<endl;
        cout<<"VOCE PERDEU!"<<endl;
    }
    cout<<"====================================================="<<endl;

    return 0;
}
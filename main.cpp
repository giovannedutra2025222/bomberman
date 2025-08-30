#include <iostream>
#include <windows.h>
#include <conio.h>

using namespace std;

int main()
{
        ///ALERTA: NAO MODIFICAR O TRECHO DE CODIGO, A SEGUIR.
        //INICIO: COMANDOS PARA QUE O CURSOR NAO FIQUE PISCANDO NA TELA
        HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO     cursorInfo;
        GetConsoleCursorInfo(out, &cursorInfo);
        cursorInfo.bVisible = false; // set the cursor visibility
        SetConsoleCursorInfo(out, &cursorInfo);
        //FIM: COMANDOS PARA QUE O CURSOR NAO FIQUE PISCANDO NA TELA
        //INICIO: COMANDOS PARA REPOSICIONAR O CURSOR NO INICIO DA TELA
        short int CX=0, CY=0;
        COORD coord;
        coord.X = CX;
        coord.Y = CY;
        //FIM: COMANDOS PARA REPOSICIONAR O `CURSOR NO INICIO DA TELA
    ///ALERTA: NAO MODIFICAR O TRECHO DE CODIGO, ACIMA.

    int m[11][21] = {
        1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
        1,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,1,
        1,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,1,
        1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,0,0,1,
        1,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,1,
        1,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        1,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,5,0,1,
        1,0,0,0,0,0,0,0,0,0,0,4,0,0,0,0,0,0,0,0,1,
        1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
    };

    //Posicao inicial do personagem no console
    int x=5, y=5;
    //Variavel para tecla precionada
    char tecla;
    //Variaveis bomba
    bool bombaAtiva = false;
    int bx = -1, by = -1;
    DWORD tempoBomba = 0;
    //Variaveis explosao
    bool explosaoAtiva = false;
    DWORD tempoExplosao = 0;

    bool game = true;
    bool vitoria = false;

    while(game){
        ///Posiciona a escrita no iicio do console
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);


        ///Imprime o jogo: mapa e personagem.
        for(int i=0;i<11;i++){
            for(int j=0;j<21;j++){
                if(i==x && j==y){
                    cout << "f";
                } else {
                    switch (m[i][j]){
                        case 0: cout<<" "; break; //caminho
                        case 1: cout<<char(219); break; //parede
                        case 2: cout << "@"; break;       // bomba
                        case 3: cout << "*"; break; // explosao
                        case 4: cout << "#"; break; // inimigo
                        case 5: cout<<char(219); break; //parede detonavel
                        //default: cout<<"-"; //erro
                    } //fim switch
                }
            }
            cout<<"\n";
        } //fim for mapa

        bool temInimigo = false;

        for (int i = 0; i < 11 && !temInimigo; i++) {
            for (int j = 0; j < 21; j++) {
                if (m[i][j] == 4) {
                    temInimigo = true;   // achou inimigo
                    break;               // sai do loop interno
                }
            }
        }

        if (!temInimigo) {
            game = false;
            vitoria = true;
        }

        //morte mesma pos
        if (m[x][y] == 3 || m[x][y] == 4){
            game = false;
            vitoria = false;
        }

        //cima morte
        int px_temp = x-1;
        if(m[px_temp][y] == 4){
            game = false;
            vitoria = false;
        }
        //baixo morte
        px_temp = x+1;
        if(m[px_temp][y] == 4){
            game = false;
            vitoria = false;
        }
        //esquerda morte
        int py_temp = y-1;
        if(m[x][py_temp] == 4){
            game = false;
            vitoria = false;
        }
        //direita morte
        py_temp = y+1;
        if(m[x][py_temp] == 4){
            game = false;
            vitoria = false;
        }

        if (bombaAtiva) {
            DWORD agora = GetTickCount();
            if (agora - tempoBomba > 2000) { // 2s
                // apagar a bomba e adicionar * para explosao
                m[bx][by] = 3; // *
                int bx_temp = bx-1;
                if (m[bx_temp][by] != 1) {
                    m[bx_temp][by] = 3;
                }
                bx_temp = bx-2;
                if (m[bx_temp][by] != 1) {
                    m[bx_temp][by] = 3;
                }
                bx_temp = bx+1;
                if (m[bx_temp][by] != 1) {
                    m[bx_temp][by] = 3;
                }
                bx_temp = bx+2;
                if (m[bx_temp][by] != 1) {
                    m[bx_temp][by] = 3;
                }
                int by_temp = by-1;
                if (m[bx][by_temp] != 1) {
                    m[bx][by_temp] = 3;
                }
                by_temp = by-2;
                if (m[bx][by_temp] != 1) {
                    m[bx][by_temp] = 3;
                }
                by_temp = by+1;
                if (m[bx][by_temp] != 1) {
                    m[bx][by_temp] = 3;
                }
                by_temp = by+2;
                if (m[bx][by_temp] != 1) {
                    m[bx][by_temp] = 3;
                }

                bombaAtiva = false;
                explosaoAtiva = true;
                tempoExplosao = GetTickCount();
            }
        }

        // desativa explosao removendo os * se ja tiverem passado 0,5s
        if (explosaoAtiva) {
            DWORD agora = GetTickCount();
            if (agora - tempoExplosao > 500) {
                for(int i=0;i<11;i++) {
                    for(int j=0;j<21;j++) {
                        if (m[i][j] == 3) {
                            m[i][j] = 0;
                        }
                    }
                }
            }
        }

        ///executa os movimentos
         if ( _kbhit() ){
            tecla = getch();

            switch(tecla)
            {
                case 72: case 'w': {
                    ///cima
                    int temp = x - 1; // 1 10
                    if (m[temp][y] != 1 && m[temp][y] != 5){
                        x--;
                    }
                    break;
                }
                case 80: case 's': {
                    ///baixo
                    int temp = x + 1;
                    if (m[temp][y] != 1 && m[temp][y] != 5){
                        x++;
                    }
                    break;
                }
                case 75:case 'a': {
                    ///esquerda
                    int temp = y - 1;
                    if (m[x][temp] != 1 && m[x][temp] != 5){
                        y--;
                    }
                    break;
                }
                case 77: case 'd': {
                    ///direita
                    int temp = y + 1;
                    if (m[x][temp] != 1 && m[x][temp] != 5){
                        y++;
                    }
                    break;
                }
                case 122: {
                    if (!bombaAtiva) {
                        bx = x;
                        by = y;
                        tempoBomba = GetTickCount(); // salva tempo em ms
                        bombaAtiva = true;
                        m[x][y] = 2;
                    }
                    break;
                }
            }
         }


    } //fim do laco do jogo

    while(!game && !vitoria) {
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        cout << "GAME OVER!";
    }

    while(!game && vitoria) {
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        cout << "GANHOU, PARABENS!";
    }

    return 0;
} //fim main
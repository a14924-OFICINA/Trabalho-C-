#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

const int LARGURA = 50;
const int ALTURA = 20;
const int PONTOS_VITORIA = 5;
string nomeJogador1;
void ocultarCursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);
}

void moverCursor(int x, int y) {
    COORD coord = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

int escolherDificuldade() {
    system("cls");
    cout << "=========================================\n";
    cout << "               PONG C++                  \n";
    cout << "=========================================\n\n";
    cout << "Qual o teu nome: ";
    cin >> nomeJogador1;
    cout << "Escolhe a dificuldade da IA:\n";
    cout << "1 - Facil\n";
    cout << "2 - Medio\n";
    cout << "3 - Dificil\n";
    cout << "4 - Huss Huss (Extremo)\n\n";
    cout << "Opcao: ";

    while (true) {
        char op = _getch();
        if (op == '1') return 3; // Facil
        if (op == '2') return 2; // Medio
        if (op == '3') return 1; // Dificil
        if (op == '4') return 0; // Huss Huss (codigo 0 para modo extremo)
    }
}

int main() {
    ocultarCursor();
    bool jogarNovamente = true;

    while (jogarNovamente) {
        int nivelIA = escolherDificuldade();
        system("cls");

        int raquete1Y = ALTURA / 2 - 2;
        int raquete2Y = ALTURA / 2 - 2;
        const int tamanhoRaquete = 4;
        const int velocidadeRaquete = 2;

        int bolaX = LARGURA / 2;
        int bolaY = ALTURA / 2;
        int dirX = -1;
        int dirY = 1;

        int pontos1 = 0;
        int pontos2 = 0;
        int contadorIA = 0;
        int velocidadeJogo = 46;

        while (pontos1 < PONTOS_VITORIA && pontos2 < PONTOS_VITORIA) {
            // Controlo instantaneo do Jogador
            if (GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState(VK_UP) & 0x8000) {
                raquete1Y -= velocidadeRaquete;
                if (raquete1Y < 1) raquete1Y = 1;
            }
            if (GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState(VK_DOWN) & 0x8000) {
                raquete1Y += velocidadeRaquete;
                if (raquete1Y + tamanhoRaquete > ALTURA - 1) {
                    raquete1Y = ALTURA - 1 - tamanhoRaquete;
                }
            }
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
                return 0;
            }

            // Movimento da IA
            contadorIA++;
            int centroRaqueteIA = raquete2Y + (tamanhoRaquete / 2);

            if (nivelIA == 0) {
                // MODO HUSS HUSS: Persegue a bola o tempo todo e move-se 2 linhas por frame
                if (centroRaqueteIA < bolaY) {
                    raquete2Y += 2;
                    velocidadeJogo = 10;
                    if (raquete2Y + tamanhoRaquete > ALTURA - 1) {
                        raquete2Y = ALTURA - 1 - tamanhoRaquete;
                    }
                } else if (centroRaqueteIA > bolaY) {
                    raquete2Y -= 2;
                    if (raquete2Y < 1) raquete2Y = 1;
                }
            } else {
                // Modos normais (Facil, Medio, Dificil)
                if (dirX > 0 && contadorIA % nivelIA == 0) {
                    if (centroRaqueteIA < bolaY && raquete2Y + tamanhoRaquete < ALTURA - 1) {
                        raquete2Y++;
                    } else if (centroRaqueteIA > bolaY && raquete2Y > 1) {
                        raquete2Y--;
                    }
                }
            }

            // Movimento da bola
            bolaX += dirX;
            bolaY += dirY;

            // Colisao com topo e fundo
            if (bolaY <= 1 || bolaY >= ALTURA - 2) {
                dirY *= -1;
            }

            // Colisao com a raquete do Jogador
            if (bolaX == 3 && bolaY >= raquete1Y && bolaY < raquete1Y + tamanhoRaquete) {
                dirX = 1;
                if (velocidadeJogo > 25) velocidadeJogo -= 3;
            }

            // Colisao com a raquete da IA
            if (bolaX == LARGURA - 4 && bolaY >= raquete2Y && bolaY < raquete2Y + tamanhoRaquete) {
                dirX = -1;
                if (velocidadeJogo > 25) velocidadeJogo -= 3;
            }

            // Pontuacao
            if (bolaX <= 0) {
                pontos2++;
                bolaX = LARGURA / 2;
                bolaY = ALTURA / 2;
                dirX = 1;
                velocidadeJogo = 46;
            }

            if (bolaX >= LARGURA - 1) {
                pontos1++;
                bolaX = LARGURA / 2;
                bolaY = ALTURA / 2;
                dirX = -1;
                velocidadeJogo = 46;
            }

            // Desenhar ecra
            moverCursor(0, 0);
            cout << nomeJogador1 << ": "<< pontos1 << "   |   IA: " << pontos2 << "   (Primeiro a " << PONTOS_VITORIA << ")\n";

            for (int y = 0; y < ALTURA; y++) {
                for (int x = 0; x < LARGURA; x++) {
                    if (y == 0 || y == ALTURA - 1) {
                        cout << "#";
                    } else if (x == 0 || x == LARGURA - 1) {
                        cout << "|";
                    } else if (x == bolaX && y == bolaY) {
                        cout << "O";
                    } else if (x == 2 && y >= raquete1Y && y < raquete1Y + tamanhoRaquete) {
                        cout << "]";
                    } else if (x == LARGURA - 3 && y >= raquete2Y && y < raquete2Y + tamanhoRaquete) {
                        cout << "[";
                    } else {
                        cout << " ";
                    }
                }
                cout << "\n";
            }

            Sleep(velocidadeJogo);
        }

        // Limpa o buffer do teclado antes do menu final
        while (_kbhit()) _getch();

        // Ecra de Fim de Jogo
        system("cls");
        cout << "=========================================\n";
        if (pontos1 == PONTOS_VITORIA) {
            cout << "          PARABENS! VENCESTE!            \n";
        } else {
            cout << "           A IA VENCEU O JOGO!           \n";
        }
        cout << "        Resultado Final: " << pontos1 << " - " << pontos2 << "\n";
        cout << "=========================================\n\n";
        cout << "Queres jogar novamente? (S/N): ";

        while (true) {
            char resp = _getch();
            if (resp == 's' || resp == 'S') {
                jogarNovamente = true;
                break;
            } else if (resp == 'n' || resp == 'N' || resp == 27) {
                jogarNovamente = false;
                break;
            }
        }
    }

    return 0;
}

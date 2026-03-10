#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

#define FILAS 10
#define COLUMNAS 10

enum EstadoJuego{
    MENU,
    JUGANDO,
    INSTRUCCIONES,
    SALIR
};

void mostrarMapa(char mapa[FILAS][COLUMNAS]){
    
    for(int i=0;i<FILAS;i++){
        for(int j=0;j<COLUMNAS;j++){
            printf("%c ", mapa[i][j]);
        }
        printf("\n");
    }
}

void inicializarMapa(char mapa[FILAS][COLUMNAS]){

    char temp[FILAS][COLUMNAS] = {
        {'#','#','#','#','#','#','#','#','#','#'},
        {'#','P',' ',' ','#',' ',' ',' ',' ','#'},
        {'#',' ','#',' ','#',' ','#','#',' ','#'},
        {'#',' ','#',' ',' ',' ',' ','#',' ','#'},
        {'#',' ','#','#','#','#',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ',' ','#'},
        {'#','#','#','#',' ','#','#','#',' ','#'},
        {'#',' ',' ','#',' ',' ',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ','M','#'},
        {'#','#','#','#','#','#','#','#','#','#'}
    };

    for(int i=0;i<FILAS;i++){
        for(int j=0;j<COLUMNAS;j++){
            mapa[i][j] = temp[i][j];
        }
    }
}

void mostrarHUD(int x,int y,char tecla,int choques){

    printf("\n---------------------------------\n");
    printf("POSICION: X=%d Y=%d\n",x,y);
    printf("ULTIMA TECLA: %c\n",tecla);
    printf("CHOQUES CON PARED: %d\n",choques);
    printf("---------------------------------\n");
}

void mostrarMenu(){

    printf("\n===== MENU PRINCIPAL =====\n");
    printf("1. Iniciar Juego\n");
    printf("2. Instrucciones\n");
    printf("3. Salir\n");
    printf("Selecciona una opcion: ");
}

void mostrarInstrucciones(){

    printf("\n===== INSTRUCCIONES =====\n");
    printf("Mover al jugador P hasta la meta M.\n");
    printf("Controles:\n");
    printf("W = Arriba\n");
    printf("S = Abajo\n");
    printf("A = Izquierda\n");
    printf("D = Derecha\n");
    printf("Q = Volver al menu\n");
    printf("\nPresiona cualquier tecla para volver...\n");

    _getch();
}

int main(){

    char mapa[FILAS][COLUMNAS];
    int jugadorX = 1;
    int jugadorY = 1;

    int choques = 0;

    char tecla='-';

    enum EstadoJuego estado = MENU;

    while(estado != SALIR){

        if(estado == MENU){

            system("cls");
            mostrarMenu();

            char opcion = _getch();

            if(opcion=='1'){
                inicializarMapa(mapa);
                jugadorX=1;
                jugadorY=1;
                choques=0;
                estado = JUGANDO;
            }
            else if(opcion=='2'){
                estado = INSTRUCCIONES;
            }
            else if(opcion=='3'){
                estado = SALIR;
            }
            else{
                printf("\nOpcion no valida\n");
                _getch();
            }
        }

        else if(estado == INSTRUCCIONES){

            system("cls");
            mostrarInstrucciones();
            estado = MENU;
        }

        else if(estado == JUGANDO){

            system("cls");

            mostrarMapa(mapa);
            mostrarHUD(jugadorX,jugadorY,tecla,choques);

            printf("\nMover (W A S D) | Q=Menu\n");

            tecla = _getch();

            int nuevaX = jugadorX;
            int nuevaY = jugadorY;

            if(tecla=='w' || tecla=='W'){
                nuevaX--;
            }
            else if(tecla=='s' || tecla=='S'){
                nuevaX++;
            }
            else if(tecla=='a' || tecla=='A'){
                nuevaY--;
            }
            else if(tecla=='d' || tecla=='D'){
                nuevaY++;
            }
            else if(tecla=='q' || tecla=='Q'){

                printf("\nSeguro que quieres salir al menu? (S/N)\n");
                char confirm=_getch();

                if(confirm=='s' || confirm=='S'){
                    estado = MENU;
                }

                continue;
            }
            else{
                printf("\nComando no valido\n");
                _getch();
                continue;
            }

            if(mapa[nuevaX][nuevaY] == '#'){
                choques++;
                printf("\nHas chocado contra una pared!\n");
                _getch();
                continue;
            }

            if(mapa[nuevaX][nuevaY] == 'M'){

                mapa[jugadorX][jugadorY]=' ';
                jugadorX=nuevaX;
                jugadorY=nuevaY;
                mapa[jugadorX][jugadorY]='P';

                system("cls");
                mostrarMapa(mapa);

                printf("\nFELICIDADES, GANASTE!\n");
                printf("Choques totales: %d\n",choques);

                printf("\nPresiona cualquier tecla para volver al menu...");
                _getch();

                estado = MENU;
                continue;
            }

            mapa[jugadorX][jugadorY]=' ';
            jugadorX=nuevaX;
            jugadorY=nuevaY;
            mapa[jugadorX][jugadorY]='P';
        }
    }

    printf("\nGracias por jugar!\n");

    return 0;
}
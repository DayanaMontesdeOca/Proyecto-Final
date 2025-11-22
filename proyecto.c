/*DAYANA MONSERRAT RIVERA MONTES DE OCA
PROYECTO FINAL LABORATORIO*/

#include <stdio.h>

#define oyentes 100     
//DEFINO UNA CONSTANTE QUE REPRESENTA EL MAXIMO DE OYENTES
#define canciones 10    
//DEFINO UNA CONSTANTE QUE REPRESENTA EL TOTAL DE CANCIONES

//DECLARO LOS PROTOTIPOS DE LAS FUNCIONES 
int datos(int matriz[][3]);
void suma(int matriz[][3], int n, int puntosCanciones[]);
int ganador1(int puntosCanciones[]);  
int ganador2(int puntosCanciones[], int prim);
void calcular(int matriz[][3], int n, int prim, int segun, int puntosOyentes[]);
int funGanador(int puntosOyentes[], int n);

////////////////////////////////////////////////////////////////////////////////////////////////////////


int main() 
  {
      int matriz[oyentes][3];    //DECLARO UNA MATRIZ DE ENTEROS oyentes QUE TENDRÁ 3 ELEMENTOS
      int puntosCanciones[canciones] = {0};   //DECLARO UN ARREGLO DE ENTEROS QUE GUARDA LOS PUNTOS DE LAS CANCIONES
      int puntosOyentes[oyentes] = {0};       //DECLARO UN ARREGLO DE ENTEROS QUE GUARDA LOS PUNTOS DE LOS OYENTES

      int n = 0;  //DECLARO A n COMO ENTERO E IGUAL A CERO, GUARDARA LA CANTIDAD DE OYENTES
      int prim = 0;  //DECLARO prim COMO ENTERO E IGUAL A CERO, INDICE DE LA PRIMERA CANCIÓN GANADORA
      int segun = 0;  //DECLARO segun COMO ENTERO E IGUAL A CERO, INDICE DE LA SEGUNDA CANCIÓN GANADORA
      int ganador = 0;//DECLARO ganador COMO ENTERO E IGUAL A CERO, GUARDARÁ EL OYENTE GANADOR

      n = datos(matriz);  //LLAMO A LA FUNCIÓN QUE CAPTURA LOS VOTOS
      suma(matriz, n, puntosCanciones);   //SUMA LOS PUNTOS A CADA CANCIÓN
      prim = ganador1(puntosCanciones);   //DETERMINA LA PRIMERA CANCIÓN GANADORA SIN PUNTEROS
      segun = ganador2(puntosCanciones, prim);   //DETERMINA LA SEGUNDA CANCIÓN GANADORA SIN PUNTEROS
      calcular(matriz, n, prim, segun, puntosOyentes);  //CALCULA LOS PUNTOS DE CADA OYENTE
      ganador = funGanador(puntosOyentes, n);  //OBTIENE AL OYENTE GANADOR

      printf("\n... RESULTADOS ...\n\n\n");
      printf("Puntos Totales de las canciones:\n\n");
     
      for(int i=0; i<canciones; i++) //SI EL INDICE ES MENOR A canciones VA A ENTRAR A UN CICLO FOR
        {
            printf("Cancion %d: %d\n", i, puntosCanciones[i]); //IMPRIMO LOS PUNTOS DE CADA CANCIÓN
        }
    
      printf("\nPRIMERA CANCION GANADORA: %d\n", prim);   //IMPRIME LA PRIMERA CANCIÓN GANADORA
      printf("SEGUNDA CANCION GANADORA: %d\n", segun);    //IMPRIME LA SEGUNDA CANCIÓN GANADORA
      printf("\nPuntos Totales de los oyentes:\n");
     
      for(int i=0; i<n; i++) //SI EL INDICE ES MENOR A n VA A ENTRAR A UN CICLO FOR
        {
            printf("Oyente %d: %d\n", i, puntosOyentes[i]);   //IMPRIME LOS PUNTOS DE CADA OYENTE
        }

      printf("\nEl Oyente Ganador es el número:: %d\n", ganador);  //IMPRIME EL OYENTE GANADOR
      return 0;
  }

////////////////////////////////////////////////////////////////////////////////////////////////////////


int datos(int matriz[][3]) 
  {
      int i=0;  //CONTADOR QUE INDICA CUÁNTOS OYENTES SE HAN REGISTRADO
      int x, y, z; //VARIABLES PARA GUARDAR LOS 3 VOTOS DE UN OYENTE

      printf("...Ingresa los votos separados por un espacio de las 3 canciones (c1 c2 c3) \n");
      printf("e ingresa -1 en el primer voto para finalizar las lecturas de los votos...\n\n");

      while(i<oyentes) //SE REPITE MIENTRAS NO SE EXCEDA EL LIMITE DE OYENTES
        {   
            printf("Oyente %d: ", i);
            scanf("%d %d %d", &x, &y, &z);   //SE LEEN LOS 3 VOTOS
        
          if(x==-1) //SI EL PRIMER VOTO ES -1 SIGNIFICA QUE YA LEERA MAS OYENTES
            {  
                break;
            }

          if (!(0 <= x && x < canciones && 0 <= y && y < canciones && 0 <= z && z < canciones)) //SI ALGUN VOTO NO ES VALIDO, SE IMPRIME QUE ESTA FUERA DEL RANGO
            {
                printf("\nUNO DE LOS VALORES ESTA FUERA DEL RANGO\n\n");
                continue;
            }
          
          matriz[i][0] = x; //GUARDO EL PRIMER VOTO EN LA MATRIZ
          matriz[i][1] = y; //GUARDO EL SEGUNDO VOTO
          matriz[i][2] = z; //GUARDO EL TERCER VOTO
          i++; //AUMENTO EL CONTADOR DE OYENTES EN UNO
       }
    return i; //RETORNO LA CANTIDAD OYENTES TOTALES
}

////////////////////////////////////////////////////////////////////////////////////////////////////////


void suma(int matriz[][3], int n, int puntosCanciones[]) 
  {
      for(int i=0; i<n; i++) //SI EL INDICE ES MENOR A n VA A ENTRAR A UN CICLO FOR
        {  
            int c1 = matriz[i][0];   //CANCION QUE EL OYENTE PUSO EN PRIMER LUGAR
            int c2 = matriz[i][1];   //CANCION QUE EL OYENTE PUSO EN SEGUNDO LUGAR
            int c3 = matriz[i][2];   //CANCION QUE EL OYENTE PUSO EN TERCER LUGAR
            puntosCanciones[c1] = puntosCanciones[c1] + 3; //PRIMER LUGAR = 3 PUNTOS
            puntosCanciones[c2] = puntosCanciones[c2] + 2; //SEGUNDO LUGAR = 2 PUNTOS
            puntosCanciones[c3] = puntosCanciones[c3] + 1; //TERCER LUGAR = 1 PUNTO
        }  
  }

////////////////////////////////////////////////////////////////////////////////////////////////////////


int ganador1(int puntosCanciones[]) // PRIMERA CANCIÓN GANADORA
  {
      int maximo=-1;
      int indice=0;

      for(int i=0; i<canciones; i++) //SI EL INDICE ES MENOR A canciones VA A ENTRAR A UN CICLO FOR
        {
            if(puntosCanciones[i]>maximo) 
              {
                  maximo=puntosCanciones[i];   //ACTUALIZO EL PUNTAJE MÁXIMO
                  indice=i;      //GUARDO EL INDICE DE LA CANCIÓN
              }
        }
      return indice; //REGRESO LA CANCIÓN GANADORA
  }

int ganador2(int puntosCanciones[], int prim) // SEGUNDA CANCIÓN GANADORA
  {
      int maximo=-1;
      int segun=0;

      for(int i=0; i<canciones; i++) //BUSCO LA SEGUNDA CANCIÓN MÁS PUNTUADA
        {
            if(i != prim && puntosCanciones[i] > maximo) 
              {
                  maximo = puntosCanciones[i];
                  segun = i;
              }
        }
      return segun; //REGRESO EL SEGUNDO LUGAR
  }

////////////////////////////////////////////////////////////////////////////////////////////////////////


void calcular(int matriz[][3], int n, int prim, int segun, int puntosOyentes[]) 
  {
      for(int i=0; i<n; i++) //SI EL INDICE ES MENOR A n VA A ENTRAR A UN FOR
        {
            int puntos=0;   //INICIALIZO LOS PUNTOS DEL OYENTE
            int puntosc1=0; //INDICA SI VOTÓ POR LA CANCIÓN GANADORA
            int puntosc2=0; //INDICA SI VOTÓ POR LA SEGUNDA
        //REVISO SI VOTÓ POR LA CANCIÓN EN PRIMER LUGAR
            if(matriz[i][0] == prim) puntosc1 = 1;
            if(matriz[i][1] == prim) puntosc1 = 1;
            if(matriz[i][2] == prim) puntosc1 = 1;
        //REVISO SI VOTÓ POR LA CANCIÓN EN SEGUNDO LUGAR
            if(matriz[i][0] == segun) puntosc2 = 1;
            if(matriz[i][1] == segun) puntosc2 = 1;
            if(matriz[i][2] == segun) puntosc2 = 1;
        //ASIGNO LOS PUNTOS SEGÚN LAS REGLAS
            if(puntosc1 == 1) puntos = puntos + 30;  //SI VOTÓ POR LA 1RA CANCIÓN SUMA 30
            if(puntosc2 == 1) puntos = puntos + 20;  //SI VOTÓ POR LA SEGUNDA SUMA 20
        //SI VOTÓ POR AMBAS, SE LE SUMA UN EXTRA
            if(puntosc1==1 && puntosc2==1) puntos=puntos+10;
        puntosOyentes[i] = puntos;   //GUARDO LOS PUNTOS FINALES DE ESE OYENTE
      }
  }

////////////////////////////////////////////////////////////////////////////////////////////////////////


int funGanador(int puntosOyentes[], int n) 
  {
      int puntajeMayor=-1;  //INICIALIZO EL PUNTAJE MÁXIMO
      int oyenteGanador=0;  //GUARDARÁ EL OYENTE CON MÁS PUNTOS

      for(int i=0; i<n; i++) //SI EL INDICE ES MENOR A n VA A ENTRAR A UN FOR
          { 
              if(puntosOyentes[i]>puntajeMayor) 
                {
                    puntajeMayor=puntosOyentes[i];  //ACTUALIZO EL MÁXIMO
                    oyenteGanador=i;   //GUARDÓ EL INDICE DEL GANADOR
                }
          }
    return oyenteGanador; //RETORNO EL OYENTE GANADOR
  }

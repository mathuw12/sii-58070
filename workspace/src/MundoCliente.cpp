// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoCliente.h"
#include "glut.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	Init();
}

CMundo::~CMundo()
{
      //close(fd_logger);
      //close(fd_serv_cli); //Cerramos la tuberia
      //close(fd_cli_serv); //En ambos sentidos
      //unlink("/tmp/FIFO_CLI_SERV");
        s_comunicacion.Close();                       // cerrar el socket con el servidor
        munmap(pdatos, sizeof(DatosMemCompartida));
        unlink("/tmp/DATOS_BOT");
}

void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);

	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++)
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );

	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0)
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}

void CMundo::OnTimer(int value)
{
      //La parte del movimeinto lo hace el servidor
      //jugador1.Mueve(0.025f);
      //jugador2.Mueve(0.025f);
      //esfera.Mueve(0.025f);
      //int i;
      //for(i=0;i<paredes.size();i++)
      //{
	      //paredes[i].Rebota(esfera);
	      //paredes[i].Rebota(jugador1);
	      //paredes[i].Rebota(jugador2);
      //}

      //jugador1.Rebota(esfera);
      //jugador2.Rebota(esfera);

        //Recibir el estado del juego del servidor
        char datos[200];
      //int n = read(fd_serv_cli, datos, sizeof(datos));
      //if (n <= 0) {          // el servidor ha terminado
                //exit(0);
      //}
        int recibidos = 0;
        while (recibidos < (int)sizeof(datos)) {
                int n = s_comunicacion.Receive(datos + recibidos, sizeof(datos) - recibidos);
                if (n <= 0)              // el servidor ha terminado o se ha desconectado
                        exit(0);
                recibidos += n;
        }
        sscanf(datos, "%f %f %f %f %f %f %f %f %f %f %d %d",
                &esfera.centro.x, &esfera.centro.y,
                &jugador1.x1, &jugador1.y1, &jugador1.x2, &jugador1.y2,
                &jugador2.x1, &jugador2.y1, &jugador2.x2, &jugador2.y2,
                &puntos1, &puntos2);

        pdatos->esfera = esfera;
        pdatos->raqueta1 = jugador1;

        if (pdatos->accion == 1)
                OnKeyboardDown('w', 0, 0);
        else if (pdatos->accion == -1)
                OnKeyboardDown('s', 0, 0);
      //else         (Ya no sirve proque la velocidad la gestiona el servidor)
              //jugador1.velocidad.y = 0;
      //La parte de los rebotes lo hace el servidor
      //if(fondo_izq.Rebota(esfera))
      //{
	      //esfera.centro.x=0;
	      //esfera.centro.y=rand()/(float)RAND_MAX;
	      //esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
	      //esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
	      //puntos2++;

              //char cad[100];
              //sprintf(cad, "Jugador 2 marca 1 punto, lleva un total de %d puntos.\n", puntos2);
              //write(fd_logger, cad, strlen(cad));
      //}

      //if(fondo_dcho.Rebota(esfera))
      //{
	      //esfera.centro.x=0;
	      //esfera.centro.y=rand()/(float)RAND_MAX;
              //esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
	      //esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
              //puntos1++;

              //char cad[100];
              //sprintf(cad, "Jugador 1 marca 1 punto, lleva un total de %d puntos.\n", puntos1);
              //write(fd_logger, cad, strlen(cad));
      //}

      //if (puntos1 >= 3 || puntos2 >= 3)
      //{
              //char cad[100];
              //if (puntos1 >= 3)
                      //sprintf(cad, "Jugador 1 gana la partida %d a %d.\n", puntos1, puntos2);
              //else
                      //sprintf(cad, "Jugador 2 gana la partida %d a %d.\n", puntos2, puntos1);
              //write(fd_logger, cad, strlen(cad));

              //exit(0);
      //}
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
        //El cliente no cmabia velocidades
        char cad[100];
        sprintf(cad, "%c", key);
      //write(fd_cli_serv, cad, sizeof(cad));
       s_comunicacion.Send(cad, sizeof(cad));   // enviar la tecla al servidor

//	switch(key)
//	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
//	case 's':jugador1.velocidad.y=-4;break;
//	case 'w':jugador1.velocidad.y=4;break;
//	case 'l':jugador2.velocidad.y=-4;break;
//	case 'o':jugador2.velocidad.y=4;break;

//	}
}

void CMundo::Init()
{
	Plano p;
//pared inferior
	p.x1=-7;p.y1=-5;
	p.x2=7;p.y2=-5;
	paredes.push_back(p);

//superior
	p.x1=-7;p.y1=5;
	p.x2=7;p.y2=5;
	paredes.push_back(p);

	fondo_izq.r=0;
	fondo_izq.x1=-7;fondo_izq.y1=-5;
	fondo_izq.x2=-7;fondo_izq.y2=5;

	fondo_dcho.r=0;
	fondo_dcho.x1=7;fondo_dcho.y1=-5;
	fondo_dcho.x2=7;fondo_dcho.y2=5;

	//a la izq
	jugador1.g=0;
	jugador1.x1=-6;jugador1.y1=-1;
	jugador1.x2=-6;jugador1.y2=1;

	//a la dcha
	jugador2.g=0;
	jugador2.x1=6;jugador2.y1=-1;
	jugador2.x2=6;jugador2.y2=1;

        puntos1 = 0;
        puntos2 = 0;


        int fd_mem = open("/tmp/DATOS_BOT", O_RDWR | O_CREAT | O_TRUNC, 0666);
        if (fd_mem < 0) {
                perror("No puede crearse el fichero compartido");
                exit(1);
        }

        if (ftruncate(fd_mem, sizeof(DatosMemCompartida)) < 0) {
                perror("Error en ftruncate");
                exit(1);
        }
        pdatos = (DatosMemCompartida *) mmap(NULL, sizeof(DatosMemCompartida),
                        PROT_READ | PROT_WRITE, MAP_SHARED, fd_mem, 0);
        if (pdatos == MAP_FAILED) {
                perror("Error en mmap");
                exit(1);
        }

        close(fd_mem);
        pdatos->accion = 0;
      //FIFO servidor->cliente (la crea el servidor)
      //fd_serv_cli = open("/tmp/FIFO_SERV_CLI", O_RDONLY);
      //if (fd_serv_cli < 0) {
              //perror("No puede abrirse el FIFO servidor-cliente");
              //exit(1);
      //}
      //FIFO cliente->servidor(la crea el cliente)
      //unlink("/tmp/FIFO_CLI_SERV");
      //if (mkfifo("/tmp/FIFO_CLI_SERV", 0600) < 0) {
              //perror("No puede crearse el FIFO cliente-servidor");
              //exit(1);
      //}
      //fd_cli_serv = open("/tmp/FIFO_CLI_SERV", O_WRONLY);
      //if (fd_cli_serv < 0) {
              //perror("No puede abrirse el FIFO cliente-servidor");
              //exit(1);
      //}

      //fd_logger = open("/tmp/FIFO_LOGGER", O_WRONLY);
      //if (fd_logger < 0) {
              //perror("No puede abrirse el FIFO");
              //exit(1);

      //}
        // Pedir el nombre del jugador por teclado
        char nombre[100];
        printf("Introduce tu nombre: ");
        scanf("%99s", nombre);

        // Conectarse al servidor (misma IP y puerto que en el servidor)
        char ip[] = "127.0.0.1";
        int puerto = 12000;
        if (s_comunicacion.Connect(ip, puerto) < 0) {
                printf("No se ha podido conectar con el servidor\n");
                exit(1);
        }

        // Enviar el nombre al servidor
        s_comunicacion.Send(nombre, sizeof(nombre));
}

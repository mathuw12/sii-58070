// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////
#include <fstream>
#include "MundoServidor.h"
#include "glut.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <signal.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

// Función que ejecuta el hilo: llama al método del objeto
//void* hilo_comandos(void* d)
//{
      //CMundo* p = (CMundo*) d;
      //p->RecibeComandosJugador();
      //return NULL;
//}

//void CMundo::RecibeComandosJugador()
//{
        // Esperar a que el cliente cree la FIFO y abrirla en lectura
        // while ((fd_cli_serv = open("/tmp/FIFO_CLI_SERV", O_RDONLY)) < 0)
               // usleep(100000);

      //while (1) {
              //char cad[100];
                //int n = read(fd_cli_serv, cad, sizeof(cad));
                //int n = s_comunicacion.Receive(cad, sizeof(cad));   // espera una tecla por el socket
              //if (n <= 0)        // el cliente ha cerrado
                      //break;
              //unsigned char key;
              //sscanf(cad, "%c", &key);
              //if (key == 's') jugador1.velocidad.y = -4;
              //if (key == 'w') jugador1.velocidad.y = 4;
              //if (key == 'l') jugador2.velocidad.y = -4;
              //if (key == 'o') jugador2.velocidad.y = 4;
      //}
//}

// Datos que se pasan a cada hilo de cliente: el objeto y el índice del cliente
struct DatosHilo {
        CMundo* mundo;
        int indice;
};

// Hilo que acepta conexiones
void* hilo_conexiones(void* d)
{
        CMundo* p = (CMundo*) d;
        p->GestionaConexiones();
        return NULL;
}

// Hilo de cada cliente: recibe sus teclas
void* hilo_comandos(void* d)
{
        DatosHilo* datos = (DatosHilo*) d;
        datos->mundo->RecibeComandosJugador(datos->indice);
        delete datos;                    // se creó con new en GestionaConexiones
        return NULL;
}

void CMundo::GestionaConexiones()
{
        while (1) {
                Socket s = s_conexion.Accept();          // espera a un cliente nuevo (se bloquea)

                char nombre[100];
                if (s.Receive(nombre, sizeof(nombre)) < 0)  // lo primero que envía el cliente es su nombre
                        break;
                      //continue;

                pthread_mutex_lock(&mutex_conexiones);
                int indice = conexiones.size();          // 0 = primer cliente, 1 = segundo
                if (indice >= 2) {                       // solo hay dos raquetas
                        pthread_mutex_unlock(&mutex_conexiones);
                        printf("Partida completa: se rechaza a %s\n", nombre);
                        s.Close();
                        continue;
                }
                conexiones.push_back(s);                 // guardar su socket
                nombres.push_back(nombre);               // y su nombre
                pthread_mutex_unlock(&mutex_conexiones);

                printf("Se ha conectado %s: controla el jugador %d\n", nombre, indice + 1);

                // Crear un hilo para recibir las teclas de este cliente
                DatosHilo* datos = new DatosHilo;
                datos->mundo = this;
                datos->indice = indice;
                pthread_t th;
                pthread_create(&th, NULL, hilo_comandos, datos);
        }
}

void CMundo::RecibeComandosJugador(int indice)
{
        // Copia del socket de este cliente (la clase Socket solo guarda el descriptor)
        pthread_mutex_lock(&mutex_conexiones);
        Socket s = conexiones[indice];
        pthread_mutex_unlock(&mutex_conexiones);

        while (1) {
                char cad[100];
                if (s.Receive(cad, sizeof(cad)) < 0)     // el cliente se ha desconectado
                        break;
                unsigned char key;
                sscanf(cad, "%c", &key);

                if (indice == 0) {                       // primer cliente -> jugador 1
                        if (key == 's') jugador1.velocidad.y = -4;
                        if (key == 'w') jugador1.velocidad.y = 4;
                }
                else if (indice == 1) {                  // segundo cliente -> jugador 2
                        if (key == 'l') jugador2.velocidad.y = -4;
                        if (key == 'o') jugador2.velocidad.y = 4;
                }
        }
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	Init();
}

CMundo::~CMundo()
{
        close(fd_logger);
      //s_comunicacion.Close();   // cerrar el socket con el cliente
        for (int i = 0; i < conexiones.size(); i++)
                conexiones[i].Close();           // cerrar el socket de cada cliente
        s_conexion.Close();       // cerrar el socket de escucha
      //close(fd_serv_cli);  //Hay que cerrar la tuberia con el cliente
      //close(fd_cli_serv);  //Y con el servidor
      //unlink("/tmp/FIFO_SERV_CLI"); //Tambien el fichereo relacionado con la tuberia
      //munmap(pdatos, sizeof(DatosMemCompartida));
      //unlink("/tmp/DATOS_BOT");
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
	jugador1.Mueve(0.025f);
	jugador2.Mueve(0.025f);
      //esfera.Mueve(0.025f);
        pthread_mutex_lock(&mutex_conexiones);
        int n_clientes = conexiones.size();
        pthread_mutex_unlock(&mutex_conexiones);
        if (n_clientes >= 2)            // la pelota solo se mueve con los dos jugadores conectados
                esfera.Mueve(0.025f);
	int i;
	for(i=0;i<paredes.size();i++)
	{
		paredes[i].Rebota(esfera);
		paredes[i].Rebota(jugador1);
		paredes[i].Rebota(jugador2);
	}

	jugador1.Rebota(esfera);
	jugador2.Rebota(esfera);

      //pdatos->esfera = esfera;
      //pdatos->raqueta1 = jugador1;

      //if (pdatos->accion == 1)
              //OnKeyboardDown('w', 0, 0);
      //else if (pdatos->accion == -1)
              //OnKeyboardDown('s', 0, 0);
      //else
              //jugador1.velocidad.y = 0;

	if(fondo_izq.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
		puntos2++;

                char cad[100];
                sprintf(cad, "Jugador 2 marca 1 punto, lleva un total de %d puntos.\n", puntos2);
                write(fd_logger, cad, strlen(cad));
	}

	if(fondo_dcho.Rebota(esfera))
	{
		esfera.centro.x=0;
		esfera.centro.y=rand()/(float)RAND_MAX;
		esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
		esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
		puntos1++;

                char cad[100];
                sprintf(cad, "Jugador 1 marca 1 punto, lleva un total de %d puntos.\n", puntos1);
                write(fd_logger, cad, strlen(cad));
	}
      //Enviar el estado del juego al cliente
        char datos[200];
        sprintf(datos, "%f %f %f %f %f %f %f %f %f %f %d %d",
                esfera.centro.x, esfera.centro.y,
                jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2,
                jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2,
                puntos1, puntos2);
      //write(fd_serv_cli, datos, sizeof(datos));
      //s_comunicacion.Send(datos, sizeof(datos));   // enviar el estado del juego por el socket
        pthread_mutex_lock(&mutex_conexiones);
        for (int i = 0; i < conexiones.size(); i++)
                conexiones[i].Send(datos, sizeof(datos));   // enviar el estado a cada cliente
        pthread_mutex_unlock(&mutex_conexiones);

        if (puntos1 >= 3 || puntos2 >= 3)
        {
                char cad[100];
                if (puntos1 >= 3)
                        sprintf(cad, "Jugador 1 gana la partida %d a %d.\n", puntos1, puntos2);
                else
                        sprintf(cad, "Jugador 2 gana la partida %d a %d.\n", puntos2, puntos1);
                write(fd_logger, cad, strlen(cad));

                exit(0);
        }
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
	switch(key)
	{
//	case 'a':jugador1.velocidad.x=-1;break;
//	case 'd':jugador1.velocidad.x=1;break;
	case 's':jugador1.velocidad.y=-4;break;
	case 'w':jugador1.velocidad.y=4;break;
	case 'l':jugador2.velocidad.y=-4;break;
	case 'o':jugador2.velocidad.y=4;break;

	}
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


      //int fd_mem = open("/tmp/DATOS_BOT", O_RDWR | O_CREAT | O_TRUNC, 0666);
      //if (fd_mem < 0) {
              //perror("No puede crearse el fichero compartido");
              //exit(1);
     //}

      //if (ftruncate(fd_mem, sizeof(DatosMemCompartida)) < 0) {
              //perror("Error en ftruncate");
              //exit(1);
      //}
      //pdatos = (DatosMemCompartida *) mmap(NULL, sizeof(DatosMemCompartida),
                      //PROT_READ | PROT_WRITE, MAP_SHARED, fd_mem, 0);
      //if (pdatos == MAP_FAILED) {
              //perror("Error en mmap");
              //exit(1);
      //}

      //close(fd_mem);
      //pdatos->accion = 0;

      fd_logger = open("/tmp/FIFO_LOGGER", O_WRONLY);
      if (fd_logger < 0) {
              perror("No puede abrirse el FIFO");
              exit(1);

      }

      //unlink("/tmp/FIFO_CLI_SERV"); //Borrar la FIFO de teclas si quedó de una ejecución anterior

      //FIFO servidor->cliente
      //unlink("/tmp/FIFO_SERV_CLI");
      //if (mkfifo("/tmp/FIFO_SERV_CLI", 0600) < 0) {
              //perror("No puede crearse el FIFO servidor-cliente");
              //exit(1);
      //}
      //fd_serv_cli = open("/tmp/FIFO_SERV_CLI", O_WRONLY);
      //if (fd_serv_cli < 0) {
              //perror("No puede abrirse el FIFO servidor-cliente");
              //exit(1);
      //}

     //pthread_create(&thid1, NULL, hilo_comandos, this); //Hilo que recibe las teclas del cliente

        signal(SIGPIPE, SIG_IGN);                    // que no muera si un cliente se desconecta
        pthread_mutex_init(&mutex_conexiones, NULL);

        // Socket de conexión: IP y puerto donde escucha el servidor
        char ip[] = "127.0.0.1";
        int puerto = 12000;
        if (s_conexion.InitServer(ip, puerto) < 0) {
                printf("No se ha podido iniciar el servidor\n");
                exit(1);
        }

        // Esperar a que se conecte un cliente (se bloquea aquí)
      //s_comunicacion = s_conexion.Accept();

        // Recibir el nombre del cliente e imprimirlo
      //char nombre[100];
      //s_comunicacion.Receive(nombre, sizeof(nombre));
      //printf("Se ha conectado el cliente: %s\n", nombre);

      //pthread_create(&thid1, NULL, hilo_comandos, this); //Hilo que recibe las teclas del cliente
        pthread_create(&thid_conexiones, NULL, hilo_conexiones, this); // hilo que acepta clientes
}

#pragma once
// Mundo.h: interface for the CMundo class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)
#define AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_

#include <vector>
#include <pthread.h> //Para poder usar el tipo pthread_t
#include <string>
#include "Plano.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Esfera.h"
#include "Raqueta.h"
//#include "DatosMemCompartida.h"
#include "Socket.h"

class CMundo
{
public:
	void Init();
	CMundo();
	virtual ~CMundo();

	void InitGL();
	void OnKeyboardDown(unsigned char key, int x, int y);
	void OnTimer(int value);
	void OnDraw();

	Esfera esfera;
	std::vector<Plano> paredes;
	Plano fondo_izq;
	Plano fondo_dcho;
	Raqueta jugador1;
	Raqueta jugador2;

	int puntos1;
	int puntos2;
        int fd_logger;
      //int fd_serv_cli; //FIFO seridor->cliente (coordenadas)
      //int fd_cli_serv; //FIFO cliente->servidor (teclas)
        Socket s_conexion;      // socket para escuchar y aceptar al cliente
      //Socket s_comunicacion;  // socket para hablar con el cliente (lo devuelve Accept)
      //pthread_t thid1; //Hilo que recibe las teclas

      //void RecibeComandosJugador(); //Metodo que ejecutara el hilo
      //DatosMemCompartida *pdatos;
        std::vector<Socket> conexiones;     // un socket por cliente conectado
        std::vector<std::string> nombres;   // el nombre de cada cliente
        pthread_t thid_conexiones;          // hilo que acepta clientes
        pthread_mutex_t mutex_conexiones;   // protege los vectores entre hilos

        void GestionaConexiones();              // bucle de Accept (lo ejecuta hilo_conexiones)
        void RecibeComandosJugador(int indice); // teclas de un cliente (un hilo por cliente)
};

#endif // !defined(AFX_MUNDO_H__9510340A_3D75_485F_93DC_302A43B8039A__INCLUDED_)

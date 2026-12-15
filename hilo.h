#ifndef HILO_H
#define HILO_H
#include <QThread>
#include <QTimeZone>
#include <QObject>
#include <QQueue>
#include "util.h"
#include "manipuar_archivos.h"
#include "servidor.h"
struct PaqueteCola{
    QJsonArray jsonArray;
    QString url;
    int tipo;
    QJsonObject datoCrudo;
};

class hilo:public QThread
{
    Q_OBJECT
public:
    hilo();
private:
    //Variables
    int idBateria;
    bool servidorAlive = false;
    util variableUtil;
    Manipular_Archivos mp;
    QString urlServidor = "http://100.103.238.52:8080";
    //Este servidor recibe la telemetría.
    Servidor *server{nullptr};
    //Este servidro recibe el ciclo de carga/descarga.
    Servidor *servidor2{nullptr};
    //Este servidor recibe los datos del Gps.
    Servidor *servidor3{nullptr};
    //Este servidor recibe los datos de distancia - carga
    Servidor *servidor4{nullptr};
    //Funciones
    void validacionDeId(int* id,int * idBateria);
    void procesarTramas(Servidor *servidor, const QString &endUrl,int t);
    void encolarYProcesar(const QJsonArray &jsonArray, const QString &url, int t, const QJsonObject &datoCrudo);
    void encolarSiguienteExcel (int t, const QString &url);

    QQueue<PaqueteCola> colaEnvios;
    bool enviandoAhora = false;
protected:
    void run();
};

#endif // HILO_H

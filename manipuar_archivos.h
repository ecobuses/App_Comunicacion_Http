#ifndef MANIPUAR_ARCHIVOS_H
#define MANIPUAR_ARCHIVOS_H
#include <QDataStream>
#include <QTextStream>
#include <QString>
#include <QFile>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QMutexLocker>
#include <QMutex>
class Manipular_Archivos
{
public:
    Manipular_Archivos();
    // -------------- archivo ID ---------------//
    bool guardarIdArchivo(int id);
    int  leerIdArchivo();
    QString getPathId(){return this->pathId;}
    // ----------------------------------------//

    //--------------- archivo excel telemetrias fallidas ------------//
    bool guardarDatoExcel(QJsonObject *obj,int t);
    QJsonObject leerDatoExcel(int t);
    void determinarCabeceras(QStringList *cabeceras,int t);
    void determinarPath(int, QString*);
    QJsonObject peekDatosExcel(int t);
    bool eliminarPrimeraLineaExcel(int t);
    //---------------------------------------------------------------//
private:
    //------------------------------------------------- Funciones ----------------------------------------------//
    void deStringAQJSonbject(QJsonObject* objeto,const QString linea,int t);
    void escribirCabeceras(QTextStream*,QStringList);
    void escribirExcel(QTextStream *, QJsonObject *objeto ,int t);
    //----------------------------------------------------------------------------------------------------------//
    //------------------------------------------------- Variables ----------------------------------------------//
    // Variable con la ruta del archvio donde se escribe el ID de la batería del ecobus en el sistema.
   const  QString pathId = "/home/pi/App_Comunicacion_Http/archivos_configuracion/valorId.txt";
    // Variable con la ruta del excel con las entradas de telemetria.
   const QString pathExcelTelemetria = "/home/pi/App_Comunicacion_Http/archivos_configuracion/telemetrias.csv";
    // Variable con la ruta del excel con las entradas de carga/descarga
   const QString pathExcelDescargaCarga = "/home/pi/App_Comunicacion_Http/archivos_configuracion/ciclo_descarga_carga.csv";
   // Variable con la ruta del excel con las entradas de gps
   const QString pathExcelGps = "/home/pi/App_Comunicacion_Http/archivos_configuracion/gps.csv";
   //Variable con la ruta del excel con las entradas de carga-distancia
    const QString pathExcelCargaDistancia = "/home/pi/App_Comunicacion_Http/archivos_configuracion/carga_distancia.csv";
   //Cabeceras del excell telemetria
   const QStringList cabecerasTelemetria = {"Fecha","Carga","Corriente","Tensión","Temperatura","idBateria"};
   //Cabeceras del excell descarga/carga
   const QStringList cabecerasDescargaCarga = {"Fecha_ingreso",
                                               "Fecha_inicio_descarga",
                                               "Fecha_fin_descarga",
                                               "Descarga",
                                               "Fecha_inicio_carga",
                                               "Fecha_fin_carga",
                                               "Carga",
                                               "Diferencia_descarga",
                                               "Diferencia_carga",
                                               "idBateria"};
   //Cabeceras del excell Gps
   const QStringList cabecerasGps = {"Fecha","Latitud","Longitud","Velocidad","Sentido","idBateria"};
   //Claves del objeto telemetria -> Implementación futura
   const QStringList clavesTelemetria = {"fecha","carga","corriente","voltaje","voltaje","temperatura","idBateria"};
   //Cabeceras del excel carga-descarga
   const QStringList cabecerasCargaDistancia = {"Fecha","Distancia_recorrida","Carga","Bateria_Id"};
   QMutex m_mutexArchivo;
   //--------------------------------------------------------------------------------------------------------------//
};

#endif // MANIPUAR_ARCHIVOS_H

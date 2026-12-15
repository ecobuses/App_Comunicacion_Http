#include "hilo.h"
#include "util.h"
#include "servidor.h"
hilo::hilo() {
}
void hilo::run(){
    //Recibe las comunicaciones de telemetría
    server = new Servidor();
    //Recibe las comunicaciones de carga / descarga.
    servidor2 = new Servidor();
    //Recibe las comunicaciones de Gps.
    servidor3 = new Servidor();
    //Recibe los datos de carga vs distancia.
    servidor4 = new Servidor();
    idBateria = mp.leerIdArchivo();
    if(!server->iniciar("telemetria")){
        qDebug()<<"No hay conexión para telemetria";
    }
    if(!servidor2->iniciar("carga_descarga")){
        qDebug()<<"No hay conexión para la carga/descarga";
    }
    if(!servidor3->iniciar("gps")){
        qDebug()<<"No hay conexión para Gps";
    }
    connect(server,&Servidor::datosRecibidos,this,[=](){
        this->procesarTramas(server,"/magnitud",0);
    });
    connect(servidor2, &Servidor::datosRecibidos, this, [=](){
        this->procesarTramas(servidor2,"/cargaDescarga",1);
    });
    connect(servidor3, &Servidor::datosRecibidos, this, [=](){
        this->procesarTramas(servidor3,"/gps",2);
    });
    connect(servidor4, &Servidor::datosRecibidos, this, [=](){
        this->procesarTramas(servidor4,"/distancia_carga",3);
    });
    exec();
}

void hilo::validacionDeId(int* respuesta, int* idBateria){
    //La respuesta tiene que ser mayor que 0 para que sea un transporte válido.
    if(*respuesta > 0){
        *idBateria = *respuesta;
        mp.guardarIdArchivo(*idBateria);
        //No se encontro la batería a la que pertenecen esos datos
    }else if(*respuesta == -2){
        *idBateria = -1;
    }
}
//Recibo los datos de telemtria.
void hilo::procesarTramas(Servidor *servidor,const QString &endUrl, int t){
    QJsonObject datos = servidor->getDatos();
    //Chequeo que lleguen los datos.
    if(datos.isEmpty()){
        qDebug() <<"Recibí datos nulos, comunicación tipo " << t;
        return;
    }
    datos["idBateria"] = idBateria;
    if(t==1){
        datos["fechaEntrada"] = variableUtil.fechaActual();
    }else{
        datos["fecha"] =variableUtil.fechaActual();
    }
    if(!variableUtil.determinarConexionAInternet()){
        if(idBateria>0){
            mp.guardarDatoExcel(&datos,t);
            qDebug()<<"Sin internet: guardo en Excel tipo"<<t;
        }
        return;
    }
    QString urlCompleta = this->urlServidor+endUrl;

    encolarSiguienteExcel(t,urlCompleta);
    QJsonArray jsonArray;
    if(t==0){
        jsonArray = variableUtil.armarQJsonArrayTelemetria(&datos);
    }else{
        jsonArray.append(datos);
    }
    encolarYProcesar(jsonArray,urlCompleta,t,datos);
}
void hilo::encolarSiguienteExcel(int t, const QString &url){
    QJsonObject obj = mp.peekDatosExcel(t);
    if(obj.isEmpty()){
        return;
    }
    if(idBateria >0 && idBateria != obj.value("idBateria").toInt()){
        obj["idBateria"] = idBateria;
    }
    QJsonArray aEnviar;
    if(t==0){
        aEnviar = variableUtil.armarQJsonArrayTelemetria(&obj);
    }else{
        aEnviar.append(obj);
    }
    encolarYProcesar(aEnviar,url,t,QJsonObject());
}
void hilo::encolarYProcesar(const QJsonArray &jsonArray, const QString &url, int t, const QJsonObject &datos){
    colaEnvios.enqueue({jsonArray,url,t,datos});

    if(enviandoAhora){
        return;
    }
    enviandoAhora = true;
    while(!colaEnvios.isEmpty()){
        PaqueteCola actual = colaEnvios.dequeue();
        bool veniaDeExcel = actual.datoCrudo.isEmpty();

        int respuesta = variableUtil.postHttp(actual.jsonArray,actual.url,actual.tipo);

        bool envioOk = (respuesta!=-1);
        if(envioOk){
            if(actual.tipo == 0){
                validacionDeId(&respuesta,&idBateria);
            }
            if(veniaDeExcel){
                mp.eliminarPrimeraLineaExcel(actual.tipo);

                QJsonObject siguiente = mp.peekDatosExcel(actual.tipo);
                if(!siguiente.isEmpty()){
                    if(idBateria>0){
                        siguiente["idBateria"]=idBateria;
                    }
                    QJsonArray arrSig;
                    if(actual.tipo == 0){
                        arrSig = variableUtil.armarQJsonArrayTelemetria(&siguiente);
                    }else{
                        arrSig.append(siguiente);
                    }
                    colaEnvios.prepend({arrSig,actual.url,actual.tipo,QJsonObject()});
                }
            }
        }else{
            if(veniaDeExcel){
                qDebug()<<"Servidor no responde al vaciar Excel tipo "<<actual.tipo;
            }else if(idBateria>0){
                mp.guardarDatoExcel(&actual.datoCrudo,actual.tipo);
                qDebug()<<"Fallo POST en vivo, guardando en Excel tipo"<<actual.tipo;
            }
        }
    }
    enviandoAhora=false
}
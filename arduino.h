#ifndef ARDUINO_H
#define ARDUINO_H
#include <QtSerialPort/QSerialPort>
#include <QtSerialPort/QSerialPortInfo>
#include <QDebug>

class Arduino
{
public:     // méthodes de la classe Arduino
    Arduino();
    ~Arduino();
    int connect_arduino();                 // connecte le PC à Arduino (0 = OK, 1 = trouvé mais port non ouvert, -1 = introuvable)
    int close_arduino();                   // ferme la connexion
    void write_to_arduino(QByteArray);     // envoie des données vers Arduino
    QByteArray read_from_arduino();        // reçoit des données de la carte Arduino
    QSerialPort* getserial();              // accesseur
    QString getarduino_port_name();
    bool isConnected() const;              // true si le port série est ouvert

private:
    QSerialPort *serial;                   // voie série vers Arduino
    static const quint16 arduino_uno_vendor_id  = 9025;   // 0x2341 : Arduino officiel
    static const quint16 arduino_uno_producy_id = 67;     // 0x0043 : Arduino UNO R3
    QString arduino_port_name;
    bool arduino_is_available;
    QByteArray data;                       // données lues à partir d'Arduino
};

#endif // ARDUINO_H

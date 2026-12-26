#include "arduino.h"

Arduino::Arduino()
{
    data = "";
    arduino_port_name = "";
    arduino_is_available = false;
    serial = new QSerialPort;
}

Arduino::~Arduino()
{
    close_arduino();
    delete serial;
}

QString Arduino::getarduino_port_name()
{
    return arduino_port_name;
}

QSerialPort *Arduino::getserial()
{
    return serial;
}

bool Arduino::isConnected() const
{
    return serial->isOpen();
}

int Arduino::connect_arduino()
{
    arduino_is_available = false;
    arduino_port_name = "";

    // 1) Recherche du port identifié par vendor_id / product_id (Arduino UNO officiel)
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : ports) {
        if (info.hasVendorIdentifier() && info.hasProductIdentifier()
            && info.vendorIdentifier() == arduino_uno_vendor_id
            && info.productIdentifier() == arduino_uno_producy_id) {
            arduino_is_available = true;
            arduino_port_name = info.portName();
        }
    }

    // 2) Secours pour les cartes compatibles (clones CH340, etc.) : on cherche dans la description
    if (!arduino_is_available) {
        for (const QSerialPortInfo &info : ports) {
            const QString desc = (info.description() + " " + info.manufacturer()).toLower();
            if (desc.contains("arduino") || desc.contains("ch340") || desc.contains("usb serial")) {
                arduino_is_available = true;
                arduino_port_name = info.portName();
                break;
            }
        }
    }

    qDebug() << "arduino_port_name is :" << arduino_port_name;

    if (arduino_is_available) {   // configuration de la communication (débit...)
        serial->setPortName(arduino_port_name);
        if (serial->open(QSerialPort::ReadWrite)) {
            serial->setBaudRate(QSerialPort::Baud9600);        // débit : 9600 bits/s
            serial->setDataBits(QSerialPort::Data8);           // données : 8 bits
            serial->setParity(QSerialPort::NoParity);          // pas de parité
            serial->setStopBits(QSerialPort::OneStop);         // 1 bit de stop
            serial->setFlowControl(QSerialPort::NoFlowControl);
            return 0;
        }
        return 1;
    }
    return -1;
}

int Arduino::close_arduino()
{
    if (serial->isOpen()) {
        serial->close();
        return 0;
    }
    return 1;
}

QByteArray Arduino::read_from_arduino()
{
    if (serial->isReadable()) {
        data = serial->readAll();   // récupérer les données reçues
        return data;
    }
    return QByteArray();
}

void Arduino::write_to_arduino(QByteArray d)
{
    if (serial->isWritable()) {
        serial->write(d);           // envoyer des données vers Arduino
    } else {
        qDebug() << "Couldn't write to serial!";
    }
}

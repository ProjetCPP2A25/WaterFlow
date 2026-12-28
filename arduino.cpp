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

    const auto ports = QSerialPortInfo::availablePorts();

    // Recherche Arduino officiel
    for (const QSerialPortInfo &info : ports) {

        if (info.hasVendorIdentifier()
            && info.hasProductIdentifier()
            && info.vendorIdentifier() == arduino_uno_vendor_id
            && info.productIdentifier() == arduino_uno_producy_id) {

            arduino_is_available = true;
            arduino_port_name = info.portName();

            break;
        }
    }

    // Recherche des cartes compatibles
    if (!arduino_is_available) {

        for (const QSerialPortInfo &info : ports) {

            QString desc =
                (info.description() + " " + info.manufacturer()).toLower();

            if (desc.contains("arduino")
                || desc.contains("ch340")
                || desc.contains("usb serial")) {

                arduino_is_available = true;
                arduino_port_name = info.portName();

                break;
            }
        }
    }

    qDebug() << "Port Arduino :" << arduino_port_name;

    if (!arduino_is_available)
        return -1;

    serial->setPortName(arduino_port_name);
    serial->setBaudRate(QSerialPort::Baud9600);
    serial->setDataBits(QSerialPort::Data8);
    serial->setParity(QSerialPort::NoParity);
    serial->setStopBits(QSerialPort::OneStop);
    serial->setFlowControl(QSerialPort::NoFlowControl);

    if (serial->open(QIODevice::ReadWrite)) {

        qDebug() << "Arduino connecté :" << arduino_port_name;

        return 0;
    }

    qDebug() << "Erreur Arduino :" << serial->errorString();

    return 1;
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
    if (!serial->isOpen() || !serial->isReadable())
        return QByteArray();

    data = serial->readAll();

    return data;
}

void Arduino::write_to_arduino(QByteArray d)
{
    if (serial->isOpen() && serial->isWritable()) {

        serial->write(d);

    } else {

        qDebug() << "Impossible d'envoyer : Arduino non connecté.";
    }
}
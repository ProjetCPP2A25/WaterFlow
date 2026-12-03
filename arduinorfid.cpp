#include "arduinorfid.h"
#include <QSerialPortInfo>
#include <QDebug>

ArduinoRfid::ArduinoRfid(QObject *parent) : QObject(parent)
{
    connect(&m_serie, &QSerialPort::readyRead, this, &ArduinoRfid::lire);
    connect(&m_serie, &QSerialPort::errorOccurred, this, &ArduinoRfid::erreur);
}

ArduinoRfid::~ArduinoRfid()
{
    // Fermeture silencieuse : la page qui écoute les signaux est déjà en cours de destruction
    blockSignals(true);
    if (m_serie.isOpen()) m_serie.close();
}

QStringList ArduinoRfid::portsDisponibles()
{
    QStringList noms;
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &p : ports)
        noms << p.portName();
    return noms;
}

QString ArduinoRfid::portArduinoDetecte()
{
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &p : ports) {
        if (!p.hasVendorIdentifier()) continue;
        const quint16 vid = p.vendorIdentifier();
        // 0x2341 / 0x2A03 : Arduino officiel ; 0x1A86 : clone CH340 ; 0x0403 : FTDI ; 0x10C4 : CP210x
        if (vid == 0x2341 || vid == 0x2A03 || vid == 0x1A86 || vid == 0x0403 || vid == 0x10C4)
            return p.portName();
    }
    return QString();
}

bool ArduinoRfid::connecter(const QString &nomPort)
{
    deconnecter();
    if (nomPort.isEmpty()) {
        emit etatChange(false, "Aucun port choisi");
        return false;
    }
    m_serie.setPortName(nomPort);
    m_serie.setBaudRate(QSerialPort::Baud9600);
    m_serie.setDataBits(QSerialPort::Data8);
    m_serie.setParity(QSerialPort::NoParity);
    m_serie.setStopBits(QSerialPort::OneStop);
    m_serie.setFlowControl(QSerialPort::NoFlowControl);
    if (!m_serie.open(QIODevice::ReadWrite)) {
        emit etatChange(false, "Ouverture de " + nomPort + " impossible : " + m_serie.errorString()
                                   + "\n(fermez le moniteur série de l'IDE Arduino)");
        return false;
    }
    m_tampon.clear();
    emit etatChange(true, "Connecté à " + nomPort);
    return true;
}

void ArduinoRfid::deconnecter()
{
    if (m_serie.isOpen()) {
        m_serie.close();
        emit etatChange(false, "Déconnecté");
    }
}

bool ArduinoRfid::estConnecte() const
{
    return m_serie.isOpen();
}

QString ArduinoRfid::port() const
{
    return m_serie.isOpen() ? m_serie.portName() : QString();
}

// Lecture ligne par ligne (les données série arrivent par morceaux)
void ArduinoRfid::lire()
{
    m_tampon += m_serie.readAll();
    int fin;
    while ((fin = m_tampon.indexOf('\n')) >= 0) {
        const QString ligne = QString::fromLatin1(m_tampon.left(fin)).trimmed();
        m_tampon.remove(0, fin + 1);
        if (ligne.startsWith("UID:")) {
            const QString uid = ligne.mid(4).trimmed();
            if (!uid.isEmpty()) emit carteLue(uid);
        } else if (!ligne.isEmpty()) {
            qDebug() << "Arduino :" << ligne;          // "PRET" ou messages de diagnostic
        }
    }
    if (m_tampon.size() > 1024) m_tampon.clear();     // protection : ligne sans fin
}

void ArduinoRfid::erreur(QSerialPort::SerialPortError e)
{
    // Câble USB débranché pendant l'utilisation
    if (e == QSerialPort::ResourceError || e == QSerialPort::PermissionError) {
        const QString msg = "Arduino débranché (" + m_serie.errorString() + ")";
        m_serie.close();
        emit etatChange(false, msg);
    }
}

QString ArduinoRfid::sansAccents(const QString &s)
{
    QString r;
    const QString decompose = s.normalized(QString::NormalizationForm_D);
    for (QChar c : decompose)
        if (c.unicode() < 128) r += c;
    return r;
}

void ArduinoRfid::repondre(const QString &code, const QString &ligne1, const QString &ligne2)
{
    if (!m_serie.isOpen()) return;
    const QString msg = code + "|" + sansAccents(ligne1).left(16) + "|" + sansAccents(ligne2).left(16) + "\n";
    m_serie.write(msg.toLatin1());
}
